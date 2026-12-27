/**
 * rmgk_lobby.cpp - WinHTTP WebSocket client for an RMG-K rollback lobby (see rmgk_lobby.h).
 *
 * One worker thread connects, sends HELLO, then writes queued frames and a heartbeat every 5 s; one reader thread
 * parses server frames into a snapshot the menu reads under a mutex. The menu thread never blocks on the network.
 * Every frame sent or received is logged as "SSB64 RMGK: send|recv TYPE" for the loopback tests.
 */
#include "rmgk_lobby.h"
#include "rmgk_lobby_proto.h"
#include "sloppi_client.h"

#include <libultraship/bridge/consolevariablebridge.h>

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <winhttp.h>
#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "ws2_32.lib")
#undef SLOPPI_CURL
#endif
#ifdef SLOPPI_CURL /* the Linux build with the online service: libcurl in the place of WinHTTP */
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include "net_ws.h"
typedef int SOCKET;
#define INVALID_SOCKET (-1)
#define closesocket close
#endif
#if defined(_WIN32) || defined(SLOPPI_CURL)
#define RMGK_LOBBY_ONLINE_CODE
#endif

#include "port_log.h"
#include "log_peer.h"

extern "C" uint32_t port_netplay_build_id(void); /* netplay_gekko.cpp: the play id */

namespace {

constexpr const char *kUrlCVar = "gRmgk.LobbyUrl";
constexpr int kHeartbeatMs = 5000;
/* Rooms made by Sloppi64 carry this ROM name; the page lists only these, since Sloppi64 cannot play the emulator. */
constexpr const char *kSloppiRomName = "Smash Remix (Sloppi64)";
constexpr int kDefaultUdpPort = 7000;

std::string Env(const char *name) {
    const char *v = std::getenv(name);
    return (v && *v) ? std::string(v) : std::string();
}

/* Sloppi's own rooms server (our build of Jay-Day's lobby server, see server/rooms), behind the site's
 * TLS proxy. If it is down, ROOMS says "Couldn't reach rooms." within about 10 s. An empty address keeps the hub's
 * ROOMS entry on COMING SOON. Never Jay-Day's live lobby. */
#ifndef SLOPPI_ROOMS_DEFAULT_URL
#define SLOPPI_ROOMS_DEFAULT_URL "wss://sloppi64.analogueone.com/lobby/ws"
#endif

std::string ResolveUrl() {
    std::string url = Env("SSB64_RMGK_LOBBY_URL");
    if (url.empty()) {
        const char *cv = CVarGetString(kUrlCVar, "");
        if (cv && *cv) url = cv;
    }
    if (url.empty()) url = SLOPPI_ROOMS_DEFAULT_URL;
    return url;
}

std::string ResolveUsername() {
    std::string name = Env("SSB64_RMGK_USERNAME");
    if (name.empty() && sloppi_client_is_signed_in()) {
        name = sloppi_client_friend_code();
        size_t hash = name.find('#');
        if (hash != std::string::npos) name.resize(hash);
    }
    return name.empty() ? std::string("Sloppi64") : name;
}

int LocalUdpPort() {
    std::string v = Env("SSB64_RMGK_UDP_PORT");
    int port = v.empty() ? kDefaultUdpPort : std::atoi(v.c_str());
    return (port > 0 && port < 65536) ? port : kDefaultUdpPort;
}

/* The room password for hosting and joining, and whether a hosted room is invite-only. A controller cannot type,
 * so these come from settings: SSB64_RMGK_ROOM_PASSWORD / gRmgk.RoomPassword and SSB64_RMGK_INVITE_ONLY /
 * gRmgk.RoomInviteOnly. */
std::string ResolvePassword() {
    std::string pw = Env("SSB64_RMGK_ROOM_PASSWORD");
    if (pw.empty()) {
        const char *cv = CVarGetString("gRmgk.RoomPassword", "");
        if (cv && *cv) pw = cv;
    }
    return pw;
}

bool InviteOnly() {
    std::string v = Env("SSB64_RMGK_INVITE_ONLY");
    if (!v.empty()) return v != "0";
    return CVarGetInteger("gRmgk.RoomInviteOnly", 0) != 0;
}

/* Hosted rooms: a 2-player match goes into the online CSS (stock CSS, each picks), unless SSB64_RMGK_ONLINE_CSS=0 or
 * gRmgk.OnlineCss = 0 keep the netplay lobby's own picks and the direct battle. */
bool OnlineCss() {
    std::string v = Env("SSB64_RMGK_ONLINE_CSS");
    if (!v.empty()) return v != "0";
    return CVarGetInteger("gRmgk.OnlineCss", 1) != 0;
}

bool IsSloppi(const rmgk::PresenceUser &u) { return u.client_version.rfind("sloppi64", 0) == 0; }

std::string ChallengeText(const std::string &result) {
    if (result == "accepted") return "Invite accepted.";
    if (result == "declined") return "Invite declined.";
    if (result == "timeout") return "Invite timed out.";
    if (result == "cancelled") return "Invite cancelled.";
    if (result == "busy") return "They are in a match.";
    if (result == "pending") return "You already have an invite out.";
    if (result == "cooldown") return "They declined you moments ago.";
    if (result == "challenges_off") return "They do not take invites.";
    return "Invite failed: " + result;
}

rmgk::RomInfo Rom() {
    rmgk::RomInfo rom;
    rom.name = kSloppiRomName;
    rom.md5 = Env("SSB64_RMGK_ROM_MD5");
    rom.region = "U";
    return rom;
}

struct Lobby {
    std::mutex mu;
    std::condition_variable cv;
    std::deque<std::string> outq;
    std::thread worker;
    std::thread reader;
    std::atomic<bool> stop{ false };
    std::atomic<bool> busy{ false }; /* worker alive */

