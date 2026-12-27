#include "netplay_lobby.h"
#include "sloppi_client.h"
#include "log_peer.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <random>
#include <utility>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace netplay {
namespace {

#ifdef _WIN32
using Socket = SOCKET;
constexpr Socket invalid_socket = INVALID_SOCKET;
#else
using Socket = int;
constexpr Socket invalid_socket = -1;
#endif

extern "C" void port_log(const char *fmt, ...);

// SSB64_NETPLAY_LOBBY_TRACE=1 logs every lobby datagram sent and received (diagnostics only).
bool lobby_trace() {
    static int on = -1;
    if (on < 0) {
        const char *e = std::getenv("SSB64_NETPLAY_LOBBY_TRACE");
        on = (e && e[0] == '1') ? 1 : 0;
    }
    return on == 1;
}

constexpr int header_size = 14;
constexpr uint8_t wire_version = 2;
constexpr int chunk_size = 1000;
constexpr int max_chunks = 4;
constexpr int timeout_ms = 5000;
// A joiner keeps knocking this long: players wait at character select while the host is busy or still loading.
constexpr int join_timeout_ms = 30000;
constexpr char wrong_build[] = "the other player runs a different build";
constexpr char no_answer[] = "no answer from host: check the address, the host's firewall and UDP port forwarding";

enum Message : uint8_t { Hello = 1, Refuse, Ping, Pong, Bye, Start, ChunkAck, StartAck, StartNak, Commit, CommitAck };
enum Rejection : uint8_t { InvalidConfig = 1, PickChanged, Incomplete };

using Bytes = std::vector<uint8_t>;

void append32(Bytes &b, uint32_t n) {
    for (int shift = 24; shift >= 0; shift -= 8) b.push_back(uint8_t(n >> shift));
}

uint32_t read32(const uint8_t *p) {
    return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | p[3];
}

uint64_t milliseconds() {
    using namespace std::chrono;
    return duration_cast<std::chrono::milliseconds>(steady_clock::now().time_since_epoch()).count();
}

bool valid_port(int n) { return n > 0 && n <= 65535; }

bool parse_address(std::string ip, sockaddr_in &addr) {
    int port = 7000;
    auto colon = ip.find(':');
    if (colon != std::string::npos) {
        const char *end = ip.data() + ip.size();
        auto parsed = std::from_chars(ip.data() + colon + 1, end, port);
        if (parsed.ec != std::errc{} || parsed.ptr != end || !valid_port(port)) return false;
        ip.resize(colon);
    }
    addr.sin_family = AF_INET;
    addr.sin_port = htons(uint16_t(port));
    return inet_pton(AF_INET, ip.c_str(), &addr.sin_addr) == 1 && addr.sin_addr.s_addr != INADDR_ANY;
}

std::string address_text(const sockaddr_in &a) {
    char ip[INET_ADDRSTRLEN] = {};
    inet_ntop(AF_INET, &a.sin_addr, ip, sizeof(ip));
    return std::string(ip) + ":" + std::to_string(ntohs(a.sin_port));
}

bool valid_pick(int kind, int costume) {
    if (kind < 0 || kind > 255 || costume < 0 || costume > 255) return false;
    for (int i = 0; i < port_netplay_fighter_count(); ++i)
        if (port_netplay_fighter_kind(i) == kind) return costume < port_netplay_costume_count(kind);
    return false;
}

bool valid_settings(int stage, int delay, int rollback) {
    if (delay < 0 || delay > 4 || rollback < 0 || rollback > 8) return false;
    for (int i = 0; i < port_netplay_stage_count(); ++i)
        if (port_netplay_stage_kind(i) == stage) return true;
    return false;
}

constexpr int tag_size = 12;
constexpr int record_size = 6 + 4 + tag_size; // IPv4, port, pick, tag
constexpr int roster_header = 19;
constexpr int start_header = 14;

std::string display_tag(const uint8_t *p, int size) {
    std::string tag;
    for (int i = 0; i < size && p[i]; ++i) {
        if (p[i] >= 32 && p[i] <= 126) tag += char(p[i]);
    }
    return tag;
}

void append_tag(Bytes &b, const std::string &tag) {
    const auto start = b.size();
    b.resize(start + tag_size, 0);
    tag.copy(reinterpret_cast<char *>(b.data() + start), tag_size);
}

void append_pick(Bytes &b, const NetplayPick &p) {
    b.insert(b.end(), {p.fkind, p.costume, p.tap_jump_disabled, p.ready});
}

bool read_pick(const uint8_t *p, NetplayPick &pick) {
    if (!valid_pick(p[0], p[1]) || p[2] > 1 || p[3] > 1) return false;
    pick = {p[0], p[1], p[2], p[3]};
    return true;
}

// Host keeps one link per guest. A guest only exchanges lobby traffic with slot zero.
struct Link {
    sockaddr_in addr{};
    uint32_t session = 0, revision = 0;
    uint64_t last_seen = 0;
    int ping_ms = -1;
    bool received[max_chunks] = {};
    bool confirmed = false;
    bool committed = false;
};

struct Transfer {
    std::array<uint8_t, chunk_size * max_chunks> config{};
    int size = 0, count = 0;
    uint64_t deadline = 0, next = 0, handoff = 0;
    uint8_t rejection = 0;
};

} // namespace