    int state = RMGK_LOBBY_OFF;
    std::string status;
    std::string url;
    uint64_t user_id = 0;
    std::vector<rmgk::RoomSummary> rooms;
    rmgk::RoomState room;
    bool in_room = false;
    unsigned next_id = 1;
    int udp_port = kDefaultUdpPort;
    std::string anchor;         /* HELLO_OK.udpAnchor, registered once by the worker */
    bool anchor_pending = false;
    std::string public_endpoint; /* what the anchor saw */
    /* MATCH_BEGIN, handed to the menu once */
    bool match_ready = false;
    bool match_live = false;
    std::string failed; // why the last match never started
    bool match_host = false;
    int match_players = 0;
    std::string match_peer; /* host's "ip:port" for a joiner */
    /* The online list (everyone else, PRESENCE_*) and invites (CHALLENGE_*) */
    std::vector<rmgk::PresenceUser> users;
    rmgk::Challenge incoming;    /* challenge_id 0: none waiting */
    uint64_t outgoing = 0;       /* our open invite, 0: none */
    std::string outgoing_to;

    std::string snap_status, snap_url;

#ifdef _WIN32
    HINTERNET h_session = nullptr, h_connect = nullptr, h_ws = nullptr;
#endif
#ifdef SLOPPI_CURL
    NetWs ws;
#endif

    std::string NextId(const char *prefix) { return std::string(prefix) + std::to_string(next_id++); }

    void SetStatus(int st, const std::string &text) {
        state = st;
        status = text;
    }

    /* Caller holds mu. */
    void Send(std::string frame) {
        outq.push_back(std::move(frame));
        cv.notify_all();
    }