bool match_costumes(const NetplayPick *picks, int player_count, uint8_t *costumes) {
    for (int i = 0; i < player_count; ++i) {
        const int count = std::min(256, port_netplay_costume_count(picks[i].fkind));
        if (count <= 0) return false;
        costumes[i] = picks[i].costume;
        for (int tries = 0; ; ++tries) {
            bool taken = false;
            for (int j = 0; j < i; ++j)
                if (picks[j].fkind == picks[i].fkind && costumes[j] == costumes[i]) taken = true;
            if (!taken) break;
            if (tries + 1 >= count) return false;
            costumes[i] = uint8_t((costumes[i] + 1) % count);
        }
    }
    return true;
}

struct Lobby::Impl {
    LobbyView v;
    Clock clock;
    Socket sock = invalid_socket;
    Link links[NETPLAY_MAX_PLAYERS];
#ifdef _WIN32
    bool winsock = false;
#endif
    std::minstd_rand random{uint32_t(std::chrono::steady_clock::now().time_since_epoch().count())};
    uint32_t build = 0, revision = 0, attempt = 0;
    uint64_t next_ping = 0;
    bool leave_after_match = false;
    bool online_css = false; // hosted rooms: a 2-player match goes into the online CSS
    Transfer tx;

    bool host() const { return v.local_player == 0; }
    int first_link() const { return host() ? 1 : 0; }
    int end_link() const { return host() ? v.player_count : 1; }

    void reset_transfer() {
        tx = {};
        for (auto &link : links) {
            for (bool &received : link.received) received = false;
            link.confirmed = link.committed = false;
        }
    }

    explicit Impl(Clock source) : clock(source ? source : milliseconds) {}
    ~Impl() {
        close_socket();
#ifdef _WIN32
        if (winsock) WSACleanup();
#endif
    }

    void close_socket() {
        if (sock == invalid_socket) return;
#ifdef _WIN32
        closesocket(sock);
#else
        close(sock);
#endif
        sock = invalid_socket;
    }

    void enter(NetplayLobbyState state, const char *status) {
        v.state = state;
        v.status = status;
        v.failure = state == NP_LOBBY_ERROR ? status : nullptr;
        if (state == NP_LOBBY_IDLE || state == NP_LOBBY_ERROR || state == NP_LOBBY_IN_MATCH)
            close_socket();
    }

    bool bind_port() {
        sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (sock == invalid_socket) {
            enter(NP_LOBBY_ERROR, "Could not open a UDP socket.");
            return false;
        }
#ifdef _WIN32
        u_long nonblocking = 1;
        bool ok = ioctlsocket(sock, FIONBIO, &nonblocking) == 0;
        // Windows turns an ICMP "port unreachable" (a packet sent before the peer bound its port) into a
        // WSAECONNRESET on the next recvfrom. Switch that off; the lobby's own timeouts handle absent peers.
        {
            constexpr DWORD sio_udp_connreset = 0x9800000C; // _WSAIOW(IOC_VENDOR, 12)
            BOOL report = FALSE;
            DWORD returned = 0;
            WSAIoctl(sock, sio_udp_connreset, &report, sizeof(report), nullptr, 0, &returned, nullptr, nullptr);
        }
#else
        int flags = fcntl(sock, F_GETFL, 0);
        bool ok = flags >= 0 && fcntl(sock, F_SETFL, flags | O_NONBLOCK) == 0;
#endif
        if (!ok) {
            enter(NP_LOBBY_ERROR, "Could not enable non-blocking UDP.");
            return false;
        }
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(v.local_port);
        if (bind(sock, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) != 0) {
            enter(NP_LOBBY_ERROR, "Could not bind the UDP port. Check whether it is already in use.");
            return false;
        }
        return true;
    }