    void Handle(const std::string &frame) {
        rmgk::Envelope env;
        std::string err;
        if (!rmgk::ParseEnvelope(frame, env, &err)) {
            port_log("SSB64 RMGK: bad frame (%s)\n", err.c_str());
            return;
        }
        if (env.type != "HEARTBEAT_ACK") port_log("SSB64 RMGK: recv %s\n", env.type.c_str());
        std::lock_guard<std::mutex> lk(mu);
        if (env.type == "HELLO_OK") {
            rmgk::HelloOk ok;
            if (!rmgk::ParseHelloOk(env.data_json, ok, &err)) goto bad;
            user_id = ok.user_id;
            anchor = ok.udp_anchor;
            anchor_pending = !anchor.empty();
            SetStatus(RMGK_LOBBY_ONLINE, "Connected as " + ok.username + ".");
        } else if (env.type == "HELLO_FAIL") {
            std::string reason, message;
            rmgk::ParseReason(env.data_json, reason, &message, &err);
            SetStatus(RMGK_LOBBY_ERROR, "Couldn't do that: " + (message.empty() ? reason : message));
            stop.store(true);
            cv.notify_all();
        } else if (env.type == "ROOM_LIST") {
            std::vector<rmgk::RoomSummary> list;
            if (!rmgk::ParseRoomList(env.data_json, list, &err)) goto bad;
            rooms.clear();
            for (auto &r : list) {
                if (r.rom_name == kSloppiRomName) rooms.push_back(std::move(r));
            }
        } else if (env.type == "ROOM_CREATED") {
            uint64_t id = 0;
            if (!rmgk::ParseRoomCreated(env.data_json, id, &err)) goto bad;
            in_room = true;
            room = rmgk::RoomState{};
            room.id = id;
            room.host_id = user_id;
            SetStatus(RMGK_LOBBY_IN_ROOM, "Room open. Waiting for players.");
        } else if (env.type == "ROOM_CREATE_FAIL" || env.type == "ROOM_JOIN_FAIL") {
            std::string reason;
            rmgk::ParseReason(env.data_json, reason, nullptr, &err);
            if (!in_room) {
                SetStatus(RMGK_LOBBY_ONLINE, reason == "wrong_password"
                                                 ? std::string("Wrong password.")
                                             : reason == "private_room" ? std::string("That room is invite only.")
                                                                        : "Couldn't join that room: " + reason);
            }
        } else if (env.type == "PRESENCE_FULL") {
            if (!rmgk::ParsePresenceFull(env.data_json, users, &err)) goto bad;
        } else if (env.type == "PRESENCE_DELTA") {
            std::vector<rmgk::PresenceUser> added, updated;
            std::vector<uint64_t> removed;
            if (!rmgk::ParsePresenceDelta(env.data_json, added, removed, updated, &err)) goto bad;
            rmgk::ApplyPresenceDelta(users, added, removed, updated);
            if (incoming.challenge_id) {
                for (uint64_t id : removed) {
                    if (id == incoming.from_user_id) incoming = rmgk::Challenge{};
                }
            }
        } else if (env.type == "CHALLENGE_SENT") {
            rmgk::Challenge c;
            if (!rmgk::ParseChallenge(env.data_json, false, c, &err)) goto bad;
            outgoing = c.challenge_id;
            outgoing_to = c.to_username;
            status = "Invite sent to " + c.to_username + ".";
        } else if (env.type == "CHALLENGE_INCOMING") {
            rmgk::Challenge c;
            if (!rmgk::ParseChallenge(env.data_json, true, c, &err)) goto bad;
            if (c.rom.name != kSloppiRomName) {
                /* An emulator game: Sloppi64 cannot play it, so say no rather than leave them waiting. */
                Send(rmgk::EncodeChallengeRespond(c.challenge_id, false));
            } else {
                incoming = std::move(c);
            }
        } else if (env.type == "CHALLENGE_RESULT") {
            uint64_t cid = 0;
            std::string result;
            if (!rmgk::ParseChallengeResult(env.data_json, cid, result, &err)) goto bad;
            if (cid != 0 && cid == incoming.challenge_id) incoming = rmgk::Challenge{};
            if (cid == 0 || cid == outgoing) {
                outgoing = 0;
                if (!(result == "accepted" && in_room)) status = ChallengeText(result);
            }
            port_log("SSB64 RMGK: challenge %llu %s\n", (unsigned long long)cid, result.c_str());
        } else if (env.type == "MATCH_PEER_LEFT") {
            rmgk::PeerLeft left;
            if (!rmgk::ParsePeerLeft(env.data_json, left, &err)) goto bad;
            /* N5c turns this into neutral input on the slot; for now the match's own disconnect handling runs. */
            /* No name: players send us this log. The slot says who it was. */
            port_log("SSB64 RMGK: peer left match=%llu slot=%d reason=%s\n", (unsigned long long)left.match_id,
                     left.slot, left.reason.c_str());
            status = left.username + " left the match.";
        } else if (env.type == "ROOM_STATE" || env.type == "ROOM_JOIN_OK") {
            rmgk::RoomState st;
            if (!rmgk::ParseRoomState(env.data_json, st, &err)) goto bad;
            room = std::move(st);
            in_room = true;
            if (state != RMGK_LOBBY_MATCH || room.state == "waiting") {
                SetStatus(RMGK_LOBBY_IN_ROOM, room.host_id == user_id ? "You host this room." : "In room.");
            }
        } else if (env.type == "ROOM_LEFT") {
            std::string reason;
            rmgk::ParseReason(env.data_json, reason, nullptr, &err);
            in_room = false;
            failed.clear();
            room = rmgk::RoomState{};
            SetStatus(RMGK_LOBBY_ONLINE, reason == "kicked"      ? "The host removed you."
                                         : reason == "host_left" ? "The host closed the room."
                                                                 : "Left the room.");
        } else if (env.type == "MATCH_BEGIN") {
            failed.clear();
            rmgk::MatchBegin mb;
            if (!rmgk::ParseMatchBegin(env.data_json, mb, &err)) goto bad;
            const rmgk::MatchPeer *host = nullptr, *me = nullptr;
            for (const auto &p : mb.peers) {
                if (p.slot == 1) host = &p;
                if (p.user_id == user_id) me = &p;
            }
            if (!host || !me) {
                err = "no slot 1 or no seat for us";
                goto bad;
            }
            match_host = me == host;
            match_players = (int)mb.peers.size();
            /* The anchor-observed endpoint; without one, or when we share the host's public IP (two players behind
             * one router, which may not hairpin), the host's LAN address. SSB64_RMGK_HOST_ADDR overrides both. */
            {
                std::string lan_ip;
                int lan_port = 0;
                if (!rmgk::SplitHostPort(host->local_ip, lan_ip, lan_port)) {
                    lan_ip = host->local_ip;
                    lan_port = kDefaultUdpPort;
                }
                const bool same_nat = !host->public_ip.empty() && host->public_ip == me->public_ip;
                const std::string forced = Env("SSB64_RMGK_HOST_ADDR");
                if (!forced.empty()) {
                    match_peer = forced;
                } else if (!lan_ip.empty() && (host->public_port <= 0 || same_nat)) {
                    match_peer = lan_ip + ":" + std::to_string(lan_port);
                    if (same_nat && me != host) port_log("SSB64 RMGK: host shares our public IP; dialing its LAN address\n");
                } else {
                    match_peer = host->public_ip + ":" + std::to_string(host->public_port);
                }
            }
            match_ready = true;
            port_log("SSB64 RMGK: match begin id=%llu peers=%d slot=%d host=%s\n", (unsigned long long)mb.match_id,
                     (int)mb.peers.size(), me->slot, match_host ? "me" : LogPeer(match_peer).c_str());
            SetStatus(RMGK_LOBBY_MATCH, "Match starting...");
        }
        return;
    bad:
        port_log("SSB64 RMGK: %s rejected (%s)\n", env.type.c_str(), err.c_str());
    }

#ifdef _WIN32
    static std::wstring Wide(const std::string &s) {
        if (s.empty()) return std::wstring();
        int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
        std::wstring w((size_t)n, L'\0');
        MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), w.data(), n);
        return w;
    }

    bool Open(const std::string &address, std::string &why) {
        std::string http = address;
        if (http.rfind("ws://", 0) == 0) http = "http://" + http.substr(5);
        else if (http.rfind("wss://", 0) == 0) http = "https://" + http.substr(6);
        else {
            why = "Lobby address must start with ws:// or wss://.";
            return false;
        }
        std::wstring wurl = Wide(http);
        URL_COMPONENTS uc{};
        uc.dwStructSize = sizeof(uc);
        wchar_t host[256] = {}, path[1024] = {};
        uc.lpszHostName = host;
        uc.dwHostNameLength = 255;
        uc.lpszUrlPath = path;
        uc.dwUrlPathLength = 1023;
        if (!WinHttpCrackUrl(wurl.c_str(), (DWORD)wurl.size(), 0, &uc)) {
            why = "Could not read the lobby address.";
            return false;
        }
        std::wstring wpath = (path[0] && std::wcscmp(path, L"/") != 0) ? path : L"/ws";
        h_session = WinHttpOpen(L"Sloppi64-RMGK/0.1", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME,
                                WINHTTP_NO_PROXY_BYPASS, 0);
        if (!h_session) {
            why = "WinHTTP unavailable.";
            return false;
        }
        WinHttpSetTimeouts(h_session, 5000, 5000, 10000, 0);
        h_connect = WinHttpConnect(h_session, host, uc.nPort, 0);
        HINTERNET req = h_connect ? WinHttpOpenRequest(h_connect, L"GET", wpath.c_str(), nullptr, WINHTTP_NO_REFERER,
                                                       WINHTTP_DEFAULT_ACCEPT_TYPES,
                                                       uc.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0)
                                  : nullptr;
        /* Bound the upgrade's wait for a response too (the session's receive timeout is 0 = none, for the socket's
         * own idle reads): a proxy that accepts and never answers shows "Couldn't reach rooms." instead of a hang. */
        DWORD upgrade_wait_ms = 10000;
        if (req) WinHttpSetOption(req, WINHTTP_OPTION_RECEIVE_RESPONSE_TIMEOUT, &upgrade_wait_ms, sizeof(upgrade_wait_ms));
        bool ok = req && WinHttpSetOption(req, WINHTTP_OPTION_UPGRADE_TO_WEB_SOCKET, nullptr, 0) &&
                  WinHttpSendRequest(req, WINHTTP_NO_ADDITIONAL_HEADERS, 0, nullptr, 0, 0, 0) &&
                  WinHttpReceiveResponse(req, nullptr);
        if (ok) h_ws = WinHttpWebSocketCompleteUpgrade(req, 0);
        if (req) WinHttpCloseHandle(req);
        if (!h_ws) {
            why = "Couldn't reach rooms.";
            return false;
        }
        return true;
    }

    void CloseHandles() {
        if (h_ws) WinHttpCloseHandle(h_ws);
        if (h_connect) WinHttpCloseHandle(h_connect);
        if (h_session) WinHttpCloseHandle(h_session);
        h_ws = h_connect = h_session = nullptr;
    }

    bool SendFrame(const std::string &frame) {
        rmgk::Envelope env;
        if (rmgk::ParseEnvelope(frame, env, nullptr) && env.type != "HEARTBEAT") {
            port_log("SSB64 RMGK: send %s\n", env.type.c_str());
        }
        return WinHttpWebSocketSend(h_ws, WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE, (PVOID)frame.data(),
                                    (DWORD)frame.size()) == ERROR_SUCCESS;
    }
#endif
#ifdef SLOPPI_CURL
    bool Open(const std::string &address, std::string &why) {
        const size_t host = address.rfind("ws://", 0) == 0 ? 5 : address.rfind("wss://", 0) == 0 ? 6 : 0;
        if (!host) {
            why = "Lobby address must start with ws:// or wss://.";
            return false;
        }
        const size_t slash = address.find('/', host);
        const bool no_path = slash == std::string::npos || slash + 1 == address.size();
        std::string error;
        if (!ws.Connect(no_path ? address.substr(0, slash) + "/ws" : address, "Sloppi64-RMGK/0.1", error)) {
            port_log("SSB64 RMGK: %s\n", error.c_str());
            why = "Couldn't reach rooms.";
            return false;
        }
        return true;
    }

    void CloseHandles() { ws.Close(); }

    bool SendFrame(const std::string &frame) {
        rmgk::Envelope env;
        if (rmgk::ParseEnvelope(frame, env, nullptr) && env.type != "HEARTBEAT") {
            port_log("SSB64 RMGK: send %s\n", env.type.c_str());
        }
        return ws.SendText(frame);
    }
#endif

#ifdef RMGK_LOBBY_ONLINE_CODE
    /* Register our game UDP port with the lobby's anchor, from that port, so the lobby can hand peers our endpoint.
     * The socket closes again before the netplay lobby binds the same port for the match. */
    void RegisterAnchor(const std::string &where, uint64_t uid, int port) {
        std::string host;
        int aport = 0;
        if (!rmgk::SplitHostPort(where, host, aport)) {
            port_log("SSB64 RMGK: bad udp anchor '%s'\n", where.c_str());
            return;
        }
#ifdef _WIN32
        WSADATA wsa;
        if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return;
#endif
        addrinfo hints{}, *res = nullptr;
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_DGRAM;
        SOCKET s = INVALID_SOCKET;
        std::string seen;
        if (getaddrinfo(host.c_str(), std::to_string(aport).c_str(), &hints, &res) == 0 && res) {
            s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
            sockaddr_in local{};
            local.sin_family = AF_INET;
            local.sin_port = htons((u_short)port);
#ifdef _WIN32
            DWORD timeout_ms = 500;
#else
            timeval timeout_ms{ 0, 500 * 1000 };
#endif
            if (s != INVALID_SOCKET && bind(s, (sockaddr *)&local, sizeof(local)) == 0 &&
                setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout_ms, sizeof(timeout_ms)) == 0) {
                std::vector<uint8_t> pkt = rmgk::AnchorPacket(0x01, uid);
                for (int attempt = 0; attempt < 4 && seen.empty() && !stop.load(); attempt++) {
                    sendto(s, (const char *)pkt.data(), (int)pkt.size(), 0, res->ai_addr, (int)res->ai_addrlen);
                    uint8_t buf[128];
                    int got = recv(s, (char *)buf, sizeof(buf), 0);
                    std::string ip;
                    int seen_port = 0;
                    if (got > 0 && rmgk::ParseAnchorReply(buf, (size_t)got, ip, seen_port)) {
                        seen = ip + ":" + std::to_string(seen_port);
                    }
                }
            }
            if (s != INVALID_SOCKET) closesocket(s);
            freeaddrinfo(res);
        }