    void open(int player, int port, const char *address, int max_players = NETPLAY_MAX_PLAYERS) {
        if (v.state != NP_LOBBY_IDLE && v.state != NP_LOBBY_ERROR) return;
        v = {};
        for (auto &link : links) link = {};
        if (!valid_port(port)) return enter(NP_LOBBY_ERROR, "Choose a UDP port from 1 to 65535.");
#ifdef _WIN32
        WSADATA data;
        if (!winsock && WSAStartup(MAKEWORD(2, 2), &data) != 0)
            return enter(NP_LOBBY_ERROR, "Could not start Winsock.");
        winsock = true;
#endif
        if (player == 1 && (!address || !parse_address(address, links[0].addr)))
            return enter(NP_LOBBY_ERROR, "Enter an IPv4 address with an optional port, such as 192.168.1.2:7000.");
        if (port_netplay_fighter_count() <= 0 || port_netplay_stage_count() <= 0 ||
            !valid_pick(port_netplay_fighter_kind(0), 0))
            return enter(NP_LOBBY_ERROR, "No playable fighter or stage available.");

        v.local_port = uint16_t(port);
        if (!bind_port()) return;
        v.local_player = player;
        v.player_count = host() ? 1 : 0;
        v.max_players = std::clamp(max_players, 2, NETPLAY_MAX_PLAYERS);
        v.stage_kind = port_netplay_stage_kind(0);
        v.picks[player].fkind = uint8_t(port_netplay_fighter_kind(0));
        v.picks[player].tap_jump_disabled = port_netplay_tap_jump_disabled_local() != 0;
        const char *tag = std::getenv("SSB64_NETPLAY_TAG");
        if (tag) v.tags[player] = display_tag(reinterpret_cast<const uint8_t *>(tag), tag_size);
        build = port_netplay_build_id();
        revision = 1;
        attempt = 0;
        leave_after_match = false;
        reset_transfer();
        if (host()) {
            if (v.tags[0].empty()) v.tags[0] = "HOST";
            links[0].addr.sin_port = htons(v.local_port);
            enter(NP_LOBBY_HOSTING, "Hosting. Waiting for another player.");
        } else {
            auto &server = links[0];
            server.session = random();
            server.last_seen = clock();
            v.addresses[0] = address_text(server.addr);
            enter(NP_LOBBY_JOINING, "Joining. Waiting for the host.");
            keepalive(server.last_seen);
        }
    }

    void send(const Link &to, Message type, const Bytes &body = {}) const {
        Bytes packet{'S', 'R', 'N', 'L', type, wire_version};
        append32(packet, build);
        append32(packet, to.session);
        packet.insert(packet.end(), body.begin(), body.end());
        int sent = int(sendto(sock, reinterpret_cast<const char *>(packet.data()), int(packet.size()), 0,
                              reinterpret_cast<const sockaddr *>(&to.addr), sizeof(to.addr)));
        if (lobby_trace())
            port_log("SSB64 LobbyTrace: send type %d to %s:%u session %08x len %d -> %d\n", int(type),
                     LogPeer(inet_ntoa(to.addr.sin_addr)).c_str(), unsigned(ntohs(to.addr.sin_port)),
                     unsigned(to.session), int(packet.size()), sent);
    }

    void keepalive(uint64_t now) {
        next_ping = now + 250;
        Bytes b;
        if (v.state == NP_LOBBY_JOINING) {
            append_tag(b, v.tags[v.local_player]);
            return send(links[0], Hello, b);
        }
        append32(b, uint32_t(now));
        append32(b, revision);
        if (!host()) {
            append_pick(b, v.picks[v.local_player]);
            return send(links[0], Ping, b);
        }

        // The recipient slot is specific to each link. Slot zero's IP comes from recvfrom.
        b.insert(b.end(), {0, uint8_t(v.player_count), uint8_t(v.max_players)});
        append32(b, uint32_t(v.stage_kind));
        b.insert(b.end(), {uint8_t(v.delay), uint8_t(v.rollback_frames), uint8_t(v.stocks), uint8_t(v.minutes)});
        for (int i = 0; i < v.player_count; ++i) {
            const auto &a = links[i].addr;
            append32(b, ntohl(a.sin_addr.s_addr));
            b.push_back(uint8_t(ntohs(a.sin_port) >> 8));
            b.push_back(uint8_t(ntohs(a.sin_port)));
            append_pick(b, v.picks[i]);
            append_tag(b, v.tags[i]);
        }
        for (int i = 1; i < v.player_count; ++i) {
            b[8] = uint8_t(i);
            send(links[i], Ping, b);
        }
    }