#ifdef _WIN32
        WSACleanup();
#endif
        std::lock_guard<std::mutex> lk(mu);
        public_endpoint = seen;
        if (seen.empty()) port_log("SSB64 RMGK: udp anchor %s did not answer from port %d\n", where.c_str(), port);
        else port_log("SSB64 RMGK: udp anchor sees us at %s\n", LogPeer(seen).c_str());
    }

    void ReadLoop() {
#ifdef SLOPPI_CURL
        std::string text;
        while (!stop.load() && ws.Receive(text)) Handle(text);
#else
        std::string accum;
        std::vector<char> buf(16384);
        while (!stop.load()) {
            DWORD got = 0;
            WINHTTP_WEB_SOCKET_BUFFER_TYPE type = WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE;
            if (WinHttpWebSocketReceive(h_ws, buf.data(), (DWORD)buf.size(), &got, &type) != ERROR_SUCCESS) break;
            if (type == WINHTTP_WEB_SOCKET_CLOSE_BUFFER_TYPE) break;
            accum.append(buf.data(), got);
            if (type == WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE) {
                Handle(accum);
                accum.clear();
            } else if (type == WINHTTP_WEB_SOCKET_BINARY_MESSAGE_BUFFER_TYPE) {
                accum.clear();
            }
        }
#endif
        std::lock_guard<std::mutex> lk(mu);
        if (!stop.load() && state != RMGK_LOBBY_ERROR) SetStatus(RMGK_LOBBY_ERROR, "Lost the connection to rooms.");
        stop.store(true);
        cv.notify_all();
    }

    void Run(std::string address) {
        std::string why;
        if (!Open(address, why)) {
            CloseHandles();
            std::lock_guard<std::mutex> lk(mu);
            SetStatus(RMGK_LOBBY_ERROR, why);
            port_log("SSB64 RMGK: connect failed (%s)\n", why.c_str());
            busy.store(false);
            return;
        }
        port_log("SSB64 RMGK: connected\n");
        reader = std::thread([this]() { ReadLoop(); });
        auto last_beat = std::chrono::steady_clock::now();
        std::unique_lock<std::mutex> lk(mu);
        while (!stop.load()) {
            cv.wait_for(lk, std::chrono::milliseconds(250), [this]() { return stop.load() || !outq.empty(); });
            std::deque<std::string> batch;
            batch.swap(outq);
            auto now = std::chrono::steady_clock::now();
            bool beat = state >= RMGK_LOBBY_ONLINE && state != RMGK_LOBBY_ERROR &&
                        now - last_beat >= std::chrono::milliseconds(kHeartbeatMs);
            bool reg = anchor_pending;
            anchor_pending = false;
            std::string reg_where = anchor;
            uint64_t reg_uid = user_id;
            int reg_port = udp_port;
            lk.unlock();
            if (reg) RegisterAnchor(reg_where, reg_uid, reg_port);
            for (const std::string &f : batch) {
                if (!SendFrame(f)) {
                    stop.store(true);
                    break;
                }
            }
            if (beat && !stop.load()) {
                last_beat = now;
                SendFrame(rmgk::EncodeHeartbeat(0));
            }
            lk.lock();
        }
        std::deque<std::string> last;
        last.swap(outq); /* a ROOM_LEAVE queued by rmgk_lobby_disconnect */
        lk.unlock();
        for (const std::string &f : last) SendFrame(f);
#ifdef SLOPPI_CURL
        ws.Close(); // sends what is queued first
#else
        WinHttpWebSocketClose(h_ws, WINHTTP_WEB_SOCKET_SUCCESS_CLOSE_STATUS, nullptr, 0);
#endif
        if (reader.joinable()) reader.join();
        CloseHandles();
        port_log("SSB64 RMGK: disconnected\n");
        busy.store(false);
    }
#endif
};

Lobby &L() {
    static Lobby *lobby = new Lobby(); /* never destroyed: threads may outlive static destructors at exit */
    return *lobby;
}

} // namespace

#ifdef RMGK_LOBBY_ONLINE_CODE
/* The local IPv4 the OS would use to reach the lobby host: a connected UDP socket sends nothing. Empty on failure. */
static std::string LanIpToward(const std::string &url) {
    size_t start = url.find("://");
    start = start == std::string::npos ? 0 : start + 3;
    size_t end = url.find_first_of(":/", start);
    std::string host = url.substr(start, end == std::string::npos ? std::string::npos : end - start);
    std::string out;
#ifdef _WIN32
    WSADATA wsa;
    if (host.empty() || WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return out;
#else
    if (host.empty()) return out;
#endif
    addrinfo hints{}, *res = nullptr;
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    if (getaddrinfo(host.c_str(), "9", &hints, &res) == 0 && res) {
        SOCKET s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        sockaddr_in me{};
#ifdef _WIN32
        int len = sizeof(me);
#else
        socklen_t len = sizeof(me);
#endif
        char buf[INET_ADDRSTRLEN] = {};
        if (s != INVALID_SOCKET && connect(s, res->ai_addr, (int)res->ai_addrlen) == 0 &&
            getsockname(s, (sockaddr *)&me, &len) == 0 && me.sin_addr.s_addr != 0 &&
            inet_ntop(AF_INET, &me.sin_addr, buf, sizeof(buf))) {
            out = buf;
        }
        if (s != INVALID_SOCKET) closesocket(s);
        freeaddrinfo(res);
    }
#ifdef _WIN32
    WSACleanup();
#endif
    return out;
}
#endif

extern "C" void rmgk_lobby_connect(void) {
    Lobby &l = L();
    if (l.busy.load()) return;
    if (l.worker.joinable()) l.worker.join();
    std::string url = ResolveUrl();
    std::lock_guard<std::mutex> lk(l.mu);
    l.url = url;
    l.udp_port = LocalUdpPort();
    l.anchor.clear();
    l.anchor_pending = false;
    l.public_endpoint.clear();
    l.match_ready = l.match_live = false;
    l.rooms.clear();
    l.users.clear();
    l.incoming = rmgk::Challenge{};
    l.outgoing = 0;
    l.in_room = false;
    l.failed.clear();
    l.room = rmgk::RoomState{};
    l.outq.clear();
    if (url.empty()) {
        l.SetStatus(RMGK_LOBBY_NO_ADDRESS, "No lobby address. Set SSB64_RMGK_LOBBY_URL or gRmgk.LobbyUrl.");
        return;
    }
#ifdef RMGK_LOBBY_ONLINE_CODE
    rmgk::HelloParams hello;
    hello.username = ResolveUsername();
    hello.client_version = Env("SSB64_RMGK_CLIENT_VERSION");
    if (hello.client_version.empty()) {
        /* The play id: the lobby keeps two Sloppi64 programs that can't play each other out of one room. */
        char name[24];
        std::snprintf(name, sizeof(name), "sloppi64-%08x", (unsigned)port_netplay_build_id());
        hello.client_version = name;
    }
    hello.rom_md5 = Rom().md5;
    /* Our LAN address and game port, so a peer behind the same router can reach us without NAT hairpin. */
    hello.local_ip = Env("SSB64_RMGK_LOCAL_IP");
    if (hello.local_ip.empty()) hello.local_ip = LanIpToward(url);
    if (!hello.local_ip.empty()) hello.local_ip += ":" + std::to_string(l.udp_port);
    l.Send(rmgk::EncodeHello(hello, l.NextId("h")));
    l.stop.store(false);
    l.busy.store(true);
    l.SetStatus(RMGK_LOBBY_CONNECTING, "Connecting to rooms...");
    port_log("SSB64 RMGK: connecting\n");
    l.worker = std::thread([&l, url]() { l.Run(url); });
#else
    l.SetStatus(RMGK_LOBBY_ERROR, "Rooms need the Windows build for now.");
#endif
}

extern "C" void rmgk_lobby_disconnect(void) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    if (l.in_room) l.Send(rmgk::EncodeRoomLeave());
    l.stop.store(true);
    l.cv.notify_all();
    l.in_room = false;
    l.rooms.clear();
    l.users.clear();
    l.incoming = rmgk::Challenge{};
    l.outgoing = 0;
    l.SetStatus(RMGK_LOBBY_OFF, "");
}