    void changed() {
        ++revision;
        keepalive(clock());
    }

    bool read_roster(const uint8_t *p, int n) {
        if (n < roster_header) return false;
        int me = p[8], count = p[9], limit = p[10], stage = int32_t(read32(p + 11));
        if (me < 1 || me >= count || count > limit || limit > NETPLAY_MAX_PLAYERS ||
            n != roster_header + count * record_size || !valid_settings(stage, p[15], p[16]) ||
            p[17] < 1 || p[17] > 9 || p[18] < 1 || p[18] > 8) return false;

        LobbyView next = v;
        next.player_count = count;
        next.max_players = limit;
        next.local_player = me;
        next.stage_kind = stage;
        next.delay = p[15];
        next.rollback_frames = p[16];
        next.stocks = p[17];
        next.minutes = p[18];
        for (int i = 0; i < count; ++i) {
            const uint8_t *record = p + roster_header + i * record_size;
            if (!read_pick(record + 6, next.picks[i])) return false;
            next.tags[i] = display_tag(record + 10, tag_size);
            if (i == 0) continue;
            sockaddr_in addr{};
            addr.sin_family = AF_INET;
            addr.sin_addr.s_addr = htonl(read32(record));
            addr.sin_port = htons(uint16_t((record[4] << 8) | record[5]));
            if (!addr.sin_port || addr.sin_addr.s_addr == INADDR_ANY) return false;
            next.addresses[i] = address_text(addr);
            for (int j = 0; j < i; ++j)
                if (i != me && j != me && next.addresses[j] == next.addresses[i]) return false;
        }
        // A roster can cross our own update or move us to another slot after a departure.
        next.picks[me] = v.picks[v.local_player];
        for (int i = count; i < NETPLAY_MAX_PLAYERS; ++i) {
            next.picks[i] = {};
            next.tags[i].clear();
            next.addresses[i].clear();
        }
        v = std::move(next);
        return true;
    }

    bool read_ping(int slot, const uint8_t *p, int n, uint64_t now) {
        if (host() ? n != 12 : n < roster_header) return false;
        auto &link = links[slot];
        uint32_t rev = read32(p + 4);
        if (!rev) return false;
        if (rev > link.revision) {
            if (host()) {
                if (!read_pick(p + 8, v.picks[slot])) return false;
            } else if (!read_roster(p, n)) return false;
            link.revision = rev;
            // START pins both revisions. A newer roster also cancels an incomplete transfer.
            if (v.state == NP_LOBBY_STARTING) {
                cancel_start(host() ? "Another player's pick changed. Ready up again." : "Start cancelled. Ready up again.");
            } else if (host()) changed();
        }
        send(link, Pong, Bytes(p, p + 4));
        if (v.state == NP_LOBBY_JOINING || v.state == NP_LOBBY_POST_MATCH) {
            if (host()) {
                for (int i = 1; i < v.player_count; ++i)
                    if (!links[i].revision) return true;
            }
            enter(NP_LOBBY_CONNECTED, "Connected");
            keepalive(now);
        }
        return true;
    }

    void reply(int slot, Message type, int extra = -1) const {
        Bytes b;
        append32(b, attempt);
        if (extra >= 0) b.push_back(uint8_t(extra));
        send(links[slot], type, b);
    }

    void send_chunks(uint64_t now) {
        for (int slot = 1; slot < v.player_count; ++slot) {
            const auto &link = links[slot];
            if (link.confirmed) continue;
            for (int i = 0; i < tx.count; ++i) {
                if (link.received[i]) continue;
                Bytes b;
                append32(b, attempt);
                append32(b, link.revision);
                append32(b, revision);
                b.push_back(uint8_t(i));
                b.push_back(uint8_t(tx.count));
                auto first = tx.config.begin() + i * chunk_size;
                b.insert(b.end(), first, first + std::min(chunk_size, tx.size - i * chunk_size));
                send(link, Start, b);
            }
        }
        tx.next = now + 100;
    }