extern "C" int rmgk_lobby_state(void) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    return l.state;
}

extern "C" const char *rmgk_lobby_status_text(void) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    l.snap_status = l.state == RMGK_LOBBY_IN_ROOM && !l.failed.empty() ? l.failed : l.status;
    return l.snap_status.c_str();
}

extern "C" const char *rmgk_lobby_address(void) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    l.snap_url = l.url.empty() ? ResolveUrl() : l.url;
    return l.snap_url.c_str();
}

/* The room we are in (shown in the menu's room strip): its name, seats and whether it has a password. 1 when in a room. */
extern "C" int rmgk_lobby_room_current(char *name, int cap, int *max_players, int *has_password) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    if (!l.in_room) return 0;
    if (name && cap > 0) std::snprintf(name, (size_t)cap, "%s", l.room.name.c_str());
    if (max_players) *max_players = l.room.max_players;
    if (has_password) {
        bool locked = l.room.host_id == l.user_id && !ResolvePassword().empty(); // our own room, before the list says
        for (const auto &r : l.rooms)
            if (r.id == l.room.id) locked = r.has_password;
        *has_password = locked ? 1 : 0;
    }
    return 1;
}

extern "C" int rmgk_lobby_room_count(void) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    return (int)l.rooms.size();
}

extern "C" int rmgk_lobby_room_get(int idx, char *name_out, int name_cap, int *players_out, int *max_out,
                                   int *waiting_out, int *locked_out) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    if (idx < 0 || idx >= (int)l.rooms.size()) return 0;
    const rmgk::RoomSummary &r = l.rooms[(size_t)idx];
    if (name_out && name_cap > 0) std::snprintf(name_out, (size_t)name_cap, "%s", r.name.c_str());
    if (players_out) *players_out = r.players;
    if (max_out) *max_out = r.max_players;
    if (waiting_out) *waiting_out = r.state == "waiting";
    if (locked_out) *locked_out = r.has_password;
    return 1;
}

extern "C" void rmgk_lobby_host(void) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    if (l.state != RMGK_LOBBY_ONLINE || l.in_room) return;
    rmgk::RoomCreateParams p;
    p.name = ResolveUsername() + "'s room";
    p.rom = Rom();
    p.max_players = 2;
    p.password = ResolvePassword();
    p.visibility = InviteOnly() ? "invite_only" : "public";
    l.Send(rmgk::EncodeRoomCreate(p, l.NextId("r")));
    l.SetStatus(RMGK_LOBBY_ROOM_BUSY, "Opening a room...");
}

extern "C" void rmgk_lobby_join(int idx) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    if (l.state != RMGK_LOBBY_ONLINE || l.in_room || idx < 0 || idx >= (int)l.rooms.size()) return;
    const rmgk::RoomSummary &r = l.rooms[(size_t)idx];
    l.Send(rmgk::EncodeRoomJoin(r.id, 0, l.NextId("j"), r.has_password ? ResolvePassword() : std::string()));
    l.SetStatus(RMGK_LOBBY_ROOM_BUSY, "Joining " + l.rooms[(size_t)idx].name + "...");
}

extern "C" void rmgk_lobby_leave(void) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    if (!l.in_room && l.state != RMGK_LOBBY_ROOM_BUSY) return;
    l.Send(rmgk::EncodeRoomLeave());
}

extern "C" void rmgk_lobby_start(void) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    if (l.state != RMGK_LOBBY_IN_ROOM || l.room.host_id != l.user_id || l.room.players.size() < 2) return;
    l.Send(rmgk::EncodeRoomStart());
    l.SetStatus(RMGK_LOBBY_IN_ROOM, "Starting...");
}

extern "C" int rmgk_lobby_is_host(void) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    return l.in_room && l.user_id != 0 && l.room.host_id == l.user_id;
}

extern "C" int rmgk_lobby_seat_count(void) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    return l.in_room ? (int)l.room.players.size() : 0;
}