    void cancel_start(const char *reason) {
        port_netplay_cancel_config();
        enter(NP_LOBBY_CONNECTED, reason);
        v.picks[v.local_player].ready = 0;
        changed();
    }

    void reject(Rejection code, const char *reason) {
        tx.rejection = code;
        reply(0, StartNak, code);
        cancel_start(reason);
    }

    bool read_chunk(const uint8_t *p, int n, uint64_t now) {
        if (n <= start_header || n > start_header + chunk_size) return false;
        auto &server = links[0];
        uint32_t id = read32(p);
        int i = p[12], count = p[13], size = n - start_header;
        // If START overtook a roster update, wait for the retransmitted roster and chunk.
        if (!id || id < attempt || read32(p + 8) != server.revision || i >= count || count > max_chunks ||
            (i + 1 != count && size != chunk_size)) return false;
        if (id > attempt) {
            if (v.state != NP_LOBBY_CONNECTED) return false;
            attempt = id;
            reset_transfer();
            tx.count = count;
            tx.deadline = now + timeout_ms;
            if (!v.picks[v.local_player].ready || read32(p + 4) != revision) {
                reject(PickChanged, "Your pick changed. Ready up again.");
                return true;
            }
            enter(NP_LOBBY_STARTING, "Receiving match settings...");
        }
        if (tx.rejection) {
            reply(0, StartNak, tx.rejection);
            return true;
        }
        if (v.state != NP_LOBBY_STARTING || count != tx.count || read32(p + 4) != revision)
            return false;
        if (server.confirmed) return true;
        std::memcpy(tx.config.data() + i * chunk_size, p + start_header, size);
        server.received[i] = true;
        if (i + 1 == count) tx.size = i * chunk_size + size;
        for (int j = 0; j < count; ++j) {
            if (!server.received[j]) {
                reply(0, ChunkAck, i);
                return true;
            }
        }

        if (!port_netplay_apply_config(tx.config.data(), tx.size, v.player_count)) {
            reject(InvalidConfig, "Could not apply the host's match settings.");
        } else {
            server.confirmed = true;
            tx.next = now;
            v.status = "Waiting for the other players...";
        }
        return true;
    }

    bool read_reply(int slot, Message type, const uint8_t *p, int n, uint64_t now) {
        if (v.state != NP_LOBBY_STARTING || n != (type == StartAck || type == CommitAck ? 4 : 5) ||
            read32(p) != attempt) return false;
        auto &link = links[slot];
        if (tx.handoff) {
            if (type == CommitAck) link.committed = true;
            return true;
        }
        if (type == ChunkAck) {
            if (p[4] >= tx.count) return false;
            link.received[p[4]] = true;
        } else if (type == StartAck) {
            link.confirmed = true;
            for (int i = 1; i < v.player_count; ++i)
                if (!links[i].confirmed) return true;
            tx.handoff = now + 150;
            tx.next = now;
            v.status = "Starting match...";
        } else if (type == StartNak) {
            switch (p[4]) {
            case InvalidConfig: cancel_start("Another player could not apply the match settings."); break;
            case PickChanged: cancel_start("Another player's pick changed. Ready up again."); break;
            case Incomplete: cancel_start("Another player did not receive all match settings."); break;
            default: return false;
            }
        }
        return true;
    }

    void add_guest(const sockaddr_in &from, uint32_t id, bool matches, const uint8_t *tag, uint64_t now) {
        Link guest;
        guest.addr = from;
        guest.session = id;
        guest.last_seen = now;
        if (!matches) {
            send(guest, Refuse);
            if (v.state == NP_LOBBY_HOSTING) v.status = v.failure = wrong_build;
            return;
        }
        for (int i = 1; i < v.player_count; ++i) {
            const auto &link = links[i];
            if (link.addr.sin_addr.s_addr == from.sin_addr.s_addr && link.addr.sin_port == from.sin_port) {
                if (link.session == id) keepalive(now);
                return;
            }
        }
        if (v.player_count >= v.max_players || (v.state != NP_LOBBY_HOSTING && v.state != NP_LOBBY_CONNECTED))
            return send(guest, Refuse, {1});
        int slot = v.player_count++;
        links[slot] = guest;
        v.addresses[slot] = address_text(from);
        v.tags[slot] = display_tag(tag, tag_size);
        if (v.tags[slot].empty()) {
            // Keep default names stable and distinct even if a middle slot was vacated.
            int number = 1;
            do {
                v.tags[slot] = "GUEST " + std::to_string(number++);
            } while (std::find(v.tags, v.tags + slot, v.tags[slot]) != v.tags + slot);
        }
        v.picks[slot] = {uint8_t(port_netplay_fighter_kind(0)), 0, 0, 0};
        enter(NP_LOBBY_CONNECTED, "Connected");
        changed();
    }

    void remove_guest(int slot, const char *reason) {
        if (v.state == NP_LOBBY_STARTING) cancel_start(reason);
        --v.player_count;
        for (int i = slot; i < v.player_count; ++i) {
            links[i] = links[i + 1];
            v.addresses[i] = v.addresses[i + 1];
            v.tags[i] = v.tags[i + 1];
            v.picks[i] = v.picks[i + 1];
        }
        links[v.player_count] = {};
        v.addresses[v.player_count].clear();
        v.tags[v.player_count].clear();
        v.picks[v.player_count] = {};
        if (v.player_count == 1) {
            v.picks[0].ready = 0;
            if (v.max_players == 2) return enter(NP_LOBBY_IDLE, reason);
            enter(NP_LOBBY_HOSTING, "Hosting. Waiting for another player.");
        } else {
            v.status = reason;
        }
        changed();
    }

    void receive(const sockaddr_in &from, const uint8_t *packet, int size, uint64_t now) {
        if (lobby_trace())
            port_log("SSB64 LobbyTrace: recv type %d from %s:%u len %d state %d players %d\n",
                     size > 4 ? int(packet[4]) : -1, LogPeer(inet_ntoa(from.sin_addr)).c_str(),
                     unsigned(ntohs(from.sin_port)), size, int(v.state), v.player_count);
        if (size < header_size || std::memcmp(packet, "SRNL", 4) || packet[5] != wire_version) return;
        auto type = Message(packet[4]);
        bool matches = read32(packet + 6) == build;
        uint32_t id = read32(packet + 10);
        const uint8_t *p = packet + header_size;
        int n = size - header_size;
        if (host() && type == Hello && n == tag_size && !tx.handoff)
            return add_guest(from, id, matches, p, now);

        int slot = first_link();
        for (; slot < end_link(); ++slot) {
            const auto &link = links[slot];
            if (from.sin_addr.s_addr == link.addr.sin_addr.s_addr && from.sin_port == link.addr.sin_port &&
                id == link.session) break;
        }
        if (slot == end_link()) return;
        auto &link = links[slot];
        if (v.state == NP_LOBBY_JOINING && type == Refuse)
            return enter(NP_LOBBY_ERROR, n ? "Lobby full or already starting." : wrong_build);
        if (!matches) return;
        if (tx.handoff && type != Commit && type != CommitAck) return;
        if (type == Bye && n == 0) {
            if (host()) return remove_guest(slot, "A player left.");
            if (v.state == NP_LOBBY_STARTING) port_netplay_cancel_config();
            return enter(NP_LOBBY_IDLE, "The host left.");
        }

        bool valid = false;
        if (type == Ping) {
            valid = read_ping(slot, p, n, now);
        } else if (v.state == NP_LOBBY_CONNECTED || v.state == NP_LOBBY_STARTING) {
            if (type == Pong && n == 4) {
                uint32_t rtt = uint32_t(now) - read32(p);
                if (rtt <= timeout_ms) {
                    link.ping_ms = int(rtt);
                    valid = true;
                }
            } else if (!host() && type == Start) {
                valid = read_chunk(p, n, now);
            } else if (!host() && type == Commit && n == 4 && read32(p) == attempt &&
                       v.state == NP_LOBBY_STARTING && link.confirmed) {
                if (!tx.handoff) tx.handoff = now + 40;
                reply(0, CommitAck);
                valid = true;
            } else if (host() && (type == ChunkAck || type == StartAck || type == StartNak || type == CommitAck)) {
                valid = read_reply(slot, type, p, n, now);
            }
        }
        if (valid) link.last_seen = now;
    }