extern "C" int rmgk_lobby_seat_get(int idx, char *name_out, int name_cap, int *slot_out) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    if (!l.in_room || idx < 0 || idx >= (int)l.room.players.size()) return 0;
    const rmgk::Seat &s = l.room.players[(size_t)idx];
    if (name_out && name_cap > 0) std::snprintf(name_out, (size_t)name_cap, "%s", s.username.c_str());
    if (slot_out) *slot_out = s.slot;
    return 1;
}

extern "C" int rmgk_lobby_take_match(int *is_host, char *peer_out, int peer_cap, int *local_port, int *players) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    if (!l.match_ready) return 0;
    l.match_ready = false;
    l.match_live = true;
    if (is_host) *is_host = l.match_host;
    if (peer_out && peer_cap > 0) std::snprintf(peer_out, (size_t)peer_cap, "%s", l.match_peer.c_str());
    if (local_port) *local_port = l.udp_port;
    if (players) *players = l.match_players;
    return 1;
}

extern "C" void rmgk_lobby_match_connected(void) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    if (!l.match_live) return;
    l.Send(rmgk::EncodeMatchConnected());
    l.status = "Connected. Pick your fighter.";
}

extern "C" void rmgk_lobby_match_failed(const char *why) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    if (!l.match_live || !why || !*why) return;
    l.failed = std::string("No match: ") + why;
    port_log("SSB64 RMGK: %s\n", l.failed.c_str());
}

extern "C" int rmgk_lobby_online_css(void) { return OnlineCss() ? 1 : 0; }

extern "C" void rmgk_lobby_match_finished(void) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    if (!l.match_live) return;
    l.match_live = false;
    l.Send(rmgk::EncodeMatchFinished());
    if (l.in_room) l.SetStatus(RMGK_LOBBY_IN_ROOM, "Back in the room.");
}

/* -- Online list, invites, host controls -------------------------------------------------------------------- */

extern "C" int rmgk_lobby_user_count(void) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    int n = 0;
    for (const auto &u : l.users) n += u.id != l.user_id;
    return n;
}

static const rmgk::PresenceUser *UserAt(Lobby &l, int idx) {
    for (const auto &u : l.users) {
        if (u.id == l.user_id) continue;
        if (idx-- == 0) return &u;
    }
    return nullptr;
}

extern "C" int rmgk_lobby_user_get(int idx, char *name_out, int name_cap, char *state_out, int state_cap,
                                   int *sloppi_out) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    const rmgk::PresenceUser *u = UserAt(l, idx);
    if (!u) return 0;
    if (name_out && name_cap > 0) std::snprintf(name_out, (size_t)name_cap, "%s", u->username.c_str());
    if (state_out && state_cap > 0) std::snprintf(state_out, (size_t)state_cap, "%s", u->state.c_str());
    if (sloppi_out) *sloppi_out = IsSloppi(*u);
    return 1;
}

extern "C" void rmgk_lobby_invite(int idx) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    const rmgk::PresenceUser *u = UserAt(l, idx);
    if (!u || l.outgoing || (l.state != RMGK_LOBBY_ONLINE && l.state != RMGK_LOBBY_IN_ROOM)) return;
    if (!IsSloppi(*u)) {
        l.status = u->username + " plays on the emulator; Sloppi64 cannot play them yet.";
        return;
    }
    l.Send(rmgk::EncodeChallengeSend(u->id, Rom(), "", l.NextId("c")));
}

extern "C" void rmgk_lobby_invite_cancel(void) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    if (l.outgoing) l.Send(rmgk::EncodeChallengeCancel(l.outgoing));
}

extern "C" int rmgk_lobby_incoming(char *from_out, int from_cap, char *room_out, int room_cap) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    if (!l.incoming.challenge_id) return 0;
    if (from_out && from_cap > 0) std::snprintf(from_out, (size_t)from_cap, "%s", l.incoming.from_username.c_str());
    if (room_out && room_cap > 0) {
        std::snprintf(room_out, (size_t)room_cap, "%s", l.incoming.invite ? l.incoming.room_name.c_str() : "");
    }
    return 1;
}

extern "C" void rmgk_lobby_respond(int accept) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    if (!l.incoming.challenge_id) return;
    l.Send(rmgk::EncodeChallengeRespond(l.incoming.challenge_id, accept != 0));
    if (!accept) l.incoming = rmgk::Challenge{};
    else l.status = "Joining " + l.incoming.from_username + "...";
}

extern "C" void rmgk_lobby_kick(int seat_idx) {
    Lobby &l = L();
    std::lock_guard<std::mutex> lk(l.mu);
    if (!l.in_room || l.room.host_id != l.user_id || seat_idx < 0 || seat_idx >= (int)l.room.players.size()) return;
    const rmgk::Seat &s = l.room.players[(size_t)seat_idx];
    if (s.user_id != l.user_id) l.Send(rmgk::EncodeRoomKick(s.user_id));
}

extern "C" int rmgk_lobby_auto_invite(void) {
    std::string v = Env("SSB64_RMGK_AUTO_INVITE");
    return !v.empty() && v != "0";
}