    void poll() {
        if (sock == invalid_socket) return;
        uint64_t now = clock();
        // Bound the work per frame even if packets arrive faster than the game drains them.
        for (int i = 0; i < 32; ++i) {
            uint8_t packet[header_size + start_header + chunk_size + 1];
            sockaddr_in from{};
#ifdef _WIN32
            int len = sizeof(from);
#else
            socklen_t len = sizeof(from);
#endif
            int n = int(recvfrom(sock, reinterpret_cast<char *>(packet), sizeof(packet), 0,
                                 reinterpret_cast<sockaddr *>(&from), &len));
            if (n < 0) {
#ifdef _WIN32
                if (WSAGetLastError() == WSAECONNRESET) continue; // stale ICMP error, not an empty queue
#endif
                break;
            }
            receive(from, packet, n, now);
            if (sock == invalid_socket) return;
        }

        if (tx.handoff) {
            if (host() && now >= tx.next) {
                for (int i = 1; i < v.player_count; ++i)
                    if (!links[i].committed) reply(i, Commit);
                tx.next = now + 20;
            }
            if (now < tx.handoff) return;
            const char *addresses[NETPLAY_MAX_PLAYERS] = {};
            for (int i = 0; i < v.player_count; ++i) addresses[i] = v.addresses[i].c_str();
            enter(NP_LOBBY_IN_MATCH, "In match");
            if (online_css && v.player_count == 2) {
                port_netplay_set_online_opponent(v.tags[1 - v.local_player].c_str());
                /* Falls back to the direct battle itself when no lockstep session can start (legacy core). */
                port_netplay_begin_online(v.local_player, addresses, v.player_count, v.local_port, 0);
                return;
            }
            return port_netplay_begin_match(v.local_player, addresses, v.player_count, v.local_port);
        }
        v.ping_ms = -1;
        for (int i = end_link() - 1; i >= first_link(); --i) {
            const int limit = v.state == NP_LOBBY_JOINING ? join_timeout_ms : timeout_ms;
            if (now - links[i].last_seen >= uint64_t(limit)) {
                if (host()) {
                    remove_guest(i, "connection lost");
                    if (sock == invalid_socket) return;
                    continue;
                }
                if (v.state == NP_LOBBY_STARTING) port_netplay_cancel_config();
                enter(NP_LOBBY_IDLE, v.state == NP_LOBBY_JOINING ? no_answer : "connection lost");
                v.failure = v.status;
                return;
            }
            v.ping_ms = std::max(v.ping_ms, links[i].ping_ms);
        }
        if (v.state == NP_LOBBY_HOSTING) return;
        if (v.state == NP_LOBBY_STARTING) {
            if (now >= tx.deadline) {
                if (host()) cancel_start("No match confirmation received.");
                else reject(Incomplete, "Match settings timed out.");
            } else if (now >= tx.next) {
                if (host()) send_chunks(now);
                else if (links[0].confirmed) {
                    reply(0, StartAck);
                    tx.next = now + 20;
                }
            }
        }
        if (v.state == NP_LOBBY_CONNECTED) {
            auto &pick = v.picks[v.local_player];
            uint8_t disabled = port_netplay_tap_jump_disabled_local() != 0;
            if (pick.tap_jump_disabled != disabled) {
                pick.tap_jump_disabled = disabled;
                changed();
            }
        }
        if (now >= next_ping) keepalive(now);
    }
};

Lobby::Lobby(Clock clock) : impl(std::make_unique<Impl>(clock)) {}
Lobby::~Lobby() = default;
const LobbyView &Lobby::view() const { return impl->v; }
void Lobby::host(int port, int max_players) { impl->open(0, port, nullptr, max_players); }
void Lobby::join(const char *address, int port) { impl->open(1, port, address); }
void Lobby::poll() { impl->poll(); }

void Lobby::leave() {
    const auto &v = view();
    if (v.state == NP_LOBBY_IN_MATCH || (v.state == NP_LOBBY_STARTING && impl->tx.handoff)) {
        // GekkoNet owns the socket until the scene exits.
        impl->leave_after_match = true;
        impl->v.status = "Leaving when the match ends.";
        return;
    }
    if (v.state == NP_LOBBY_STARTING) port_netplay_cancel_config();
    if (impl->sock != invalid_socket)
        for (int i = impl->first_link(); i < impl->end_link(); ++i) impl->send(impl->links[i], Bye);
    impl->enter(NP_LOBBY_IDLE, "Left the lobby.");
}

void Lobby::set_pick(int fkind, int costume, bool ready) {
    auto &v = impl->v;
    if (v.state != NP_LOBBY_CONNECTED || !valid_pick(fkind, costume)) return;
    auto &p = v.picks[v.local_player];
    if (p.fkind == fkind && p.costume == costume && (p.ready != 0) == ready) return;
    p.fkind = uint8_t(fkind);
    p.costume = uint8_t(costume);
    p.ready = ready;
    impl->changed();
}

void Lobby::set_settings(int stage, int delay, int rollback) {
    auto &v = impl->v;
    if (v.state != NP_LOBBY_CONNECTED || v.local_player != 0 || !valid_settings(stage, delay, rollback)) return;
    v.stage_kind = stage;
    v.delay = delay;
    v.rollback_frames = rollback;
    impl->changed();
}

void Lobby::set_rules(int stocks, int minutes) {
    auto &v = impl->v;
    if ((v.state != NP_LOBBY_CONNECTED && v.state != NP_LOBBY_HOSTING) || !impl->host() ||
        stocks < 1 || stocks > 9 || minutes < 1 || minutes > 8) return;
    v.stocks = stocks;
    v.minutes = minutes;
    impl->changed();
}

void Lobby::start() {
    auto &v = impl->v;
    if (!v.can_start()) return;
    impl->reset_transfer();
    auto &tx = impl->tx;
    uint32_t seed = uint32_t(std::time(nullptr)) ^ uint32_t(impl->random());
    uint32_t size = port_netplay_build_config(v.picks, v.player_count, v.stage_kind, v.delay, v.rollback_frames,
                                               v.stocks, v.minutes, seed, tx.config.data(), uint32_t(tx.config.size()));
    if (!size || size > tx.config.size()) return impl->cancel_start("Could not build match settings. Check costumes.");
    if (!port_netplay_apply_config(tx.config.data(), size, v.player_count))
        return impl->cancel_start("Could not apply the match settings locally.");

    ++impl->attempt;
    uint64_t now = impl->clock();
    tx.size = int(size);
    tx.count = (tx.size + chunk_size - 1) / chunk_size;
    tx.deadline = now + timeout_ms;
    impl->enter(NP_LOBBY_STARTING, "Sending match settings...");
    impl->keepalive(now);
    impl->send_chunks(now);
}

void Lobby::on_match_end(int reason) {
    auto &v = impl->v;
    if (v.state != NP_LOBBY_IN_MATCH) return;
    v.last_result = reason == 1 ? "Opponent disconnected" : reason == 2 ? "Desync" : "Match ended normally";
    v.ping_ms = -1;
    for (auto &pick : v.picks) pick.ready = 0;
    uint64_t now = impl->clock();
    for (int i = impl->first_link(); i < impl->end_link(); ++i) {
        auto &link = impl->links[i];
        ++link.session; // Ignore late lobby packets from before the battle.
        link.revision = 0;
        link.last_seen = now;
        link.ping_ms = -1;
    }
    impl->revision = 1;
    impl->attempt = 0;
    impl->reset_transfer();
    if (!impl->bind_port()) return;
    impl->enter(NP_LOBBY_POST_MATCH, "Waiting for the other players to return...");
    if (impl->leave_after_match || impl->online_css) return leave(); // a hosted room's CSS session is over
    impl->keepalive(now);
}

void Lobby::set_online_css(bool on) { impl->online_css = on; }

Lobby &menu_lobby() {
    static Lobby instance;
    return instance;
}

} // namespace netplay

extern "C" void port_log(const char *fmt, ...);

extern "C" {
void port_netplay_lobby_poll(void) {
    netplay::menu_lobby().poll();
    /* Log every lobby state, roster size or status change, so players' logs show why a join or start failed. */
    static int last_state = -1, last_count = -1;
    static const char *last_status = nullptr;
    const auto &v = netplay::menu_lobby().view();
    if (v.state != last_state || v.player_count != last_count || v.status != last_status) {
        port_log("SSB64 Lobby: state %d, %d/%d players, slot %d: %s\n", (int)v.state, v.player_count,
                 v.max_players, v.local_player + 1, v.status ? v.status : "");
        last_state = v.state;
        last_count = v.player_count;
        last_status = v.status;
    }
    sloppi_client_poll();
}
void port_netplay_lobby_on_match_end(int reason) { netplay::menu_lobby().on_match_end(reason); }
int port_netplay_lobby_state(void) { return netplay::menu_lobby().view().state; }
const char *port_netplay_lobby_status_text(void) { return netplay::menu_lobby().view().status; }
int port_netplay_lobby_in_match(void) {
    return port_netplay_lobby_state() == NP_LOBBY_IN_MATCH || sloppi_client_state() == SLOPPI_CLI_IN_MATCH;
}
}
