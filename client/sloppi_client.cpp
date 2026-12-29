/**
 * sloppi_client.cpp - WinHTTP REST + WebSocket client for the Sloppi online service.
 *
 * All network I/O runs off the game thread (one command worker + one WS reader thread).
 * The game thread only reads mutex-guarded snapshots and pumps sloppi_client_poll().
 */
#include "sloppi_client.h"
#include "sloppi_adapter.h"
#include "sloppi_ping.h"
#include "sloppi_consent.h"
#include "sloppi_secret.h"
#include "netplay_lobby.h"
#include "netplay_sanitize.h"
#include "netplay_telemetry.h"
#include "match_start.h"
#include "netplay_scene_bridge.h"

#include <libultraship/bridge/consolevariablebridge.h>
#include <nlohmann/json.hpp>
#include <SDL2/SDL_gamecontroller.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <filesystem>
#include <fstream>
#include <map>
#include <mutex>
#include <optional>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

// The test (test/test_sloppi_client.cpp) compiles this file with its own HttpRequest, to choose when each answer arrives.
#if defined(_WIN32) && !defined(SLOPPI_CLIENT_TEST)
#define SLOPPI_WINHTTP
#endif
#if defined(_WIN32) || defined(SLOPPI_CLIENT_TEST)
#undef SLOPPI_CURL // set by the build of the Linux version: the online service through libcurl (net_http.h, net_ws.h)
#endif
#if defined(SLOPPI_WINHTTP) || defined(SLOPPI_CLIENT_TEST) || defined(SLOPPI_CURL)
#define SLOPPI_HTTP
#endif

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <cerrno>
#include <fcntl.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>
#endif
#ifdef SLOPPI_CURL
#include "net_http.h"
#include "net_ws.h"
extern "C" uint32_t port_netplay_exact_id(void); /* netplay_gekko.cpp */
#endif
#ifdef SLOPPI_WINHTTP
#include <winhttp.h>
#pragma comment(lib, "winhttp.lib")
#else
typedef uint16_t INTERNET_PORT; /* non-Windows builds compile the client without WinHTTP */
#endif

extern "C" {
#include "port_log.h"
void syNetGekkoSetTimeLimit(int32_t minutes);
int port_netplay_spectate_begin(const uint8_t *cfg, uint32_t len, int players, const uint8_t *state,
                                uint32_t state_len); /* netplay_gekko.cpp */
#ifdef SRD_RMGK_CORE
/* port/netplay/rmgk_core_shim.cpp: logs only, and only with SSB64_NET_CORE=rmgk. */
int port_netplay_core_is_rmgk(void);
int32_t syNetGekkoOnlineActive(void); /* decomp/src/sys/netgekko.c */
int port_netplay_begin_online(int local_player, const char *const *addresses, int player_count, uint16_t local_port,
                              int ranked);
void port_netplay_rmgk_core_note_match(const char *mode, int slot, const char *peer_host, int peer_port, int delay,
                                       int prediction);
#endif
}

using json = nlohmann::json;

namespace {

// HTTPS through Caddy (Let's Encrypt). Passwords and access tokens must not cross the internet in clear text.
constexpr const char *kDefaultServerUrl = "https://sloppi64.analogueone.com";
constexpr const char *kServerUrlCVar = "gSloppi.ServerUrl";

constexpr char kOpponentDisconnected[] = "Opponent disconnected.";

// TAP JUMP in Ranked, whatever the players or the server say: everybody gets this, nobody's own switch counts.
// 0 is the normal controls (stick up jumps); 1 would be no stick jumps for anybody. Both players' programs build the
// match from it, and a watcher and a kept replay copy what the match ran with.
constexpr uint8_t kRankedTapJumpDisabled = 0;

struct LeaderboardEntry {
    std::string friend_code;
    int rating = 1500;
    int wins = 0;
    int losses = 0;
    int main_fkind = -1; /* most-played fighter from reported matches, -1 if none (leaderboard) */
};

/* ONLINE NOW row. */
/* Spectate_data carries base64 (spectate.py). */
std::string Base64Encode(const uint8_t *p, size_t n) {
    static const char kAlpha[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    out.reserve((n + 2) / 3 * 4);
    for (size_t i = 0; i < n; i += 3) {
        const uint32_t v = (uint32_t(p[i]) << 16) | (i + 1 < n ? uint32_t(p[i + 1]) << 8 : 0) | (i + 2 < n ? p[i + 2] : 0);
        out.push_back(kAlpha[(v >> 18) & 63]);
        out.push_back(kAlpha[(v >> 12) & 63]);
        out.push_back(i + 1 < n ? kAlpha[(v >> 6) & 63] : '=');
        out.push_back(i + 2 < n ? kAlpha[v & 63] : '=');
    }
    return out;
}

bool Base64Decode(const std::string &in, std::vector<uint8_t> &out) {
    out.clear();
    if (in.size() % 4 != 0) return false;
    uint32_t v = 0;
    int bits = 0;
    for (size_t i = 0; i < in.size(); ++i) {
        const char c = in[i];
        int d;
        if (c >= 'A' && c <= 'Z') d = c - 'A';
        else if (c >= 'a' && c <= 'z') d = c - 'a' + 26;
        else if (c >= '0' && c <= '9') d = c - '0' + 52;
        else if (c == '+') d = 62;
        else if (c == '/') d = 63;
        else if (c == '=' && i + 2 >= in.size()) break;
        else return false;
        v = (v << 6) | uint32_t(d);
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out.push_back(uint8_t(v >> bits));
        }
    }
    return true;
}

/* viewer: the match being watched and the inputs received so far. */
struct SpectateView {
    std::string match_id, end_reason;
    int phase = 0; /* SLOPPI_SPECTATE_* */
    bool launched = false, ended = false, abort = false, rolling = false, started = false;
    int players = 0;
    uint32_t delay_ticks = 180;
    std::vector<uint8_t> cfg, state;
    std::vector<uint32_t> ticks; /* players per tick */
    std::vector<uint8_t> filled;
    uint32_t have = 0; /* ticks [0, have) are all here */
};

struct PresenceEntry {
    std::string friend_code, opponent, match_id;
    int state = 0;  /* SLOPPI_PRESENCE_* */
    int ranked = 0;
    int region = 0; /* 0 global, 1 us, 2 au */
    bool me = false;
};

struct TournamentEntry {
    std::string id;
    std::string name;
    std::string status;
    int players = 0;
    int max_players = 8;
};

struct StartggLink {
    int state = 0;
    std::string code, url, gamer_tag;
    uint64_t poll_ms = 0, expires_ms = 0;
};

/* Game sign-in by a code approved on the website. */
struct DevicePair {
    int state = 0; /* SLOPPI_PAIR_* */
    std::string device, code, url;
    uint64_t poll_ms = 0, expires_ms = 0;
};

struct SetEntry {
    std::string id, event, round, opponent, status;
    bool online = false;
    int best_of = 0, me = 0, them = 0;

    void ReadBanner(const json &j) {
        event = j.value("event_name", event);
        round = j.value("round_text", round);
    }

    void ReadScore(const json &j) {
        me = j.at("score").at(0).get<int>();
        them = j.at("score").at(1).get<int>();
    }
};

struct SetContext : SetEntry {
    int game = 1, picker = 0, last_stage = -1;
    std::vector<int> stages;
    bool reported = false;
    bool friendly = false;
    int opponent_friendly = -1, friendlies_done = 0;

    void ReadPicker(const json &j) {
        const auto &p = j.at("stage_picker");
        picker = p == "me" ? 1 : (p == "opponent" ? 2 : 0);
    }

    void ReadPairing(const json &j) {
        ReadBanner(j);
        ReadScore(j);
        ReadPicker(j);
        game = j.at("game_number").get<int>();
        best_of = j.at("best_of").get<int>();
        stages = j.at("stage_kinds").get<std::vector<int>>();
    }
};

struct Room {
    std::string id, code;
    std::string mode = "friendly";  // "ranked"/"unranked": a private Quick Play lobby
    int my_stage = 6;               // This player's Unranked stage pick
    netplay::LobbyView view;

    bool Read(const json &msg) {
        const auto &slots = msg.at("slots");
        id = msg.at("room_id").get<std::string>();
        code = msg.at("code").get<std::string>();
        mode = msg.value("mode", "friendly");
        view.max_players = msg.at("max_players").get<int>();
        view.local_player = msg.at("slot").get<int>();
        view.player_count = (int)slots.size();
        if (!slots.is_array() || view.max_players < 2 || view.max_players > NETPLAY_MAX_PLAYERS ||
            view.player_count > view.max_players || view.local_player < 0 || view.local_player >= view.player_count)
            return false;
        view.state = msg.at("started").get<bool>() ? NP_LOBBY_STARTING : NP_LOBBY_CONNECTED;
        view.stage_kind = msg.at("stage_kind").get<int>();
        view.stocks = msg.at("stocks").get<int>();
        view.minutes = msg.at("minutes").get<int>();
        view.delay = msg.value("delay", 2);
        view.rollback_frames = msg.value("rollback_frames", 7);
        for (int i = 0; i < view.player_count; ++i) {
            const auto &p = slots.at(i);
            if (p.at("slot").get<int>() != i) return false;
            view.tags[i] = p.at("tag").get<std::string>();
            view.picks[i] = {p.at("fkind").get<uint8_t>(), p.at("costume").get<uint8_t>(),
                             p.at("tap_jump_disabled").get<uint8_t>(), (uint8_t)p.at("ready").get<bool>()};
            if (i == view.local_player) my_stage = p.value("stage_pick", my_stage);
        }
        return !id.empty();
    }
};

bool IsQuickPlay(const std::string &mode) {
    return mode == "ranked" || mode == "unranked";
}

struct ActiveMatch {
    bool active = false;
    std::string match_id;
    std::string mode;
    std::string opponent;
    std::string udp_host;
    uint16_t udp_port = 7400;
    uint64_t session_token = 0;
    int slot = 0;
    int stage_kind = 6;
    int delay = 2;
    int rollback_frames = 7;
    uint32_t rng_seed = 1;
    NetplayPick p1 = { 0, 0, 0, 1 };
    NetplayPick p2 = { 1, 0, 0, 1 };
    bool adapter_started = false;
    bool match_launched = false;
    uint64_t launch_after_ms = 0;
    bool slow_asked = false; /* the question was put for this game */
    bool slow_held = false;  /* not asked: the number was shown for a moment */
    uint64_t slot_key = 0;
    uint64_t pair_keys[4] = {}; /* a room of 3 or 4: the secret shared with each other player */
    netplay::LobbyView room_view;
    std::vector<uint8_t> shared_settings;
    sloppi::Consent::Permission allowed[sloppi::kUploadKinds]; /* when its battle began: what may be uploaded of it */
};

enum class CmdKind {
    Register,
    Login,
    Logout,
    RefreshMe,
    SetPrivacy,
    SetWatching,
    WsConnect,
    WsSendJson,
    WsDisconnect,
    FetchLeaderboard,
    FetchTournaments,
    JoinTournament,
    PairStart,
    PairPoll,
    StartggLinkStart,
    StartggLinkStatus,
    StartggUnlink,
    FetchMySets,
    SubmitResult,
    UploadFile,
};

struct Command {
    CmdKind kind;
    std::string a;
    std::string b;
    std::string c;
    int i1 = 0;
    int i2 = 0;
    uint32_t u1 = 0;
    uint32_t u2 = 0;
    std::vector<int32_t> stocks;
    int fkind = -1; /* SubmitResult: this player's fighter, for the leaderboard "main" */
    json netcode;
    std::filesystem::path file; /* UploadFile: the replay */
    std::string logtail;
    uint64_t intent = 0;   /* sign-in commands: void once the player asks for another one, or signs out */
    std::string token;     /* the session that was signed in when this was queued (Enqueue) */
    std::string account;   /* SetPrivacy, SetWatching */
    uint64_t decision = 0; /* SetPrivacy (sloppi_consent.h) */
    std::string id;        /* SetPrivacy, "on": the setting's, as it belonged to what the player saw */
    sloppi::Consent::Permission allowed; /* UploadFile: the match's */
};

struct ParsedUrl {
    bool valid = false;
    bool secure = false;
    std::wstring host;
    INTERNET_PORT port = 80;
    std::wstring base_path;
};

std::wstring Utf8ToWide(const std::string &s) {
#ifdef SLOPPI_WINHTTP
    if (s.empty()) return {};
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), w.data(), n);
    return w;
#else
    return std::wstring(s.begin(), s.end());
#endif
}

std::string WideToUtf8(const std::wstring &w) {
#ifdef SLOPPI_WINHTTP
    if (w.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), s.data(), n, nullptr, nullptr);
    return s;
#else
    return std::string(w.begin(), w.end());
#endif
}

#ifndef SLOPPI_CURL // net_http.h has them
struct HttpResp {
    int status = 0;
    std::string body;
    std::string error;
};

HttpResp HttpRequest(const std::string &base_url, const std::string &method, const std::string &path,
                     const std::string &bearer_token, const std::string &content_type,
                     const std::string &body_bytes, const std::string &permission = {});
#endif

#ifdef SLOPPI_WINHTTP
ParsedUrl CrackServerUrl(const std::string &url_utf8) {
    ParsedUrl out;
    std::wstring wurl = Utf8ToWide(url_utf8);
    URL_COMPONENTS uc = {};
    uc.dwStructSize = sizeof(uc);
    wchar_t host_buf[256] = {};
    wchar_t path_buf[512] = {};
    uc.lpszHostName = host_buf;
    uc.dwHostNameLength = 255;
    uc.lpszUrlPath = path_buf;
    uc.dwUrlPathLength = 511;
    if (!WinHttpCrackUrl(wurl.c_str(), (DWORD)wurl.size(), 0, &uc)) {
        return out;
    }
    out.valid = true;
    out.secure = (uc.nScheme == INTERNET_SCHEME_HTTPS);
    out.host.assign(host_buf, uc.dwHostNameLength);
    out.port = uc.nPort;
    out.base_path.assign(path_buf, uc.dwUrlPathLength);
    while (!out.base_path.empty() && out.base_path.back() == L'/') {
        out.base_path.pop_back();
    }
    return out;
}

HttpResp HttpRequest(const std::string &base_url, const std::string &method, const std::string &path,
                     const std::string &bearer_token, const std::string &content_type,
                     const std::string &body_bytes, const std::string &permission) {
    HttpResp res;
    ParsedUrl u = CrackServerUrl(base_url);
    if (!u.valid) {
        res.error = "Invalid Sloppi server URL";
        return res;
    }
    HINTERNET hSession = WinHttpOpen(L"SloppiClient/0.1", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                     WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) {
        res.error = "WinHttpOpen failed";
        return res;
    }
    WinHttpSetTimeouts(hSession, 5000, 5000, 10000, 10000);
    HINTERNET hConnect = WinHttpConnect(hSession, u.host.c_str(), u.port, 0);
    if (!hConnect) {
        WinHttpCloseHandle(hSession);
        res.error = "Cannot connect to Sloppi server";
        return res;
    }
    std::wstring full_path = u.base_path + Utf8ToWide(path);
    std::wstring wmethod = Utf8ToWide(method);
    DWORD flags = u.secure ? WINHTTP_FLAG_SECURE : 0;
    HINTERNET hReq = WinHttpOpenRequest(hConnect, wmethod.c_str(), full_path.c_str(), nullptr,
                                        WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
    if (!hReq) {
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        res.error = "WinHttpOpenRequest failed";
        return res;
    }

    std::wstring headers;
    if (!content_type.empty()) {
        headers += L"Content-Type: " + Utf8ToWide(content_type) + L"\r\n";
    }
    if (!bearer_token.empty()) {
        headers += L"Authorization: Bearer " + Utf8ToWide(bearer_token) + L"\r\n";
    }
    if (!permission.empty()) headers += L"X-Sloppi-Permission: " + Utf8ToWide(permission) + L"\r\n";

    BOOL ok = WinHttpSendRequest(
        hReq,
        headers.empty() ? WINHTTP_NO_ADDITIONAL_HEADERS : headers.c_str(),
        headers.empty() ? 0 : (DWORD)-1L,
        body_bytes.empty() ? WINHTTP_NO_REQUEST_DATA : (LPVOID)body_bytes.data(),
        (DWORD)body_bytes.size(),
        (DWORD)body_bytes.size(),
        0);
    if (ok) ok = WinHttpReceiveResponse(hReq, nullptr);
    if (!ok) {
        DWORD err = GetLastError();
        res.error = "HTTP request failed (err " + std::to_string(err) + ")";
        WinHttpCloseHandle(hReq);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return res;
    }

    DWORD status = 0;
    DWORD status_sz = sizeof(status);
    WinHttpQueryHeaders(hReq, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                        WINHTTP_HEADER_NAME_BY_INDEX, &status, &status_sz, WINHTTP_NO_HEADER_INDEX);
    res.status = (int)status;

    for (;;) {
        DWORD avail = 0;
        if (!WinHttpQueryDataAvailable(hReq, &avail) || avail == 0) break;
        std::string chunk(avail, '\0');
        DWORD read = 0;
        if (!WinHttpReadData(hReq, chunk.data(), avail, &read) || read == 0) break;
        chunk.resize(read);
        res.body += chunk;
    }

    WinHttpCloseHandle(hReq);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);
    return res;
}
#endif

std::filesystem::path ResolveConfigPath() {
    const char *env = std::getenv("SSB64_SLOPPI_CONFIG");
    if (env && *env) return env;
#ifdef _WIN32
    const wchar_t *appdata = _wgetenv(L"APPDATA"); // a Windows user name can have letters that the plain one loses
    if (appdata && *appdata) {
        std::filesystem::path p = std::filesystem::path(appdata) / "BattleShip-Remix" / "sloppi_auth.json";
        std::error_code ec;
        std::filesystem::create_directories(p.parent_path(), ec);
        return p;
    }
#endif
#ifdef SLOPPI_CURL
    // $XDG_CONFIG_HOME/Sloppi64, or ~/.config/Sloppi64. Only the player can look into it: the file holds the sign-in (sloppi_secret.h).
    const char *config = std::getenv("XDG_CONFIG_HOME"), *home = std::getenv("HOME");
    std::filesystem::path base = config && config[0] == '/' ? std::filesystem::path(config)
                                 : home && home[0] == '/'   ? std::filesystem::path(home) / ".config"
                                                            : std::filesystem::path();
    if (!base.empty()) {
        std::error_code ec;
        std::filesystem::create_directories(base, ec);
        mkdir((base / "Sloppi64").c_str(), 0700); // it can be there already
        return base / "Sloppi64" / "sloppi_auth.json";
    }
#endif
    return "sloppi_auth.json";
}

std::string ResolveServerUrl() {
    const char *env = std::getenv("SSB64_SLOPPI_URL");
    if (env && *env) return std::string(env);
    const char *cv = CVarGetString(kServerUrlCVar, "");
    if (cv && *cv) return std::string(cv);
    return std::string(kDefaultServerUrl);
}

constexpr const char *kRefusalNote = "Software\\Sloppi64";
constexpr const char *kNotKept = "This PC can't save your upload choices. Trying again.";
constexpr const char *kOpenTwice = "Open twice: no uploads or saving here. Restart with one window open.";
constexpr const char *kNoLock = "Uploads are off: this PC can't save settings. Restart to try again.";
constexpr const char *kEndNotKept = "Signed out here, but this PC can't save that. Sign out again next time.";
constexpr const char *kLockLost = "Uploads are off: the settings are out of reach. Restart to try again.";

#ifndef _WIN32
bool Flushed(int file) {
#ifdef SLOPPI_CLIENT_TEST
    return file >= 0; // it saves many thousand times, and can't see a power cut
#else
    return fsync(file) == 0;
#endif
}
#endif

// Writes the text and waits until it is on the disk. `over` keeps the file where it is on the disk, to cover what it held.
bool PutOnDisk(const std::filesystem::path &path, const std::string &text, bool over = false) {
#ifdef _WIN32
    const DWORD share = over ? FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE : 0; // a program that only reads it need not stop this
    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, share, nullptr, over ? OPEN_EXISTING : CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    const bool ok = WriteFile(file, text.data(), (DWORD)text.size(), &written, nullptr) && written == text.size() && FlushFileBuffers(file);
    CloseHandle(file);
    return ok;
#else
    const int file = open(path.c_str(), over ? O_WRONLY | O_CLOEXEC : O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0600);
    if (file < 0) return false;
    size_t done = 0;
    while (done < text.size()) {
        const ssize_t wrote = write(file, text.data() + done, text.size() - done);
        if (wrote < 0 && errno == EINTR) continue;
        if (wrote <= 0) break;
        done += (size_t)wrote;
    }
    const bool ok = done == text.size() && Flushed(file);
    return close(file) == 0 && ok;
#endif
}

// One step: afterwards `to` is whole, either the old file or the new one.
bool MoveOver(const std::filesystem::path &from, const std::filesystem::path &to) {
#ifdef _WIN32
    return MoveFileExW(from.c_str(), to.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
    std::error_code ec;
    std::filesystem::rename(from, to, ec);
    if (ec) return false;
    const int folder = open(to.has_parent_path() ? to.parent_path().c_str() : ".", O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (folder >= 0) { // the new name has to be on the disk, too; some file systems can't say
        Flushed(folder);
        close(folder);
    }
    return true;
#endif
}

// The settings have one owner: the copy of the game that has this file open. Nobody else can open it until that copy ends, however it ends.
// Only the owner saves, uploads, and changes what is refused, so nothing is ever written behind its back. Which copy it is is decided when a
// copy starts. After that a copy can only stop being the owner: none ever takes over from another one.
class Ownership {
public:
    Ownership() = default;
    Ownership(const Ownership &) = delete;
    Ownership &operator=(const Ownership &) = delete;
    ~Ownership() { Release(); }
    bool Held() const { return file_ != kNone; }
    // False if the file is held no more, as in a network folder that could not be reached for too long.
    bool StillHeld() const {
#ifdef SLOPPI_CLIENT_TEST
        if (gone) return false;
#endif
#ifdef _WIN32
        BY_HANDLE_FILE_INFORMATION is;
        return Held() && GetFileInformationByHandle(file_, &is);
#else
        return Held() && fcntl(file_, F_GETFD) != -1;
#endif
    }
    bool Busy() const { return busy_; } // another copy has it, as far as the last try could tell
#ifdef SLOPPI_CLIENT_TEST
    bool gone = false;
    void Lose() { // somebody else can have the file now, and this copy has not noticed it
        Release();
        gone = true;
#ifdef _WIN32
        file_ = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
#else
        file_ = open("/dev/null", O_RDONLY);
#endif
    }
#endif
#ifdef _WIN32
    bool Take(const std::filesystem::path &path) {
        if (Held()) return true;
        file_ = CreateFileW(path.c_str(), GENERIC_WRITE | DELETE, 0, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_HIDDEN | FILE_FLAG_DELETE_ON_CLOSE, nullptr);
        busy_ = !Held() && GetLastError() == ERROR_SHARING_VIOLATION; // not: the file can't be made
        return Held();
    }
    void Release() {
        if (Held()) CloseHandle(file_);
        file_ = kNone;
    }

private:
    const HANDLE kNone = INVALID_HANDLE_VALUE;
    HANDLE file_ = INVALID_HANDLE_VALUE;
#else
    bool Take(const std::filesystem::path &path) {
        if (Held()) return true;
        file_ = open(path.c_str(), O_RDWR | O_CREAT | O_CLOEXEC, 0600);
        busy_ = Held() && flock(file_, LOCK_EX | LOCK_NB) != 0;
        if (busy_) Release();
        return Held();
    }
    void Release() {
        if (Held()) close(file_);
        file_ = kNone;
    }

private:
    static constexpr int kNone = -1;
    int file_ = kNone;
#endif
    bool busy_ = false;
};

std::filesystem::path Beside(const std::filesystem::path &path, const char *ending) {
    std::filesystem::path p(path);
    p += ending;
    return p;
}

// An answer of the server. Nothing, if any name in it is there twice in the same place: json would keep the last value and not say so, and nobody
// knows which one is meant.
json ParseAnswer(const std::string &body) {
    std::vector<std::set<std::string>> names; // of the objects that are open now
    bool twice = false;
    json j = json::parse(body, [&](int, json::parse_event_t event, json &parsed) {
        if (event == json::parse_event_t::object_start) names.emplace_back();
        else if (event == json::parse_event_t::object_end) names.pop_back();
        else if (event == json::parse_event_t::key) twice |= !names.back().insert(parsed.get<std::string>()).second;
        return true;
    }, false);
    return twice ? json(json::value_t::discarded) : j;
}

// What the server says about one setting: a real yes or no, or nothing.
std::optional<bool> YesOrNo(const json &j, const char *key) {
    if (!j.is_object() || !j.contains(key)) return std::nullopt;
    const auto &v = j[key];
    if (v.is_boolean()) return v.get<bool>();
    if (v == 0 || v == 1) return v.is_number_integer() ? std::optional(v == 1) : std::nullopt;
    return std::nullopt;
}
constexpr const char *kUploadKeys[sloppi::kUploadKinds] = { "opt_in_replays", "opt_in_debug" };

bool JsonBool(const json &j, const char *key, bool def = false) {
    if (!j.is_object() || !j.contains(key)) return def;
    const auto &v = j[key];
    if (v.is_boolean()) return v.get<bool>();
    if (v.is_number_integer()) return v.get<int>() != 0;
    return def;
}

#ifndef SLOPPI_HTTP
constexpr const char *kNoOnline = "This version has no online play.";
#endif

struct SloppiClient {
    std::mutex mu;
    std::condition_variable cv;
    std::deque<Command> queue;
    std::atomic<bool> running{ false };
    std::thread worker;

#ifdef SLOPPI_WINHTTP
    std::mutex ws_mu;
    HINTERNET ws_session = nullptr;
    HINTERNET ws_connect = nullptr;
    HINTERNET ws_handle = nullptr;
    std::thread ws_thread;
#endif
#ifdef SLOPPI_CURL
    NetWs ws;
    std::thread ws_thread;
#endif
    std::atomic<bool> ws_open{ false };

    /* Persisted & live state (guarded by mu) */
    std::string server_url;
    std::filesystem::path config_path;
    Ownership own;                  /* another copy of the game can have the settings */
    int state = SLOPPI_CLI_SIGNED_OUT;
    std::string friend_code;
    std::string access_token;
    std::string sealed_from, sealed_token; /* what the token was when it was sealed, and the result */
    std::string unopened;           /* the sealed token of the settings file, if Windows can't open it now */
    std::string file_token;         /* the token that the settings file has, if it could be opened */
    bool file_closed = false;       /* it has one that could not */
    bool closing = false;           /* the settings are let go for good: this copy writes nothing any more, there or in the registry */
    bool settings_known = false;    /* the server has said what this session's account allows */
    std::string saved_text;         /* the settings file as the owner last read or wrote it */
    bool plain_config = false;      /* the settings file is or may be an older version's, with a token or password as plain text */
    std::string plain_token;        /* that token */
    bool old_copy = false;          /* an older version's file is still there under its second name (OldFile) */
    std::optional<std::string> noted = ""; /* the refusals noted outside the settings file (sloppi_secret.h), as last known; none: unreadable */
    std::string note_place;         /* NoteName */
    bool note_ok = true;            /* the last try to read or write it worked */
    const char *save_problem = nullptr; /* what the player should know while the settings can't be saved */
    bool choice_at_risk = false;    /* it is that a refused upload, or the end of a session, is kept nowhere */
    uint64_t save_retry_ms = 0;     /* when to try again */
    uint64_t save_retry_delay_ms = 0;
    std::string auto_password;      /* only for an account auto mode made, and never saved: signs it in again once the token expires */
    bool config_unreadable = false; /* the saved sign-in exists but could not be read, and nobody has signed in since */
#ifdef SLOPPI_HTTP
    std::string status_text = "Sign in or create a Sloppi account.";
#else
    std::string status_text = kNoOnline;
#endif
    std::string opponent_code;
    int online_count = 0;
    int rating = 1500;
    int wins = 0;
    int losses = 0;
    sloppi::Consent consent;
    enum Switch { kOff, kOn, kWaiting, kChecking, kNotHere }; /* kWaiting: turned on, not confirmed; kChecking: the server has not said yet */
    struct Drawn { /* a switch as the menu last drew it, and what it was drawn from */
        Switch says = kNotHere;
        std::string account;
        std::string id; /* the server's (sloppi_consent.h) */
        uint64_t decision = 0; /* sloppi_consent.h: another one after every decision, and in every session */
        uint64_t since = 0, last = 0; /* when it was first and last drawn like this, without a pause */
        bool operator==(const Drawn &o) const { return says == o.says && account == o.account && id == o.id && decision == o.decision; }
    };
    Drawn drawn[sloppi::kUploadKinds];
    /* "Let others watch my matches". The server keeps it, and only what the server said in this session is shown: nothing is saved here. */
    std::optional<bool> watch;
    bool watch_heard = false;   /* the server has answered: an empty `watch` then means a server that has no such setting */
    bool watch_sending = false; /* a change is on its way */
    bool watch_failed = false;  /* the last change was not confirmed */
    std::optional<bool> watch_drawn; /* what the menu last drew, and a press can change */
    uint64_t watch_seen = 0;         /* when it was last drawn */
    uint64_t watch_since = 0;        /* and since when it has said that without a pause */
    static inline uint64_t look_ms = 500; /* a switch has to say OFF for so long before a press turns it on */
    static constexpr uint64_t kPauseMs = 500; /* and must not have been off the screen for so long */
    int64_t log_from = -1; /* where a debug log may begin in the game's log (netplay_telemetry.h), and the permit that says so */
    uint64_t log_permit = 0;
    uint64_t auth_intent = 0;       /* counts what the player asks for: signing in, creating an account, signing out */
    uint64_t privacy_retry_ms = 0;  /* when to tell the server again about a refusal it has not confirmed */
    uint64_t privacy_retry_delay_ms = 0;
    std::string region = "global"; /* Quick Play region: global, us or au */
    bool last_match_was_sloppi = false;
    bool quick_ranked = true;
    ActiveMatch match;
    Room room;
    int room_games = 0;
    bool close_room_adapter = false;
    int slow = 0, slow_ms = -1, slow_left = 0; // what sloppi_client_slow_connection says, while connecting
    std::string slow_accepted;                 // the room whose slow connection this player has said yes to
    std::vector<LeaderboardEntry> leaderboard;
    std::vector<PresenceEntry> presence;
    SpectateView spec;
    std::string online_base_id; /* the match an online-CSS session started as (its rematches stream as .gN) */
    std::string spectate_upload_id; /* where this battle's inputs go */
    int presence_counts[3] = { 0, 0, 0 }; /* online, searching, playing */
    bool presence_seen = false;
    std::vector<TournamentEntry> tournaments;
    StartggLink link;
    DevicePair pair;
    std::vector<SetEntry> my_sets;
    SetContext active_set;
    std::string cancelling_set;
    bool fetching_sets = false;

    /* C-string snapshot cache for game thread getters */
    std::string snap_friend_code;
    std::string snap_status;
    std::string snap_opponent;
    std::string snap_url;
    std::string snap_link_code, snap_link_url, snap_gamer_tag;
    std::string snap_set_id, snap_set_event, snap_set_round, snap_set_opponent, snap_set_status;

    /* Optional E2E autotest state (SSB64_SLOPPI_AUTO) */
    int auto_phase = 0;
    std::atomic<int> auto_sessions_ended{0};
    bool auto_next_begun = false;
    int auto_friendlies = 0;
    std::string auto_pick_key; /* last set/game/mode the pick-screen dwell was spent on */
    uint64_t auto_next_ms = 0;
    uint64_t auto_retry_ms = 0, auto_retry_delay_ms = 15000;
    bool auto_login_tried = false;

    static uint64_t NowMs() {
        return (uint64_t)std::chrono::duration_cast<std::chrono::milliseconds>(
                   std::chrono::steady_clock::now().time_since_epoch())
            .count();
    }

    static int RegionIndex(const std::string &name) {
        if (name == "us") return 1;
        if (name == "au") return 2;
        return 0;
    }

    static const char *RegionName(int index) {
        return (index == 1) ? "us" : (index == 2) ? "au" : "global";
    }

    std::string SearchingText() const {
        if (region == "us") return "Searching for a US opponent...";
        if (region == "au") return "Searching for an AU opponent...";
        return "Searching for opponent...";
    }

    // What an upload must never contain, as it is now.
    netplay::sanitize::Private PrivateValues(const std::string &also = {}) {
        auto out = netplay::sanitize::FromEnvironment();
        std::lock_guard<std::mutex> lk(mu);
        for (const auto &held : {also, access_token, auto_password, pair.device, pair.code, link.code, room.code})
            if (!held.empty()) out.tokens.push_back(held);
        if (match.slot_key) out.tokens.push_back(std::to_string(match.slot_key));
        for (const uint64_t key : match.pair_keys)
            if (key) out.tokens.push_back(std::to_string(key));
        return out;
    }

    // What must outlive this process whether or not the settings file can be written: which account refused which uploads, and whether some
    // of that is lost.
    json ChoicesLocked() const {
        json out = json::object(), refused = json::object(); // "off" decisions to repeat until the server confirms them
        for (const auto &r : consent.Saved()) refused[r.first] = { { "replays", r.second[0] }, { "debug", r.second[1] } };
        if (!refused.empty()) out["uploads_refused"] = std::move(refused);
        if (const auto *known = consent.KnownSinceLost()) out["uploads_unknown_except"] = *known;
        return out;
    }
    // Throws if any of it is not as ChoicesLocked wrote it.
    static void RestoreChoices(const json &saved, sloppi::Consent &to) {
        if (!saved.is_object()) throw std::runtime_error("not choices");
        if (saved.contains("uploads_refused"))
            for (const auto &r : saved["uploads_refused"].get<std::map<std::string, std::map<std::string, bool>>>())
                to.Restore(r.first, r.second.at("replays"), r.second.at("debug"));
        if (saved.contains("uploads_unknown_except")) to.Lost(saved["uploads_unknown_except"].get<std::set<std::string>>());
    }
    static bool HasPlainText(const json &settings) { return settings.contains("access_token") || settings.contains("auto_password"); }

    // Whether this copy owns the settings. If it does not any more, as when a network folder could not be reached for too long, it never does again.
    bool OwnsLocked() {
        if (own.StillHeld()) return true;
        if (!own.Held()) return false;
        own.Release();
        DropOptInsLocked();
        consent.SignedIn(consent.Account()); // off for good
        save_problem = choice_at_risk ? "Uploads are off, but that can't be saved. Use My account." : kLockLost;
        save_retry_ms = privacy_retry_ms = 0;
        return false;
    }

    // Asks only what the account allows. The connection for matches stays as it is: a new one would end a queue, a room or a match.
    // `again`: a match was set up, and the player can have changed that on the website or another PC since the last answer.
    void AskSettingsLocked(bool again = false) {
        if ((settings_known && !again) || access_token.empty() || !own.Held()) return;
        Command ask{ CmdKind::RefreshMe };
        ask.i1 = 1;
        queue.push_back(std::move(ask));
        cv.notify_one();
    }

    void AskWatchingLocked() {
        if (access_token.empty()) return;
        if (std::any_of(queue.begin(), queue.end(), [](const Command &cmd) { return cmd.kind == CmdKind::RefreshMe; })) return;
        Command ask{ CmdKind::RefreshMe };
        ask.i1 = 1;
        queue.push_back(std::move(ask));
        cv.notify_one();
    }

    // What the row of the menu says. A row that comes onto the screen asks again: the website or another PC can have changed it.
    const char *WatchTextLocked() {
        const uint64_t now = NowMs();
        const bool came = !watch_seen || now - watch_seen >= kPauseMs;
        if (came) {
            watch_failed = false;
            AskWatchingLocked();
        }
        watch_seen = now;
        const std::optional<bool> says = access_token.empty() || watch_sending ? std::nullopt : watch;
        if (came || says != watch_drawn) watch_since = now;
        watch_drawn = says;
        if (access_token.empty()) return "SIGN IN";
        if (watch_sending) return "SENDING";
        if (!watch) return watch_heard ? "NOT YET" : "CHECKING";
        return *watch ? "ON" : "OFF";
    }

    const char *WatchHelpLocked() const {
        if (watch_failed) return "THAT DID NOT GO THROUGH. LOOK, THEN TRY AGAIN";
        if (watch_heard && !watch && !watch_sending) return "THIS SERVER DOES NOT HAVE THIS SETTING YET";
        return "LIVE ONLINE MATCHES. TOURNAMENT SETS ALWAYS SHOW";
    }

    // The player presses the row. It changes only from what the screen says now, and one change at a time. To ON, which lets others see, only
    // once OFF has been there long enough to be read: a second quick press would undo the first one unseen.
    bool PressWatchLocked() {
        const std::optional<bool> was = std::exchange(watch_drawn, std::nullopt);
        if (access_token.empty() || watch_sending) return false;
        if (!was || was != watch) {
            if (!watch) watch_heard = false, AskWatchingLocked(); /* CHECKING or NOT YET: ask once more */
            return false;
        }
        if (!*was && NowMs() - watch_since < look_ms) {
            watch_drawn = was; /* it still says OFF */
            return false;
        }
        Command cmd{ CmdKind::SetWatching };
        cmd.i2 = !*watch;
        cmd.account = friend_code;
        cmd.token = access_token;
        queue.push_back(std::move(cmd));
        watch_sending = true;
        watch_failed = false;
        cv.notify_one();
        return true;
    }

    // The answer to a change. It counts only for the session that asked, and only if it is about its account and says what was asked for.
    void WatchAnswerLocked(const Command &cmd, int status, const json &j) {
        if (cmd.token != access_token) return;
        watch_sending = false;
        const bool stored = status == 200 && j.is_object() && j.contains("friend_code") && j["friend_code"] == cmd.account &&
                            YesOrNo(j, "allow_watching") == (cmd.i2 != 0);
        if (stored) {
            watch = cmd.i2 != 0;
            watch_heard = true;
            return;
        }
        watch.reset(); /* nobody knows what counts: show neither, and ask */
        watch_heard = false;
        watch_failed = true;
        AskWatchingLocked();
    }

    // The game closes. What still comes in after this is not saved and turns nothing on.
    void CloseSettingsLocked() {
        // The last chance to keep what the player chose, also if an older version of the game has written the file since.
        if (save_retry_ms || !consent.Saved().empty()) SaveConfigLocked();
        closing = true;
        own.Release();
        DropOptInsLocked();
        consent.SignedIn(consent.Account());
    }

    // True if the settings file may be replaced: what is in it now can be read, or there is none.
    bool MayReplaceLocked() {
        MakeFolder();
        if (Missing(config_path)) {
            if (Missing(OldFile())) plain_config = false; // somebody deleted it
            saved_text.clear();
            return true;
        }
        std::string now;
        if (!ReadText(config_path, &now)) return false;
        if (now != saved_text) { // only an older version of the game, which knows no owner, or a person: a token in it must be overwritten
            const json j = json::parse(now, nullptr, false);
            plain_config = !j.is_object() || HasPlainText(j);
            saved_text = now;
        }
        return true;
    }

    // The name of a value in the registry. It has a hash of the place of the settings file in it: a game with another file has nothing to do with this
    // one. The folder is taken as it really is, however it was spelled.
    std::string NoteName(const char *what) {
        if (note_place.empty()) {
            std::error_code ec;
            std::filesystem::path folder = std::filesystem::weakly_canonical(config_path.parent_path(), ec);
            if (ec) folder = config_path.parent_path();
            auto place = (folder / config_path.filename()).native();
#ifdef _WIN32
            CharLowerBuffW(place.data(), (DWORD)place.size()); // the same file with other letters
#endif
            note_place = Mark(std::string((const char *)place.data(), place.size() * sizeof(place[0])));
        }
        return std::string(what) + " " + note_place;
    }

    // Puts what was refused into the registry, or removes it if that is nothing. True if the registry has it now.
    bool NoteLocked(const json &left) {
        const std::string note = left.empty() ? std::string() : left.dump();
        if (note_ok && noted == note) return true;
        std::string now = note; // or what is there now, if it did not work or only in part
        const std::string name = NoteName(sloppi::kRefusals);
        note_ok = sloppi::NoteRefusals(kRefusalNote, note, name.c_str());
        if (note_ok || sloppi::NotedRefusals(kRefusalNote, &now, name.c_str())) noted = now;
        return note_ok; // not if it can be read back but Windows does not say that it is on the disk: then it is tried again
    }

    // A session has ended. If the settings file has it, or gets it back, the next start must not use it, whatever the server has heard, and also if the
    // file can't be written now or this copy may not write it. So that is noted before anything else. False if this PC can't keep it.
    bool MarkEndedLocked(const std::string &token) {
        if (closing || token.empty() || token != file_token) return true; // or the file never had it
        return sloppi::NoteRefusals(kRefusalNote, "1", MarkName(token).c_str());
    }
    std::string MarkName(const std::string &token) { return NoteName(sloppi::kSignedOut) + " " + Mark(token); }

    // The settings file could not be written. True unless it has a sign-in that is over, and the next start would not know.
    bool EndIsKeptLocked() {
        if (config_unreadable || !unopened.empty()) return true; // nobody has ended it
        if (file_token.empty()) return !file_closed;
        return file_token == access_token || sloppi::NoteRefusals(kRefusalNote, "1", MarkName(file_token).c_str());
    }

    // Tells one session from another, and nothing else about it.
    static std::string Mark(const std::string &token) {
        uint64_t hash = 14695981039346656037ull; // FNV-1a
        for (const unsigned char c : token) hash = (hash ^ c) * 1099511628211ull;
        char text[17];
        std::snprintf(text, sizeof(text), "%016llx", (unsigned long long)hash);
        return text;
    }

    // Saves the settings. If that fails the player is told, and it is tried again until it works, at the latest when the game closes. The
    // sign-in token is sealed by Windows (sloppi_secret.h), and passwords are never written.
    void SaveConfigLocked() {
        if (config_path.empty() || !OwnsLocked()) return;
        if (sealed_from != access_token) { /* Windows takes a moment, and this can run on the game's thread */
            sealed_token = sloppi::SealSecret(access_token);
            sealed_from = sealed_token.empty() ? std::string() : access_token;
        }
        const bool sealed = sealed_from == access_token;
        const bool may = MayReplaceLocked();
        const json choices = ChoicesLocked();
        json j = choices;
        j["friend_code"] = friend_code;
        const std::string sign_in = access_token.empty() ? unopened : sealed_token;
        j["sign_in"] = sign_in;
        j["region"] = region;
        const std::string text = j.dump(2);
        // The file has the only copy of a sign-in: one of an older version that Windows can't protect now, or one that could not be read.
        const bool only_copy = config_unreadable || (!sealed && plain_config && access_token == plain_token);
        const bool write = may && !only_copy && text != saved_text, saved = write ? WriteConfigLocked(text) : may && !only_copy;
        if (saved) {
            if (!access_token.empty()) file_token = sealed ? access_token : std::string();
            else if (unopened.empty()) file_token.clear();
            file_closed = !unopened.empty();
            // What is noted about the sessions that the file had before is not needed any more. A sign-in that can't be opened now is still in it.
            if (write && unopened.empty()) sloppi::ForgetNotes(kRefusalNote, NoteName(sloppi::kSignedOut), file_token.empty() ? std::string() : MarkName(file_token));
            saved_text = text;
            if (old_copy) old_copy = !Blank(OldFile());
        }
        json left = choices; // it stays in both places until the server has confirmed it: an older version of the game knows only the file
        if (saved) left.erase("uploads_unknown_except");
        const bool note_kept = NoteLocked(left);
        const bool refused = saved || note_kept, ended = saved || EndIsKeptLocked();
        choice_at_risk = !refused || !ended;
        const char *const before = save_problem;
        save_problem = choice_at_risk          ? !refused               ? kNotKept
                                                 : access_token.empty() ? "You are signed out, but this PC can't save that. Trying again."
                                                                        : "This PC can't save your new sign-in. Trying again."
                       : config_unreadable     ? "Your saved sign-in can't be used now. Please sign in again."
                       : only_copy             ? "Windows can't protect your sign-in. Trying again."
                       : !saved                ? "This PC can't save your settings. Trying again."
                       : !sealed               ? "Windows can't protect your sign-in. Sign in again next time."
                       : old_copy              ? "An old copy of your sign-in can't be deleted yet. Trying again."
                                               : nullptr;
        if (!save_problem && note_kept) {
            save_retry_ms = save_retry_delay_ms = 0;
            return;
        }
        if (save_problem && !before) port_log("SSB64 Sloppi: could not save the settings\n");
        save_retry_delay_ms = (std::min)((std::max)(save_retry_delay_ms * 2, (uint64_t)2000), (uint64_t)60000);
        save_retry_ms = NowMs() + save_retry_delay_ms;
        cv.notify_one(); // the worker may be waiting without a time
    }

    // The name that an older version's file has from the moment the new one takes its place until its text is overwritten and deleted.
    std::filesystem::path OldFile() const { return Beside(config_path, ".replaced"); }

    // False also if Windows can't say. A folder that can't be reached is such a case, so the caller makes the folder first.
    static bool Missing(const std::filesystem::path &path) {
#ifdef _WIN32
        return GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES && GetLastError() == ERROR_FILE_NOT_FOUND;
#else
        std::error_code ec;
        return std::filesystem::status(path, ec).type() == std::filesystem::file_type::not_found;
#endif
    }

    static bool ReadText(const std::filesystem::path &path, std::string *text) {
        std::ifstream f(path, std::ios::binary);
        std::ostringstream all;
        if (f) all << f.rdbuf();
        *text = all.str();
        return f.is_open() && !f.bad();
    }

    void MakeFolder() const {
        std::error_code ec;
        if (config_path.has_parent_path()) std::filesystem::create_directories(config_path.parent_path(), ec);
    }

    bool WriteConfigLocked(const std::string &text) {
        const std::filesystem::path &p = config_path, fresh = Beside(p, ".new"), old = OldFile();
        if (PutOnDisk(fresh, text)) {
            // An older version's file moves aside first, so that it keeps a name and can be overwritten. If this stops half way it is moved
            // back, now or at the next start (ReadConfig).
            const bool aside = plain_config && Missing(p) && !Missing(old); // an earlier try could not move it back
            if (!plain_config || aside || (Blank(old) && MoveOver(p, old))) {
                if (MoveOver(fresh, p)) {
                    old_copy = old_copy || plain_config;
                    plain_config = false;
                    plain_token.clear();
                    return true;
                }
                if (plain_config) MoveOver(old, p);
            }
        }
        std::error_code ec;
        std::filesystem::remove(fresh, ec);
        return false;
    }

    // Overwrites a file and deletes it. False if it is still there: it is tried again.
    static bool Blank(const std::filesystem::path &path) {
        if (Missing(path)) return true;
        std::error_code ec;
        std::filesystem::permissions(path, std::filesystem::perms::owner_write, std::filesystem::perm_options::add, ec);
        const auto size = std::filesystem::file_size(path, ec);
        if (ec || !PutOnDisk(path, std::string((size_t)size, ' '), true)) return false;
        std::filesystem::remove(path, ec);
        return Missing(path);
    }

    // The text of the settings file. False if there is none; `readable` says whether an existing one could be read.
    bool ReadConfig(std::string *text, bool *readable) {
        for (int i = 0;; ++i) { // a virus scanner or a backup may hold it for a moment
            const bool missing = Missing(config_path);
            if (missing && (!own.Held() || Missing(OldFile()))) return false;
            // Missing, but not both: the game stopped while it replaced an older version's file.
            *readable = (!missing || MoveOver(OldFile(), config_path)) && ReadText(config_path, text);
            if (*readable || i == 10) return true;
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    }

    // Reads what is saved. The upload choices, and what an older version has left, are only for the owner, and who that is is decided here.
    static inline int start_tries = 40; /* 50 ms apart, for the lock of the settings */
    void LoadConfigLocked(int tries = start_tries) {
        MakeFolder();
        for (int i = 1; !own.Take(Beside(config_path, ".lock")) && i < tries; ++i) // after an update the old game may still be closing
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        const bool owner = own.Held();
        if (!owner) save_problem = own.Busy() ? kOpenTwice : kNoLock;
        std::string text, note, ended;
        bool readable = false;
        bool may_ask = true;
        // Both the note and the file have what the server has not confirmed. What either refuses counts, also if the player took it back in between.
        if (owner) try {
            note_ok = sloppi::NotedRefusals(kRefusalNote, &note, NoteName(sloppi::kRefusals).c_str());
            noted = note_ok ? std::optional(note) : std::nullopt;
            if (!note_ok) throw std::runtime_error("unreadable");
            if (!note.empty()) RestoreChoices(json::parse(note), consent);
        } catch (...) {
            consent.Lost();
            port_log("SSB64 Sloppi: the noted upload choices can't be read\n");
        }
        const bool file = ReadConfig(&text, &readable);
        old_copy = owner && !Missing(OldFile());
        if (file) try {
            const json j = readable ? json::parse(text, nullptr, false) : json();
            if (!j.is_object()) throw std::runtime_error("not settings");
            const bool plain = HasPlainText(j);
            if (owner) {
                RestoreChoices(j, consent);
                plain_config = plain;
                saved_text = text;
            }
            region = RegionName(RegionIndex(j.value("region", std::string("global"))));
            const std::string sign_in = j.value(plain ? "access_token" : "sign_in", "");
            file_token = plain ? sign_in : sloppi::OpenSecret(sign_in);
            file_closed = file_token.empty() && !sign_in.empty();
            if (!file_token.empty()) may_ask = sloppi::NotedRefusals(kRefusalNote, &ended, MarkName(file_token).c_str());
            if (ended.empty()) {
                friend_code = j.value("friend_code", "");
                if (may_ask) access_token = file_token; // or nobody can say whether it has ended, and it stays closed for now
                if (plain) plain_token = access_token, config_unreadable = !may_ask;
                else if (access_token.empty()) unopened = sign_in;
                else sealed_from = access_token, sealed_token = sign_in;
                if (access_token.empty() && !friend_code.empty()) status_text = "Please sign in again.";
            }
            // Uploads stay off until the server has said what this account allows.
            consent.SignedIn(access_token.empty() ? std::string() : friend_code);
        } catch (...) {
            // Nobody knows what was refused, and by whom. The file stays as it is until somebody signs in. It may be an older version's.
            if (owner) {
                plain_config = true;
                if (readable) saved_text = text;
                consent.Lost();
            }
            port_log("SSB64 Sloppi: the settings can't be read\n");
            config_unreadable = true;
            access_token.clear();
            status_text = "Your saved sign-in can't be read. Uploads are off.";
            return;
        }
        if (plain_config || old_copy || (file_token != access_token && unopened.empty()) || noted != "") SaveConfigLocked();
        // A window that had an older session can have noted its end after the file got another one.
        if (owner && file && !file_closed && may_ask) sloppi::ForgetNotes(kRefusalNote, NoteName(sloppi::kSignedOut), file_token.empty() ? std::string() : MarkName(file_token));
    }

    // The player is signed in. What the server's answer said about uploads can be out of date by now, and does not count: it is asked again.
    void SignedInLocked(const std::string &account, const std::string &token) {
        ++auth_intent; // one answer is enough: an older request must not sign in after this
        if (account != friend_code) auto_password.clear();
        friend_code = account;
        access_token = token;
        config_unreadable = false;
        unopened.clear();
        SessionChangesLocked(account);
        AskSettingsLocked();
        SaveConfigLocked();
    }

    void SessionChangesLocked(const std::string &account) {
        DropOptInsLocked();
        settings_known = false;
        consent.SignedIn(account);
        watch.reset();
        watch_drawn.reset();
        watch_heard = watch_sending = watch_failed = false;
    }

    // The battle of an online match begins, or has ended: what may be uploaded of it is what counted then, and only if that still counts now.
    void MatchBeginsLocked() {
        OwnsLocked(); // or nothing is on any more
        for (const auto kind : { sloppi::kReplays, sloppi::kDebug }) match.allowed[kind] = consent.Allows(kind);
    }
    sloppi::Consent::Permission MatchAllowsLocked(sloppi::Upload kind) {
        return OwnsLocked() && consent.StillAllows(kind, match.allowed[kind]) ? match.allowed[kind] : sloppi::Consent::Permission{};
    }

    // A debug log has nothing in it from before the permission for it: not from another account, and not from a time when the answer was no.
    void LogBeginsLocked() {
        const uint64_t permit = consent.Allows(sloppi::kDebug).permit;
        if (permit != log_permit) log_permit = permit, log_from = permit ? netplay::telemetry::LogSize() : -1;
    }

    // The session is over. Nothing of it may be used again: not its token, and not the uploads that wait. False if the next start may not know.
    bool SessionOverLocked() {
        OwnsLocked();
        const bool kept = MarkEndedLocked(access_token);
        access_token.clear();
        unopened.clear();
        SessionChangesLocked("");
        privacy_retry_ms = privacy_retry_delay_ms = 0;
        SaveConfigLocked(); // the owner says itself what it can't save
        return kept || own.Held();
    }

    // What waits to be turned on is not wanted any more: one kind, or both.
    void DropOptInsLocked(std::optional<sloppi::Upload> kind = std::nullopt) {
        queue.erase(std::remove_if(queue.begin(), queue.end(), [&](const Command &cmd) {
            return cmd.kind == CmdKind::SetPrivacy && cmd.i2 && (!kind || cmd.i1 == *kind);
        }), queue.end());
    }

    // Whether a choice that was queued has to be sent now. Only the copy that owns the settings may say anything: once it is not that any more, its
    // choices are the next owner's, who finds an "off" that is not confirmed in the registry and in the settings file, and can have a newer choice.
    // An "on": only if it is still what the player wants, in this session. An "off": until the server has confirmed one. The same one can wait
    // twice, for two sessions.
    bool StillWantedLocked(const Command &cmd) {
        const auto kind = (sloppi::Upload)cmd.i1;
        if (!OwnsLocked()) return false;
        if (!cmd.i2) return consent.Owes(cmd.account, kind);
        return cmd.token == access_token && cmd.account == consent.Account() && consent.Waiting(kind) && consent.Now()[kind] == cmd.decision;
    }

    void AskPrivacyLocked(sloppi::Upload kind, bool on, uint64_t decision, const std::string &id = {}) {
        Command cmd{ CmdKind::SetPrivacy };
        cmd.i1 = kind;
        cmd.i2 = on;
        cmd.decision = decision;
        cmd.id = id;
        cmd.account = consent.Account();
        cmd.token = access_token;
        queue.push_back(std::move(cmd));
        cv.notify_one();
    }

    // What the account allows, in the server's answer to a question that this session asked at `asked`. This, and a press of a switch, are the only
    // ways to turn uploads on, and only for the owner of the settings. A decision of the player since then counts more.
    void ServerSaysLocked(const json &user, const sloppi::Consent::Stamp &asked) {
        const bool may = OwnsLocked();
        consent.ServerSays(may && YesOrNo(user, kUploadKeys[0]).value_or(false), may && YesOrNo(user, kUploadKeys[1]).value_or(false), asked,
            { IdIn(user, sloppi::kReplays), IdIn(user, sloppi::kDebug) });
        LogBeginsLocked();
        settings_known = may;
        RepeatRefusalsLocked();
    }

    void RepeatRefusalsLocked() {
        privacy_retry_ms = 0;
        if (!own.Held()) return;
        for (const auto &r : consent.Refusals()) {
            const bool queued = std::any_of(queue.begin(), queue.end(), [&](const Command &cmd) {
                return cmd.kind == CmdKind::SetPrivacy && cmd.decision == r.decision && cmd.token == access_token;
            });
            if (!queued) AskPrivacyLocked(r.kind, false, r.decision);
        }
    }

    // The server's id for a setting, if it has one: an older server does not.
    static std::string IdIn(const json &user, sloppi::Upload kind) {
        const std::string key = std::string(kUploadKeys[kind]) + "_id";
        if (!user.is_object() || !user.contains(key) || !user[key].is_string()) return {};
        const std::string id = user[key];
        return id.size() == 32 && id.find_first_not_of("0123456789abcdef") == std::string::npos ? id : std::string();
    }

    // The server's answer to a change of one setting. It counts only if it is about this account, and says what was asked for. An "on" also needs the
    // id of the permission that it gives.
    bool PrivacyAnswerLocked(const Command &cmd, int status, const json &j) {
        const auto kind = (sloppi::Upload)cmd.i1;
        const bool clear = status == 200 && j.is_object() && j.contains("friend_code") && j["friend_code"] == cmd.account && YesOrNo(j, kUploadKeys[kind]) == (cmd.i2 != 0);
        const std::string id = clear ? IdIn(j, kind) : std::string();
        const bool stored = clear && (!cmd.i2 || !id.empty());
        if (cmd.i2 && status == 409) { // something has changed since the player saw the switch: ask, and show it
            OwnsLocked();
            consent.Refused(cmd.account, kind, cmd.decision);
            if (cmd.token == access_token) {
                settings_known = false;
                status_text = "That had changed meanwhile. Look at the switch, then press again.";
                AskSettingsLocked();
            }
            return false;
        }
        PrivacyAnswerLocked(cmd, stored, cmd.token == access_token ? id : std::string());
        return stored;
    }
    void PrivacyAnswerLocked(const Command &cmd, bool stored, const std::string &id = {}) {
        const auto kind = (sloppi::Upload)cmd.i1;
        const bool on = cmd.i2 != 0;
        OwnsLocked(); // or nobody waits for an "on" any more
        if (stored) {
            consent.Confirmed(cmd.account, kind, cmd.decision, on, id);
            LogBeginsLocked();
            privacy_retry_delay_ms = 0;
        } else {
            consent.Failed(cmd.account, kind, cmd.decision, on);
            if (cmd.account == consent.Account()) {
                status_text = on ? "Could not turn uploads on. Wait a moment, then try again." : "Uploads are off here. Telling the server again soon.";
                RepeatRefusalsLaterLocked();
            }
        }
        SaveConfigLocked();
    }

    void RepeatRefusalsLaterLocked() {
        privacy_retry_delay_ms = (std::min)((std::max)(privacy_retry_delay_ms * 2, (uint64_t)15000), settings_known ? (uint64_t)900000 : (uint64_t)60000);
        privacy_retry_ms = NowMs() + privacy_retry_delay_ms;
    }

    // What a switch has to say now.
    Switch SwitchLocked(sloppi::Upload kind) const {
        if (!own.Held()) return kNotHere;
        if (consent.On(kind)) return kOn;
        if (consent.Waiting(kind)) return kWaiting;
        return settings_known || consent.Account().empty() || consent.Refuses(kind) ? kOff : kChecking;
    }
    Drawn DrawLocked(sloppi::Upload kind) const {
        const uint64_t now = NowMs();
        Drawn next{ SwitchLocked(kind), consent.Account(), consent.Id(kind), consent.Now()[kind], now, now };
        if (next == drawn[kind] && now - drawn[kind].last < kPauseMs) next.since = drawn[kind].since;
        return next;
    }

    // The player presses a switch, as it was drawn last. "Off" counts for the account that was drawn, whatever has happened since. A press on
    // CHECKING is an "off" too: nobody knows yet what counts, and a player can always say no. "On" counts only if nothing has happened, and if
    // the player had the time to see it: an old picture, a second press on the same one, one that was meant for what the switch said just before,
    // or a switch that said it can't be used here decides nothing.
    bool PressLocked(sloppi::Upload kind) {
        const Drawn was = std::exchange(drawn[kind], Drawn{});
        const bool owns = OwnsLocked();
        if (was.says == kOn || was.says == kWaiting || was.says == kChecking) {
            if (owns) RefuseLocked(kind, was.account);
            else status_text = "Uploads are off here, but that can't be saved. Use My account.";
            return owns;
        }
        const bool seen = was.says == kOff && was == DrawLocked(kind) && was.last - was.since >= look_ms && NowMs() - was.last < kPauseMs;
        const bool unheard = consent.Refuses(kind), no_id = settings_known && consent.Id(kind).empty();
        if (owns && seen && !was.account.empty() && !unheard && !was.id.empty()) return AllowLocked(kind, was.id);
        if (owns && seen && unheard) RepeatRefusalsLocked(); // now, and not when its time has come
        if (owns && seen && no_id) { // unless it has learned that since: ask, and the next press may count
            settings_known = false;
            AskSettingsLocked();
        }
        status_text = !owns                          ? save_problem ? save_problem : kLockLost
                      : consent.Account().empty()    ? "Uploads are off. Sign in to change that."
                      : seen && unheard              ? "The server has not heard your last choice yet. Try again in a moment."
                      : seen && no_id                ? "This server is too old for uploads from this game."
                                                     : "That has just changed. Look at the switch, then press again.";
        return false;
    }

    // An account turns uploads off. That is written down before anything else can happen: first in the registry, which takes one step, then in the
    // settings file. Only then is the server told.
    void RefuseLocked(sloppi::Upload kind, const std::string &account) {
        uint64_t decision = 0;
        if (account == consent.Account()) DropOptInsLocked(kind), decision = consent.Decide(kind, false);
        else consent.Restore(account, kind == sloppi::kReplays, kind == sloppi::kDebug); // its session ended while the switch still said ON
        NoteLocked(ChoicesLocked());
        SaveConfigLocked();
        if (decision) AskPrivacyLocked(kind, false, decision);
    }

    // `id` is the setting's, as it belonged to the switch that the player saw.
    bool AllowLocked(sloppi::Upload kind, const std::string &id) {
        if (!OwnsLocked() || consent.Account().empty() || SwitchLocked(kind) != kOff || consent.Refuses(kind)) return false;
        if (const uint64_t decision = consent.Decide(kind, true)) AskPrivacyLocked(kind, true, decision, id);
        return true;
    }

    void Enqueue(Command cmd) {
        {
            std::lock_guard<std::mutex> lk(mu);
            if (cmd.token.empty()) cmd.token = access_token;
            queue.push_back(std::move(cmd));
        }
        cv.notify_one();
    }

    void CloseWs() {
#ifdef SLOPPI_WINHTTP
        ws_open.store(false);
        {
            std::lock_guard<std::mutex> lk(ws_mu);
            if (ws_handle) {
                WinHttpWebSocketClose(ws_handle, WINHTTP_WEB_SOCKET_SUCCESS_CLOSE_STATUS, nullptr, 0);
                WinHttpCloseHandle(ws_handle);
                ws_handle = nullptr;
            }
            if (ws_connect) {
                WinHttpCloseHandle(ws_connect);
                ws_connect = nullptr;
            }
            if (ws_session) {
                WinHttpCloseHandle(ws_session);
                ws_session = nullptr;
            }
        }
        if (ws_thread.joinable()) {
            ws_thread.join();
        }
#endif
#ifdef SLOPPI_CURL
        ws_open.store(false);
        ws.Close(); // ends the reader's wait
        if (ws_thread.joinable()) ws_thread.join();
#endif
    }

    void WsSendText(const std::string &payload) {
#ifdef SLOPPI_WINHTTP
        std::lock_guard<std::mutex> lk(ws_mu);
        if (!ws_handle || !ws_open.load()) return;
        WinHttpWebSocketSend(ws_handle, WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE,
                             (PVOID)payload.data(), (DWORD)payload.size());
#elif defined(SLOPPI_CURL)
        if (ws_open.load()) ws.SendText(payload);
#else
        (void)payload;
#endif
    }

    void SendLocked(const json &j) {
        queue.push_back(Command{ CmdKind::WsSendJson, j.dump() });
        cv.notify_one();
    }

    void LeaveRoomLocked(const char *text, bool notify) {
        if (notify) SendLocked({{"type", "room_leave"}});
        room = Room{};
        if (state == SLOPPI_CLI_CONNECTING_UDP && match.slot_key) {
            close_room_adapter = true;
            match.active = false;
        }
        if (state != SLOPPI_CLI_IN_MATCH) state = SLOPPI_CLI_ONLINE;
        status_text = text;
    }

    void HandleRoomLocked(const json &msg, const std::string &type) {
        if (type == "room_closed") {
            if (room.id == msg.at("room_id").get<std::string>() && msg.value("reason", "") == "declined")
                port_log("SSB64 Sloppi: match called off by the other player\n");
            if (room.id == msg.at("room_id").get<std::string>())
                // The drop itself says more than the room that closed with it.
                LeaveRoomLocked(msg.value("reason", "") == "declined" ? "The other player passed. Nothing counted." :
                                status_text == kOpponentDisconnected ? kOpponentDisconnected :
                                msg.value("reason", "") == "opponent_left" ? "Opponent left the lobby." : "Room closed.",
                                false);
            return;
        }
        Room next;
        if (!next.Read(msg)) return;
        // A Quick Play pairing arrives as a private lobby while this player is still queued.
        const bool quick_lobby = state == SLOPPI_CLI_QUEUED && IsQuickPlay(next.mode);
        if (next.id != room.id && state != SLOPPI_CLI_ROOM_WAIT && !quick_lobby) return;
        if (type == "room_state") {
            if (room.id.empty()) {
                room_games = 0;
                active_set = SetContext{};
                port_log("SSB64 Sloppi: joined room %s\n", next.id.c_str());
            }
            room = std::move(next);
            if (room.view.state == NP_LOBBY_CONNECTED) {
                if (state == SLOPPI_CLI_CONNECTING_UDP) {
                    close_room_adapter = true;
                    match.active = false;
                }
                if (state != SLOPPI_CLI_IN_MATCH) state = SLOPPI_CLI_ONLINE;
                status_text = msg.at("last_result") == "desync" ? "Result mismatch. Ready for another game." :
                              msg.at("last_result") == "disconnected" ? "A player left." :
                              room.mode == "ranked" ? "Ranked lobby: ready up for the next game" :
                              room.mode == "unranked" ? "Unranked lobby: ready up for the next game" :
                                                        "Unranked friend room";
            }
            return;
        }
        if (match.active || next.view.player_count < 2 || next.view.state != NP_LOBBY_STARTING) return;
        ActiveMatch game;
        game.active = true;
        game.match_id = msg.at("match_id").get<std::string>();
        game.slot = next.view.local_player;
        game.udp_host = msg.at("udp_host").get<std::string>();
        game.udp_port = msg.at("udp_port").get<uint16_t>();
        game.rng_seed = msg.at("rng_seed").get<uint32_t>();
        game.session_token = std::stoull(msg.at("session_token").get<std::string>());
        game.slot_key = std::stoull(msg.at("slot_key").get<std::string>());
        const auto pairs = msg.find("pair_keys");
        if (pairs != msg.end() && pairs->is_array())
            for (size_t i = 0; i < pairs->size() && i < 4; ++i)
                game.pair_keys[i] = std::stoull((*pairs)[i].get<std::string>());
        game.shared_settings = msg.at("shared_settings").get<std::vector<uint8_t>>();
        game.room_view = next.view;
        game.mode = next.mode;
        game.stage_kind = next.view.stage_kind;
        match = std::move(game);
        state = SLOPPI_CLI_CONNECTING_UDP;
        status_text = "Connecting to players...";
        AskSettingsLocked(true);
        port_log("SSB64 Sloppi: room_launch room=%s match=%s players=%d\n",
                 room.id.c_str(), match.match_id.c_str(), match.room_view.player_count);
    }

    // The connection is made: the ping is measured and, in Quick Play over the limit, both are asked before the game
    // begins (port/netplay/sloppi_ping.h). True when the match starts now.
    bool SlowCheckLocked() {
        using sloppi::ping::State;
        constexpr uint64_t kShowMs = 3000; // not asked: time to read the number
        int check = 0, ms = -1, left = 0;
        if (!sloppi_adapter_check(&check, &ms, &left)) {
            const bool ask = IsQuickPlay(match.mode) && (room.id.empty() || room.id != slow_accepted);
            sloppi_adapter_check_start(ask);
            slow = 0;
            slow_ms = -1;
            status_text = "Checking the connection...";
            return false;
        }
        const State st = (State)check;
        slow_ms = ms;
        slow_left = left;
        slow = 0;
        if (st == State::Measuring) return false;
        if (st == State::Asking) {
            if (!match.slow_asked) port_log("SSB64 Sloppi: slow connection ping=%dms, asking\n", ms);
            match.slow_asked = true;
            slow = 1;
            status_text = "Slow connection";
            // Test runs without a person (SSB64_SLOPPI_AUTO) answer by themselves.
            const char *answer = std::getenv("SSB64_SLOPPI_AUTO") ? std::getenv("SSB64_SLOPPI_SLOW_ANSWER") : nullptr;
            if (answer && *answer) sloppi_adapter_check_answer(answer[0] != 'n');
            return false;
        }
        if (st == State::Waiting) {
            if (match.slow_asked) slow = 2;
            return false;
        }
        if (st == State::Go) {
            if (!match.slow_asked && ms > sloppi::ping::kSlowMs) {
                slow = 3;
                status_text = "Slow connection";
                if (!match.slow_held) {
                    match.slow_held = true;
                    match.launch_after_ms = (std::max)(match.launch_after_ms, NowMs() + kShowMs);
                }
            }
            if (NowMs() < match.launch_after_ms) return false;
            if (match.slow_asked) slow_accepted = room.id;
            port_log("SSB64 Sloppi: connection ping=%dms asked=%d\n", ms, match.slow_asked ? 1 : 0);
            slow = 0;
            sloppi_adapter_check_stop();
            return true;
        }
        // Somebody passed, or did not answer: no game, no result, and the server is told not to pair the two again.
        port_log("SSB64 Sloppi: match called off, slow connection ping=%dms state=%d\n", ms, check);
        const char *text = st == State::TheyDeclined ? "The other player passed. Nothing counted." :
                           st == State::NoAnswer ? "No answer: match called off. Nothing counted." :
                                                   "Match called off. Nothing counted.";
        sloppi_adapter_close(); // says the last word to the others first
        SendLocked({{"type", "room_leave"}, {"declined", match.match_id}});
        LeaveRoomLocked(text, false);
        state = SLOPPI_CLI_ONLINE;
        match.active = false;
        return false;
    }

    void SendModeLocked() {
        json j = { { "type", "set_mode" }, { "set_id", active_set.id }, { "friendly", active_set.friendly } };
        queue.push_back(Command{ CmdKind::WsSendJson, j.dump() });
        cv.notify_one();
    }

    void CancelSetLocked(bool ready_only) {
        json j = { { "type", "set_cancel" }, { "set_id", active_set.id }, { "ready_only", ready_only } };
        cancelling_set = active_set.id;
        queue.push_back(Command{ CmdKind::WsSendJson, j.dump() });
        cv.notify_one();
        state = SLOPPI_CLI_ONLINE;
        if (ready_only) {
            active_set.status = "in_progress";
            if (!active_set.friendly) {
                active_set.friendly = true;
                SendModeLocked();
            }
        }
    }

    void HandleSpectateLocked(const json &msg, const std::string &type) {
        SpectateView &s = spec;
        if (s.phase == SLOPPI_SPECTATE_NONE || !msg.contains("match_id") || !msg["match_id"].is_string() ||
            msg["match_id"].get<std::string>() != s.match_id) return;
        if (type == "spectate_start") {
            if (s.phase != SLOPPI_SPECTATE_JOINING) return;
            const int delay_ms = msg.value("delay_ms", 3000);
            s.delay_ticks = (uint32_t)std::clamp(delay_ms, 1000, 10000) * 60u / 1000u;
            s.phase = SLOPPI_SPECTATE_BUFFERING;
            status_text = "Waiting for the match...";
            port_log("SSB64 Sloppi: spectate_start match=%s delay=%dms\n", s.match_id.c_str(), delay_ms);
            return;
        }
        if (type == "spectate_end") {
            s.end_reason = msg.value("reason", std::string("finished"));
            s.ended = true;
            port_log("SSB64 Sloppi: spectate_end match=%s reason=%s ticks=%u\n", s.match_id.c_str(),
                     s.end_reason.c_str(), s.have);
            if (!s.launched) {
                status_text = s.end_reason == "not_live" ? "That match is over."
                            : s.end_reason == "full"     ? "That match has too many viewers."
                            : s.end_reason == "private"  ? "Those players don't let others watch."
                                                         : "The match ended.";
                spec = SpectateView{};
            }
            return;
        }
        if (s.phase < SLOPPI_SPECTATE_BUFFERING) return;
        std::vector<uint8_t> raw;
        const int64_t from = msg.value("from_tick", (int64_t)-1);
        if (from < 0 || !msg.contains("inputs") || !msg["inputs"].is_string() ||
            !Base64Decode(msg["inputs"].get<std::string>(), raw)) return;
        size_t at = 0;
        if (from == 0 && raw.size() >= 8 && std::memcmp(raw.data(), "SLSP", 4) == 0) {
            netplay::MatchStart start;
            at = netplay::match_start_read("SLSP", netplay::kStreamVersion, raw.data(), raw.size(), start);
            if (at == 0 || start.players < 2) {
                port_log("SSB64 Sloppi: spectate stream refused (version %u, this game reads %u)\n", raw[4],
                         netplay::kStreamVersion);
                SendLocked(json{ { "type", "spectate_leave" } });
                spec = SpectateView{};
                status_text = "Can't watch: another game version or rules.";
                return;
            }
            if (s.cfg.empty()) {
                s.players = start.players;
                s.cfg = std::move(start.config);
                s.state = std::move(start.state);
            }
        }
        if (s.players == 0) return;
        const size_t stride = 4u * size_t(s.players);
        const size_t count = (raw.size() - at) / stride;
        if (size_t(from) + count > 60u * 60u * 30u) return;
        const size_t end = size_t(from) + count;
        if (s.filled.size() < end) {
            s.filled.resize(end, 0);
            s.ticks.resize(end * size_t(s.players), 0);
        }
        for (size_t i = 0; i < count; ++i) {
            for (int p = 0; p < s.players; ++p) {
                const uint8_t *b = raw.data() + at + i * stride + size_t(p) * 4u;
                s.ticks[(size_t(from) + i) * size_t(s.players) + size_t(p)] =
                    uint32_t(b[0]) | (uint32_t(b[1]) << 8) | (uint32_t(b[2]) << 16) | (uint32_t(b[3]) << 24);
            }
            s.filled[size_t(from) + i] = 1;
        }
        while (s.have < s.filled.size() && s.filled[s.have]) ++s.have;
    }

    void HandleWsMessage(const std::string &msg_str) {
        try {
            json msg = json::parse(msg_str);
            std::string type = msg.value("type", "");
            std::lock_guard<std::mutex> lk(mu);
            if (type == "presence") {
                std::vector<PresenceEntry> rows;
                if (msg.contains("players") && msg["players"].is_array()) {
                    for (const auto &p : msg["players"]) {
                        if (!p.is_object()) continue;
                        PresenceEntry e;
                        e.friend_code = p.value("friend_code", std::string("?"));
                        e.opponent = p.value("opponent", std::string(""));
                        e.match_id = p.value("match_id", std::string(""));
                        std::string st = p.value("state", std::string("idle"));
                        e.state = (st == "playing") ? SLOPPI_PRESENCE_PLAYING : (st == "queue") ? SLOPPI_PRESENCE_QUEUE
                                  : (st == "lobby") ? SLOPPI_PRESENCE_LOBBY : SLOPPI_PRESENCE_IDLE;
                        e.ranked = (p.value("mode", std::string("")) == "ranked") ? 1 : 0;
                        e.region = RegionIndex(p.value("region", std::string("global")));
                        e.me = p.value("me", false);
                        rows.push_back(std::move(e));
                    }
                }
                presence.swap(rows);
                if (msg.contains("counts") && msg["counts"].is_object()) {
                    presence_counts[0] = msg["counts"].value("online", 0);
                    presence_counts[1] = msg["counts"].value("queue", 0);
                    presence_counts[2] = msg["counts"].value("playing", 0);
                    online_count = presence_counts[0];
                }
                presence_seen = true;
                return;
            }
            if (type == "spectate_start" || type == "spectate_data" || type == "spectate_end") {
                HandleSpectateLocked(msg, type);
                return;
            }
            if (type == "welcome") {
                online_count = msg.value("online", 1);
                queue.push_back(Command{ CmdKind::StartggLinkStatus });
                cv.notify_one();
                if (state == SLOPPI_CLI_AUTH_BUSY || state == SLOPPI_CLI_SIGNED_OUT || state == SLOPPI_CLI_ERROR) {
                    state = SLOPPI_CLI_ONLINE;
                    status_text = "Online as " + friend_code;
                }
                port_log("SSB64 Sloppi: WS welcome (%s, online=%d)\n", friend_code.c_str(), online_count);
            } else if (type == "room_state" || type == "room_closed" || type == "room_launch") {
                HandleRoomLocked(msg, type);
            } else if (type == "queued") {
                // Join and leave are immediate locally. An old ack can cross a cancel or rejoin.
                if (state == SLOPPI_CLI_QUEUED) status_text = SearchingText();
            } else if (type == "queue_left") {
                if (state == SLOPPI_CLI_ONLINE) status_text = "Online as " + friend_code;
            } else if (type == "direct_waiting") {
                state = SLOPPI_CLI_DIRECT_WAIT;
                std::string target = msg.value("target", "");
                status_text = "Waiting for " + target + "...";
            } else if (type == "set_waiting") {
                if ((active_set.status == "joining" || active_set.status == "waiting") &&
                    active_set.id == msg.at("set_id").get<std::string>()) {
                    active_set.opponent = msg.value("opponent_tag", active_set.opponent);
                    status_text = "Waiting for " + active_set.opponent + "...";
                }
            } else if (type == "set_joined") {
                const auto &s = msg.at("set");
                if (active_set.id != s.at("set_id").get<std::string>()) return;
                if (active_set.status == "joining") {
                    SetContext next = active_set;
                    next.ReadPairing(s);
                    next.opponent = msg.value("opponent_tag", next.opponent);
                    next.friendly = true;
                    next.status = "in_progress";
                    active_set = std::move(next);
                    state = SLOPPI_CLI_ONLINE;
                    status_text = "Choose your mode and fighter.";
                }
                // Also tell a returning opponent which mode we are still on.
                if (active_set.status == "in_progress" || active_set.status == "waiting") SendModeLocked();
            } else if (type == "set_opponent_mode" || type == "set_mode_mismatch") {
                if (active_set.id != msg.at("set_id").get<std::string>()) return;
                if (type == "set_mode_mismatch") {
                    if (active_set.status != "waiting") return;
                    active_set.opponent_friendly = msg.at("opponent_friendly").get<bool>();
                    // The server retains both picks until each player withdraws or replaces theirs.
                    CancelSetLocked(true);
                    status_text = active_set.opponent_friendly ? "OPPONENT IS ON FRIENDLIES" : "OPPONENT IS ON TOURNAMENT";
                } else {
                    active_set.opponent_friendly = msg.at("friendly").get<bool>();
                }
            } else if (type == "set_cancelled") {
                // A player may have readied again before our own cancellation was acknowledged.
                if (cancelling_set == msg.at("set_id").get<std::string>()) {
                    cancelling_set.clear();
                    return;
                }
                if (active_set.id == msg.at("set_id").get<std::string>() &&
                    (active_set.status == "joining" || active_set.status == "waiting" || active_set.status == "in_progress")) {
                    active_set.status = "cancelled";
                    state = SLOPPI_CLI_ONLINE;
                    status_text = "Set cancelled.";
                }
            } else if (type == "set_update") {
                if (active_set.id.empty() || active_set.id != msg.at("set_id").get<std::string>()) return;
                SetContext next = active_set;
                next.ReadBanner(msg);
                next.ReadScore(msg);
                next.ReadPicker(msg);
                next.status = msg.at("status").get<std::string>();
                next.reported = JsonBool(msg, "reported");
                if (next.status == "in_progress") {
                    next.game = msg.at("next_game").get<int>();
                    if (next.game <= active_set.game) return;
                    status_text = "Choose your fighter for the next game.";
                } else if (next.status == "complete" || next.status == "needs_to") {
                    if (active_set.status == next.status && active_set.reported == next.reported) return;
                    status_text = next.reported ? "Reported to start.gg." : "Sent to tournament organizer.";
                    port_log("SSB64 Sloppi: set complete %d-%d reported=%d\n",
                             next.me, next.them, next.reported ? 1 : 0);
                } else {
                    return;
                }
                active_set = std::move(next);
                if (state == SLOPPI_CLI_DIRECT_WAIT) state = SLOPPI_CLI_ONLINE;
            } else if (type == "match_paired") {
                const std::string mode = msg.value("mode", "");
                const bool quick = IsQuickPlay(mode);
                if (quick && state != SLOPPI_CLI_QUEUED) return; // Cancelled while pairing.
                if (quick && (!msg.contains("stage_id") || !msg.at("stage_id").is_number_integer())) {
                    state = SLOPPI_CLI_ONLINE;
                    status_text = "Missing Quick Play stage. Try again.";
                    return;
                }
                if (msg.contains("set") && msg["set"].is_object()) {
                    const auto &s = msg["set"];
                    // A cancellation can cross the pairing on the wire.
                    if (active_set.status != "waiting" || active_set.friendly ||
                        active_set.id != s.at("set_id").get<std::string>() ||
                        active_set.game != s.at("game_number").get<int>()) return;
                    SetContext paired = active_set;
                    paired.ReadPairing(s);
                    paired.last_stage = msg.at("stage_kind").get<int>();
                    paired.status = "playing";
                    active_set = std::move(paired);
                    port_log("SSB64 Sloppi: set game %d score %d-%d\n",
                             active_set.game, active_set.me, active_set.them);
                } else if (JsonBool(msg, "friendly")) {
                    if (active_set.status != "waiting" || !active_set.friendly) return;
                    active_set.status = "playing";
                } else {
                    active_set = SetContext{};
                }
                match = ActiveMatch{};
                match.active = true;
                match.match_id = msg.value("match_id", "");
                match.mode = mode;
                match.opponent = msg.value("opponent", "");
                match.udp_host = msg.value("udp_host", "127.0.0.1");
                match.udp_port = (uint16_t)msg.value("udp_port", 7400);
                std::string tok_str = msg.value("session_token", "0");
                match.session_token = std::strtoull(tok_str.c_str(), nullptr, 10);
                match.slot = msg.value("slot", 0);
                match.stage_kind = quick ? msg.at("stage_id").get<int>() : msg.value("stage_kind", 6);
                if (quick) {
                    quick_ranked = JsonBool(msg, "ranked", mode == "ranked");
                    // Let the menu show the pairing even when the UDP handshake finishes immediately.
                    match.launch_after_ms = NowMs() + 1200;
                }
                match.delay = msg.value("delay", 2);
                match.rollback_frames = msg.value("rollback_frames", 7);
                match.rng_seed = (uint32_t)msg.value("rng_seed", 1337u);
                match.p1.fkind = (uint8_t)msg.value("p1_fkind", 0);
                match.p1.costume = (uint8_t)msg.value("p1_costume", 0);
                match.p1.tap_jump_disabled = (uint8_t)msg.value("p1_tap_jump", 0);
                match.p1.ready = 1;
                match.p2.fkind = (uint8_t)msg.value("p2_fkind", 1);
                match.p2.costume = (uint8_t)msg.value("p2_costume", 0);
                match.p2.tap_jump_disabled = (uint8_t)msg.value("p2_tap_jump", 0);
                match.p2.ready = 1;
                opponent_code = match.opponent;
                state = SLOPPI_CLI_CONNECTING_UDP;
                status_text = "Connecting to " + match.opponent + "...";
                AskSettingsLocked(true);
                port_log("SSB64 Sloppi: match_paired id=%s mode=%s opp=%s slot=%d udp=%s:%u stage=%d\n",
                         match.match_id.c_str(), match.mode.c_str(), match.opponent.c_str(),
                         match.slot, match.udp_host.c_str(), match.udp_port, match.stage_kind);
#ifdef SRD_RMGK_CORE
                port_netplay_rmgk_core_note_match(match.mode.c_str(), match.slot, match.udp_host.c_str(),
                                                  match.udp_port, match.delay, match.rollback_frames);
#endif
            } else if (type == "error" && msg.value("message", "") == "Not a player in that live match.") {
                // spectate.py: the last upload for viewers crossed the end of the match (the other player left). Nothing
                // the player asked for failed, and it must not hide what did happen.
                port_log("SSB64 Sloppi: the live match had ended before this upload\n");
            } else if (type == "error" && room.id.empty() && msg.value("message", "") == "Not in a room.") {
                // Both leave a room over a slow connection; the second finds it closed already.
            } else if (type == "error") {
                status_text = msg.value("message", "Server error");
                port_log("SSB64 Sloppi: WS error: %s\n", status_text.c_str());
                if (spec.phase == SLOPPI_SPECTATE_JOINING) spec = SpectateView{};
                if (active_set.status == "waiting" || active_set.status == "joining") {
                    if (!active_set.stages.empty()) active_set.status = "in_progress";
                    else active_set = SetContext{};
                }
                if (state == SLOPPI_CLI_QUEUED || state == SLOPPI_CLI_DIRECT_WAIT || state == SLOPPI_CLI_ROOM_WAIT) {
                    state = SLOPPI_CLI_ONLINE;
                }
            }
        } catch (...) {
        }
    }

    void OpenWs(const std::string &url, const std::string &token, uint32_t build_id) {
#ifdef SLOPPI_CLIENT_TEST
        TestOpensWs();
#endif
#ifdef SLOPPI_WINHTTP
        CloseWs();
        ParsedUrl u = CrackServerUrl(url);
        if (!u.valid || token.empty()) return;

        HINTERNET hSession = WinHttpOpen(L"SloppiClient/0.1", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                         WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
        if (!hSession) return;
        HINTERNET hConnect = WinHttpConnect(hSession, u.host.c_str(), u.port, 0);
        if (!hConnect) {
            WinHttpCloseHandle(hSession);
            return;
        }
        std::string ws_path = "/v1/ws?token=" + token + "&build_id=" + std::to_string(build_id);
        std::wstring full_path = u.base_path + Utf8ToWide(ws_path);
        DWORD flags = u.secure ? WINHTTP_FLAG_SECURE : 0;
        HINTERNET hReq = WinHttpOpenRequest(hConnect, L"GET", full_path.c_str(), nullptr,
                                            WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
        if (!hReq) {
            WinHttpCloseHandle(hConnect);
            WinHttpCloseHandle(hSession);
            return;
        }
        if (!WinHttpSetOption(hReq, WINHTTP_OPTION_UPGRADE_TO_WEB_SOCKET, nullptr, 0) ||
            !WinHttpSendRequest(hReq, WINHTTP_NO_ADDITIONAL_HEADERS, 0, nullptr, 0, 0, 0) ||
            !WinHttpReceiveResponse(hReq, nullptr)) {
            WinHttpCloseHandle(hReq);
            WinHttpCloseHandle(hConnect);
            WinHttpCloseHandle(hSession);
            std::lock_guard<std::mutex> lk(mu);
            status_text = "Can't reach the Sloppi server. Check your connection.";
            return;
        }
        HINTERNET hWs = WinHttpWebSocketCompleteUpgrade(hReq, 0);
        WinHttpCloseHandle(hReq);
        if (!hWs) {
            WinHttpCloseHandle(hConnect);
            WinHttpCloseHandle(hSession);
            return;
        }
        {
            std::lock_guard<std::mutex> lk(ws_mu);
            ws_session = hSession;
            ws_connect = hConnect;
            ws_handle = hWs;
            ws_open.store(true);
        }

        ws_thread = std::thread([this, hWs]() {
            std::string accum;
            char buf[4096];
            while (ws_open.load()) {
                DWORD read = 0;
                WINHTTP_WEB_SOCKET_BUFFER_TYPE btype = WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE;
                DWORD err = WinHttpWebSocketReceive(hWs, buf, sizeof(buf), &read, &btype);
                if (err != ERROR_SUCCESS) break;
                if (btype == WINHTTP_WEB_SOCKET_CLOSE_BUFFER_TYPE) break;
                accum.append(buf, read);
                if (btype == WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE) {
                    HandleWsMessage(accum);
                    accum.clear();
                }
            }
            ws_open.store(false);
            std::lock_guard<std::mutex> lk(mu);
            if (!room.id.empty() || state == SLOPPI_CLI_ROOM_WAIT) LeaveRoomLocked("Lost room connection.", false);
        });
#elif defined(SLOPPI_CURL)
        CloseWs();
        if (token.empty()) return;
        std::string address = url;
        while (!address.empty() && address.back() == '/') address.pop_back();
        // The exact id too: a Linux program can share its build id with a Windows one, and the server has to know which it is.
        address += "/v1/ws?token=" + token + "&build_id=" + std::to_string(build_id) + "&exact_id=" + std::to_string(port_netplay_exact_id());
        std::string error;
        if (!ws.Connect(address, "SloppiClient/0.1", error)) {
            port_log("SSB64 Sloppi: no connection to the server: %s\n", error.c_str()); // never holds the address or the token
            std::lock_guard<std::mutex> lk(mu);
            status_text = "Can't reach the Sloppi server. Check your connection.";
            return;
        }
        ws_open.store(true);
        ws_thread = std::thread([this]() {
            std::string text;
            while (ws_open.load() && ws.Receive(text)) HandleWsMessage(text);
            ws_open.store(false);
            std::lock_guard<std::mutex> lk(mu);
            if (!room.id.empty() || state == SLOPPI_CLI_ROOM_WAIT) LeaveRoomLocked("Lost room connection.", false);
        });
#else
        (void)url; (void)token; (void)build_id;
#endif
    }

    // A sign-in request succeeded. False if the player asked for something else meanwhile: the new session is then closed again.
    bool SignIn(const Command &cmd, const std::string &url, const std::string &account, const std::string &token, const std::string &text) {
        {
            std::lock_guard<std::mutex> lk(mu);
            if (cmd.intent == auth_intent) {
                SignedInLocked(account, token);
                if (cmd.i1) auto_password = cmd.b; /* auto mode made it up */
                status_text = text;
                return true;
            }
        }
        HttpRequest(url, "POST", "/v1/auth/logout", token, "", "");
        return false;
    }

    // In a match or on the way to one, between two games against the same player, or in a room: closing the connection would end it for the others, too.
    bool PlayingLocked() const {
        return state == SLOPPI_CLI_IN_MATCH || state == SLOPPI_CLI_CONNECTING_UDP || !online_base_id.empty() || !room.id.empty();
    }
    bool Playing() {
        std::lock_guard<std::mutex> lk(mu);
        return PlayingLocked();
    }

    // The server no longer knows this token.
    void ExpireSession(const std::string &token) {
        std::lock_guard<std::mutex> lk(mu);
        if (token.empty() || access_token != token) return;
        if (!PlayingLocked()) queue.push_back(Command{ CmdKind::WsDisconnect }); // or the server keeps the player in a queue
        state = SLOPPI_CLI_SIGNED_OUT;
        status_text = "Session expired. Please sign in.";
        SessionOverLocked();
    }

    // Asks the server what the account allows, and does what it says. False if it did not say: only a clear yes or no to both, for the account that
    // was asked about, is an answer. `wait`: a session that has ended can go on until nobody else needs the connection.
    bool AskAccount(const std::string &url, const std::string &token, bool wait) {
        sloppi::Consent::Stamp asked;
        {
            std::lock_guard<std::mutex> lk(mu);
            asked = consent.Now();
        }
        const HttpResp r = HttpRequest(url, "GET", "/v1/me", token, "", "");
        if (r.status == 401 && !(wait && Playing())) {
            ExpireSession(token);
            return false;
        }
        std::lock_guard<std::mutex> lk(mu);
        if (access_token != token) return false; /* signed out, or in again, meanwhile */
        const json j = r.status == 200 ? ParseAnswer(r.body) : json();
        const std::string account = j.is_object() && j.contains("friend_code") && j["friend_code"].is_string() ? j["friend_code"] : json("");
        const bool known = consent.Account().empty(); // the settings file had a sign-in without a friend code
        if (account.empty() || (account != consent.Account() && !known) || !YesOrNo(j, kUploadKeys[0]) || !YesOrNo(j, kUploadKeys[1])) {
            if (r.status == 401) settings_known = false; // the session has ended, and that waits: ask again when it can
            if (own.Held() && !settings_known) RepeatRefusalsLaterLocked();
            return false;
        }
        if (known) consent.SignedIn(friend_code = account), asked = consent.Now();
        ServerSaysLocked(j, asked);
        watch = YesOrNo(j, "allow_watching"); /* a server without the setting does not have it, and that is no fault in the answer */
        watch_heard = true;
        SaveConfigLocked();
        return true;
    }

    void WorkerLoop() {
        while (running.load()) {
            Command cmd;
            {
                std::unique_lock<std::mutex> lk(mu);
                while (running.load() && queue.empty()) {
                    uint64_t now = NowMs();
                    if (pair.poll_ms && now >= pair.expires_ms) {
                        pair.poll_ms = 0;
                        pair.state = SLOPPI_PAIR_EXPIRED;
                        continue;
                    }
                    if (pair.poll_ms && now >= pair.poll_ms) {
                        queue.push_back(Command{ CmdKind::PairPoll });
                        continue;
                    }
                    if (link.poll_ms && now >= link.expires_ms) {
                        link = StartggLink{};
                        status_text = "Link code expired. Try again.";
                        continue;
                    }
                    if (link.poll_ms && now >= link.poll_ms) {
                        queue.push_back(Command{ CmdKind::StartggLinkStatus });
                        continue;
                    }
                    if (privacy_retry_ms && now >= privacy_retry_ms) {
                        RepeatRefusalsLocked();
                        AskSettingsLocked();
                        continue;
                    }
                    if (save_retry_ms && now >= save_retry_ms) {
                        SaveConfigLocked();
                        continue;
                    }
                    uint64_t wake = privacy_retry_ms;
                    if (save_retry_ms) wake = wake ? (std::min)(wake, save_retry_ms) : save_retry_ms;
                    if (pair.poll_ms) {
                        uint64_t w = (std::min)(pair.poll_ms, pair.expires_ms);
                        wake = wake ? (std::min)(wake, w) : w;
                    }
                    if (link.poll_ms) {
                        uint64_t w = (std::min)(link.poll_ms, link.expires_ms);
                        wake = wake ? (std::min)(wake, w) : w;
                    }
                    if (wake) cv.wait_for(lk, std::chrono::milliseconds(wake - now));
                    else cv.wait(lk);
                }
                if (!running.load()) break;
                cmd = std::move(queue.front());
                queue.pop_front();
            }

            std::string url, token;
            {
                std::lock_guard<std::mutex> lk(mu);
                url = server_url;
                // What belongs to a session goes out under that session, whoever is signed in by now.
                const bool own = cmd.kind == CmdKind::SetPrivacy || cmd.kind == CmdKind::SetWatching || cmd.kind == CmdKind::UploadFile ||
                                 cmd.kind == CmdKind::SubmitResult || cmd.kind == CmdKind::Logout;
                token = own ? cmd.token : access_token;
            }

#ifdef SLOPPI_HTTP
            switch (cmd.kind) {
            case CmdKind::Register: {
                json body = { { "tag", cmd.a }, { "password", cmd.b } };
                HttpResp r = HttpRequest(url, "POST", "/v1/auth/register", "", "application/json", body.dump());
                if (r.status == 200) {
                    try {
                        json j = ParseAnswer(r.body);
                        std::string fc = j["user"]["friend_code"].get<std::string>();
                        std::string tok = j["access_token"].get<std::string>();
                        if (!SignIn(cmd, url, fc, tok, "Registered " + fc + ", connecting...")) break;
                        port_log("SSB64 Sloppi: registered %s\n", fc.c_str());
                        OpenWs(url, tok, port_netplay_build_id());
                    } catch (...) {
                        std::lock_guard<std::mutex> lk(mu);
                        if (cmd.intent != auth_intent) break;
                        state = SLOPPI_CLI_ERROR;
                        status_text = "Invalid server response.";
                    }
                } else {
                    std::string err = r.error.empty() ? r.body : r.error;
                    std::lock_guard<std::mutex> lk(mu);
                    if (cmd.intent != auth_intent) break;
                    state = SLOPPI_CLI_SIGNED_OUT;
                    status_text = "Register failed: " + err.substr(0, 60);
                }
                break;
            }
            case CmdKind::Login: {
                json body = { { "friend_code", cmd.a }, { "password", cmd.b } };
                HttpResp r = HttpRequest(url, "POST", "/v1/auth/login", "", "application/json", body.dump());
                if (r.status == 200) {
                    try {
                        json j = ParseAnswer(r.body);
                        std::string fc = j["user"]["friend_code"].get<std::string>();
                        std::string tok = j["access_token"].get<std::string>();
                        if (!SignIn(cmd, url, fc, tok, "Signed in as " + fc)) break;
                        port_log("SSB64 Sloppi: logged in %s\n", fc.c_str());
                        OpenWs(url, tok, port_netplay_build_id());
                    } catch (...) {
                        std::lock_guard<std::mutex> lk(mu);
                        if (cmd.intent != auth_intent) break;
                        state = SLOPPI_CLI_SIGNED_OUT;
                        status_text = "Invalid login response.";
                    }
                } else {
                    std::lock_guard<std::mutex> lk(mu);
                    if (cmd.intent != auth_intent) break;
                    state = SLOPPI_CLI_SIGNED_OUT;
                    status_text = "Sign in failed (check code/password).";
                }
                break;
            }
            case CmdKind::Logout: {
                if (!token.empty()) {
                    HttpRequest(url, "POST", "/v1/auth/logout", token, "", "");
                }
                CloseWs();
                std::lock_guard<std::mutex> lk(mu);
                friend_code.clear(); /* the token went when the player asked (sloppi_client_logout) */
                auto_password.clear();
                link = StartggLink{};
                my_sets.clear();
                active_set = SetContext{};
                cancelling_set.clear();
                state = SLOPPI_CLI_SIGNED_OUT;
                status_text = cmd.i1 ? kEndNotKept : "Signed out.";
                SaveConfigLocked();
                break;
            }
            case CmdKind::RefreshMe: {
                if (!token.empty() && AskAccount(url, token, cmd.i1) && !cmd.i1 && running.load()) OpenWs(url, token, port_netplay_build_id());
                break;
            }
            case CmdKind::SetPrivacy: {
                // Only the setting the player changed: the other one may have a decision of its own on its way.
                const auto kind = (sloppi::Upload)cmd.i1;
                const char *key = kUploadKeys[kind];
                const bool on = cmd.i2 != 0;
                json change{ { key, on } };
                if (on) change[std::string(key) + "_id"] = cmd.id;
                {
                    std::lock_guard<std::mutex> lk(mu); // it can have waited in the queue for a while
                    if (!StillWantedLocked(cmd)) break;
                }
                HttpResp r = HttpRequest(url, "PATCH", "/v1/me/privacy", token, "application/json", change.dump());
                bool stored = false;
                {
                    std::lock_guard<std::mutex> lk(mu);
                    stored = PrivacyAnswerLocked(cmd, r.status, ParseAnswer(r.body));
                }
                port_log("SSB64 Sloppi: %s uploads %s: %s\n", kind == sloppi::kReplays ? "replay" : "debug", on ? "on" : "off",
                         stored ? "stored" : "not stored");
                if (r.status == 401 && !Playing()) ExpireSession(token); // or later: it is sent again
                break;
            }
            case CmdKind::SetWatching: {
                {
                    std::lock_guard<std::mutex> lk(mu);
                    if (token != access_token) break; /* signed out, or in again, while it waited */
                }
                const bool on = cmd.i2 != 0;
                HttpResp r = HttpRequest(url, "PATCH", "/v1/me/watching", token, "application/json", json{ { "allow_watching", on } }.dump());
                {
                    std::lock_guard<std::mutex> lk(mu);
                    WatchAnswerLocked(cmd, r.status, ParseAnswer(r.body));
                }
                port_log("SSB64 Sloppi: let others watch %s: status=%d\n", on ? "on" : "off", r.status);
                if (r.status == 401 && !Playing()) ExpireSession(token);
                break;
            }
            case CmdKind::WsConnect: {
                OpenWs(url, token, port_netplay_build_id());
                break;
            }
            case CmdKind::WsSendJson: {
                WsSendText(cmd.a);
                break;
            }
            case CmdKind::WsDisconnect: {
                CloseWs();
                break;
            }
            case CmdKind::FetchLeaderboard: {
                std::string mode = cmd.a.empty() ? "unranked" : cmd.a;
                std::string board = cmd.b.empty() ? "global" : cmd.b;
                HttpResp r = HttpRequest(url, "GET", "/v1/leaderboard?mode=" + mode + "&region=" + board + "&limit=20",
                                         "", "", "");
                if (r.status == 200) {
                    try {
                        json j = ParseAnswer(r.body);
                        std::vector<LeaderboardEntry> rows;
                        for (const auto &item : j["entries"]) {
                            LeaderboardEntry e;
                            e.friend_code = item.value("friend_code", "?");
                            e.rating = (int)item.value("rating", 1500.0);
                            e.wins = item.value("wins", 0);
                            e.losses = item.value("losses", 0);
                            e.main_fkind = item.value("main_fkind", -1);
                            rows.push_back(std::move(e));
                        }
                        std::lock_guard<std::mutex> lk(mu);
                        leaderboard = std::move(rows);
                        for (const auto &e : leaderboard) {
                            if (e.friend_code == friend_code) {
                                rating = e.rating;
                                wins = e.wins;
                                losses = e.losses;
                            }
                        }
                    } catch (...) {
                    }
                }
                break;
            }
            case CmdKind::FetchTournaments: {
                HttpResp r = HttpRequest(url, "GET", "/v1/tournaments", token, "", "");
                if (r.status == 200) {
                    try {
                        json j = ParseAnswer(r.body);
                        std::vector<TournamentEntry> rows;
                        for (const auto &item : j["tournaments"]) {
                            TournamentEntry t;
                            t.id = item.value("id", "");
                            t.name = item.value("name", "Tournament");
                            t.status = item.value("status", "open");
                            t.players = item.value("player_count", 0);
                            t.max_players = item.value("max_players", 8);
                            rows.push_back(std::move(t));
                        }
                        std::lock_guard<std::mutex> lk(mu);
                        tournaments = std::move(rows);
                    } catch (...) {
                    }
                }
                break;
            }
            case CmdKind::JoinTournament: {
                HttpResp r = HttpRequest(url, "POST", "/v1/tournaments/" + cmd.a + "/join", token, "application/json", "{}");
                std::lock_guard<std::mutex> lk(mu);
                if (r.status == 200) {
                    status_text = "Joined tournament!";
                } else {
                    status_text = "Could not join tournament.";
                }
                break;
            }
            case CmdKind::PairStart: {
                HttpResp r = HttpRequest(url, "POST", "/v1/device/start", "", "application/json", "{}");
                json j = ParseAnswer(r.body);
                std::lock_guard<std::mutex> lk(mu);
                if (r.status != 200 || !j.is_object() || !j["device_code"].is_string() || !j["user_code"].is_string()
                    || !j["verify_url"].is_string()) {
                    pair = DevicePair{};
                    pair.state = SLOPPI_PAIR_FAILED;
                    // Say why: the player can fix a dead connection, but not a busy or limited server.
                    status_text = (r.status == 429) ? "Too many sign-in codes. Try again in a minute."
                                  : (r.status >= 500) ? "The Sloppi server is having trouble. Try again soon."
                                  : (r.status == 0) ? "Can't reach the Sloppi server. Check your connection."
                                  : "Could not get a sign-in code.";
                    port_log("SSB64 Sloppi: sign-in code failed (HTTP %d)\n", r.status);
                    break;
                }
                uint64_t now = NowMs();
                pair = DevicePair{};
                pair.state = SLOPPI_PAIR_WAITING;
                pair.device = j["device_code"].get<std::string>();
                pair.code = j["user_code"].get<std::string>();
                pair.url = j["verify_url"].get<std::string>();
                unsigned interval = j["interval"].is_number_unsigned() ? j["interval"].get<unsigned>() : 3u;
                pair.poll_ms = now + 1000ULL * interval;
                pair.expires_ms = now + 1000ULL * (j["expires_in"].is_number_unsigned()
                                                     ? j["expires_in"].get<unsigned>() : 600u);
                port_log("SSB64 Sloppi: sign-in code issued\n");
                break;
            }
            case CmdKind::PairPoll: {
                std::string device;
                {
                    std::lock_guard<std::mutex> lk(mu);
                    if (pair.state != SLOPPI_PAIR_WAITING) break;
                    device = pair.device;
                    pair.poll_ms = NowMs() + 3000; // also the back-off on transient errors
                }
                json body = { { "device_code", device } };
                HttpResp r = HttpRequest(url, "POST", "/v1/device/poll", "", "application/json", body.dump());
                json j = ParseAnswer(r.body);
                std::string fc, tok;
                {
                    std::lock_guard<std::mutex> lk(mu);
                    if (pair.state != SLOPPI_PAIR_WAITING || pair.device != device) break; // cancelled meanwhile
                    if (r.status == 410) {
                        pair.poll_ms = 0;
                        pair.state = SLOPPI_PAIR_EXPIRED;
                        break;
                    }
                    if (r.status != 200 || !j.is_object() || !j["user"].is_object() || !j["access_token"].is_string()
                        || !j["user"]["friend_code"].is_string()) {
                        break;
                    }
                    fc = j["user"]["friend_code"].get<std::string>();
                    tok = j["access_token"].get<std::string>();
                    SignedInLocked(fc, tok);
                    pair = DevicePair{};
                    pair.state = SLOPPI_PAIR_DONE;
                    status_text = "Signed in as " + fc;
                }
                port_log("SSB64 Sloppi: signed in by website code as %s\n", fc.c_str());
                OpenWs(url, tok, port_netplay_build_id());
                break;
            }
            case CmdKind::StartggLinkStart:
            case CmdKind::StartggLinkStatus:
            case CmdKind::StartggUnlink: {
                if (token.empty()) break;
                bool start = cmd.kind == CmdKind::StartggLinkStart;
                bool unlink = cmd.kind == CmdKind::StartggUnlink;
                if (start) {
                    std::lock_guard<std::mutex> lk(mu);
                    if (link.state == 2 || !link.code.empty()) break;
                }
                HttpResp r = HttpRequest(url, start ? "POST" : unlink ? "DELETE" : "GET",
                                         start ? "/v1/startgg/link/start" : unlink ? "/v1/startgg/link"
                                         : "/v1/startgg/link/status", token, "", "");
                std::lock_guard<std::mutex> lk(mu);
                if (access_token != token) break; /* another account's link by now */
                uint64_t now = NowMs();
                if (link.poll_ms) link.poll_ms = now + 2000; // Also back off on transient errors.
                json j = ParseAnswer(r.body);
                if (r.status != 200 || !j.is_object()) {
                    if (start || unlink) status_text = "Could not update start.gg link.";
                    break;
                }
                if (start && j["code"].is_string() && j["url"].is_string()) {
                    link = StartggLink{};
                    link.state = 1;
                    link.code = j["code"].get<std::string>();
                    link.url = j["url"].get<std::string>();
                    link.poll_ms = now + 2000;
                    link.expires_ms = now + 1000ULL * (j["expires_in"].is_number_unsigned()
                                                         ? j["expires_in"].get<unsigned>() : 600u);
                    status_text = "Open the link on your phone.";
                } else if (JsonBool(j, "linked") && j["gamer_tag"].is_string()) {
                    if (link.state == 1) status_text = "Linked to start.gg.";
                    link = StartggLink{};
                    link.state = 2;
                    link.gamer_tag = j["gamer_tag"].get<std::string>();
                } else if (!unlink && JsonBool(j, "pending")) {
                    // After a restart the code is unavailable. Keep polling and allow a fresh code.
                    if (!link.poll_ms) {
                        link.state = 1;
                        link.poll_ms = now + 2000;
                        link.expires_ms = now + 600000;
                    }
                } else {
                    if (unlink) status_text = "Unlinked from start.gg.";
                    else if (link.state == 1) status_text = "Link code expired. Try again.";
                    link = StartggLink{};
                    my_sets.clear();
                    if (unlink) active_set = SetContext{};
                }
                break;
            }
            case CmdKind::FetchMySets: {
                std::vector<SetEntry> rows;
                bool ok = false;
                if (!token.empty()) {
                    HttpResp r = HttpRequest(url, "GET", "/v1/startgg/my-sets", token, "", "");
                    if (r.status == 200) {
                        try {
                            json j = ParseAnswer(r.body);
                            for (const auto &item : j.at("sets")) {
                                SetEntry e;
                                e.id = item.at("set_id").get<std::string>();
                                e.ReadBanner(item);
                                e.opponent = item.value("opponent_tag", "?");
                                e.online = JsonBool(item, "opponent_online");
                                e.best_of = item.at("best_of").get<int>();
                                e.ReadScore(item);
                                e.status = item.at("status").get<std::string>();
                                rows.push_back(std::move(e));
                            }
                            ok = true;
                        } catch (...) {
                        }
                    }
                }
                std::lock_guard<std::mutex> lk(mu);
                fetching_sets = false;
                if (access_token != token) break;
                if (ok) my_sets = std::move(rows);
                else if (!token.empty()) status_text = "Could not load start.gg sets. Refresh to retry.";
                break;
            }
            case CmdKind::SubmitResult: {
                char hash_buf[16];
                std::snprintf(hash_buf, sizeof(hash_buf), "%08x", cmd.u2);
                json body = {
                    { "winner_slot", cmd.i1 },
                    { "end_reason", cmd.b },
                    { "final_tick", cmd.u1 },
                    { "final_full_hash", std::string(hash_buf) },
                    { "stocks_p1", cmd.i2 >> 8 },
                    { "stocks_p2", cmd.i2 & 0xFF }
                };
                if (!cmd.stocks.empty()) body["stocks"] = cmd.stocks;
                if (cmd.fkind >= 0) body["fkind"] = cmd.fkind;
                body["netcode"] = std::move(cmd.netcode);
                HttpResp r = HttpRequest(url, "POST", "/v1/matches/" + cmd.a + "/result",
                                         token, "application/json", body.dump());
                port_log("SSB64 Sloppi: submit_result match=%s status=%d body=%s\n",
                         cmd.a.c_str(), r.status, r.body.c_str());
                if (r.status == 400 && r.body.find("\"netcode_rejected\"") != std::string::npos) break;
                if (r.status != 200) {
                    std::lock_guard<std::mutex> lk(mu);
                    if (match.match_id == cmd.a && active_set.status == "verifying") {
                        status_text = "Result submission failed. Check with the organizer.";
                    }
                    if (match.match_id == cmd.a && !cmd.stocks.empty() && !room.id.empty())
                        LeaveRoomLocked("Result submission failed.", true);
                }
                break;
            }
            case CmdKind::UploadFile: {
                // The permission under which the match was played. It ends with the setting, and with the session.
                auto allowed = [&] {
                    std::lock_guard<std::mutex> lk(mu);
                    return OwnsLocked() && consent.StillAllows(cmd.a == "replay" ? sloppi::kReplays : sloppi::kDebug, cmd.allowed);
                };
                // It may have been turned off elsewhere since. If the server does not say now that it is on under the same permission, nothing is
                // sent. Its answer can be out of date by the time it is here, so the server compares the permission itself, too.
                if (allowed() && !AskAccount(url, token, true)) {
                    port_log("SSB64 Sloppi: skipped %s upload (nobody can say whether it is still allowed)\n", cmd.a.c_str());
                    break;
                }
                std::string raw = std::move(cmd.logtail);
                if (cmd.a == "replay" && allowed()) {
                    std::ifstream f(cmd.file, std::ios::binary);
                    if (!f) break;
                    std::ostringstream ss;
                    ss << f.rdbuf();
                    raw = ss.str();
                }
                const auto sent = netplay::sanitize::SendUpload(cmd.a, cmd.c, raw, PrivateValues(token), allowed,
                    [&](const std::string &type, const std::string &body) {
                        HttpResp r = HttpRequest(url, "POST", "/v1/uploads/" + cmd.a, token, type, body, cmd.allowed.id);
                        port_log("SSB64 Sloppi: upload %s status=%d body=%s\n",
                                 cmd.a.c_str(), r.status, r.body.c_str());
                        // The server knows another permission: the answer from before was out of date. The next match needs the new one.
                        if (r.status == 403 && allowed()) Enqueue([] { Command ask{ CmdKind::RefreshMe }; ask.i1 = 1; return ask; }());
                    });
                if (sent == netplay::sanitize::Sent::NoConsent)
                    port_log("SSB64 Sloppi: skipped %s upload (not allowed any more)\n", cmd.a.c_str());
                else if (sent == netplay::sanitize::Sent::Refused)
                    port_log("SSB64 Sloppi: refused %s upload (it could not be cleaned)\n", cmd.a.c_str());
                break;
            }
            }
#else
            std::lock_guard<std::mutex> lk(mu); // nothing answers: say so, and don't let the menu wait
            if (pair.state == SLOPPI_PAIR_REQUESTING) pair.state = SLOPPI_PAIR_FAILED;
            state = SLOPPI_CLI_SIGNED_OUT;
            status_text = kNoOnline;
#endif
#ifdef SLOPPI_CLIENT_TEST
            TestCommandDone(cmd);
#endif
        }
    }

    void TickAutoTournament(uint64_t now) {
        if (auto_phase == 0) {
            // The harness seeds the normal Sloppi config with an already linked account.
            const char *count = std::getenv("SSB64_SLOPPI_FRIENDLIES");
            auto_friendlies = count ? std::atoi(count) : 0;
            syNetGekkoSetTimeLimit(1);
            port_netplay_scene_mark_entered();
            auto_phase = 1;
        }
        std::string id;
        int game = 1, stage = -1;
        bool friendly = false;
        {
            std::lock_guard<std::mutex> lk(mu);
            if (state != SLOPPI_CLI_ONLINE || fetching_sets) return;
            if (auto_phase == 1) {
                for (const auto &s : my_sets) {
                    if (s.status == "callable") {
                        id = s.id;
                        break;
                    }
                }
            } else {
                if (active_set.status != "in_progress") return;
                id = active_set.id;
                game = active_set.game;
                friendly = active_set.friendlies_done < auto_friendlies;
                if (friendly && !active_set.stages.empty()) {
                    stage = active_set.stages.front();
                } else if (active_set.picker == 1) {
                    for (int kind : active_set.stages) {
                        if (stage < 0) stage = kind; // Single-stage event.
                        if (kind != active_set.last_stage) {
                            stage = kind;
                            break;
                        }
                    }
                }
            }
        }
        if (id.empty()) {
            sloppi_client_fetch_my_sets();
            auto_next_ms = now + 2000;
            return;
        }
        if (auto_phase == 1 && auto_friendlies > 0) {
            sloppi_client_set_join(id.c_str());
        } else {
            if (auto_phase != 1) sloppi_client_set_mode(friendly);
            /* SSB64_SLOPPI_AUTO_PICK_MS (demo screenshots only): stay on the pick screen this long, with the mode
             * already shown, before readying. Unset keeps the driver's timing unchanged. */
            const char *pick_ms = std::getenv("SSB64_SLOPPI_AUTO_PICK_MS");
            std::string pick_key = id + "/" + std::to_string(game) + (friendly ? "/f" : "/t");
            if (auto_phase != 1 && pick_ms && std::atoi(pick_ms) > 0 && pick_key != auto_pick_key) {
                auto_pick_key = pick_key;
                auto_next_ms = now + std::atoi(pick_ms);
                return;
            }
            const char *fighter = std::getenv("SSB64_SLOPPI_AUTO_FIGHTER");
            sloppi_client_set_ready(id.c_str(), game, fighter ? std::atoi(fighter) : 0, 0, stage);
        }
        auto_phase = 2;
        auto_next_ms = now + 300;
    }

    void TickAutoRoom(bool host, uint64_t now) {
        const char *n = std::getenv("SSB64_SLOPPI_ROOM_PLAYERS");
        const char *m = std::getenv("SSB64_SLOPPI_ROOM_MATCHES");
        const char *fk = std::getenv("SSB64_SLOPPI_AUTO_FIGHTER");
        const int players = std::clamp(n ? std::atoi(n) : 2, 2, NETPLAY_MAX_PLAYERS);
        netplay::LobbyView view;
        {
            std::lock_guard<std::mutex> lk(mu);
            if (state != SLOPPI_CLI_ONLINE || room_games >= (m ? std::atoi(m) : 1)) return;
            view = room.view;
        }
        auto_next_ms = now + 250;
        if (!view.player_count) {
            port_netplay_scene_mark_entered();
            if (host) {
                sloppi_client_room_host(players);
            } else {
                const char *path = std::getenv("SSB64_SLOPPI_AUTO_PEER_FILE");
                if (!path || !*path) return;
                std::ifstream in(path);
                std::string code;
                if (std::getline(in, code) && code.size() >= 4) sloppi_client_room_join(code.c_str());
            }
        } else if (view.state == NP_LOBBY_CONNECTED) {
            if (host && view.minutes != 1) sloppi_client_room_rules(6, 4, 1);
            else if (!view.picks[view.local_player].ready)
                sloppi_client_room_pick(fk ? std::atoi(fk) : view.local_player, 0, 1);
            else if (host && view.player_count == players && view.can_start()) sloppi_client_room_start();
        }
    }

    void TickAutoQuickLobby(uint64_t now) {
        const char *m = std::getenv("SSB64_SLOPPI_ROOM_MATCHES");
        netplay::LobbyView view;
        {
            std::lock_guard<std::mutex> lk(mu);
            if (state != SLOPPI_CLI_ONLINE || room.id.empty() || room_games >= (m ? std::atoi(m) : 1)) return;
            view = room.view;
        }
        auto_next_ms = now + 250;
        if (view.state == NP_LOBBY_CONNECTED && !view.picks[view.local_player].ready) {
            const auto &me = view.picks[view.local_player];
            port_log("SSB64 SloppiAuto: quick lobby ready game=%d fkind=%d\n", room_games + 1, (int)me.fkind);
            sloppi_client_room_pick(me.fkind, me.costume, 1);
        }
    }

    /* e2e viewer: watch the first live match ONLINE NOW lists. */
    void TickAutoSpectate(uint64_t now) {
        std::string mid;
        {
            std::lock_guard<std::mutex> lk(mu);
            /* SSB64_SLOPPI_AUTO_SPECTATE_GAME=N: wait for game N of an online-CSS session (<match>.gN) */
            const char *g = std::getenv("SSB64_SLOPPI_AUTO_SPECTATE_GAME");
            const std::string want = (g && std::atoi(g) >= 2) ? ".g" + std::string(g) : "";
            for (const auto &e : presence) {
                if (e.state == SLOPPI_PRESENCE_PLAYING && !e.match_id.empty() &&
                    (want.empty() || (e.match_id.size() > want.size() &&
                                      e.match_id.compare(e.match_id.size() - want.size(), want.size(), want) == 0))) {
                    mid = e.match_id;
                    break;
                }
            }
        }
        if (mid.empty()) {
            sloppi_client_presence_request();
            auto_next_ms = now + 1000;
            return;
        }
        port_log("SSB64 SloppiAuto: spectating match %s\n", mid.c_str());
        sloppi_client_spectate_request(mid.c_str());
        auto_phase = 3;
    }

    /** 128 random bits as hex. MSVC's random_device is the system's cryptographic generator. */
    static std::string RandomPassword() {
        std::random_device rd;
        char buf[33];
        std::snprintf(buf, sizeof(buf), "%08x%08x%08x%08x", rd(), rd(), rd(), rd());
        return buf;
    }

    /** Auto mode's account. A saved one is always reused; only a config without any account registers. */
    void AutoAccountStart(const char *mode, uint64_t now) {
        std::string fc;
        bool unreadable = false;
        {
            std::lock_guard<std::mutex> lk(mu);
            fc = friend_code;
            unreadable = config_unreadable;
        }
        if (unreadable) {
            port_log("SSB64 SloppiAuto: the saved sign-in can't be read; not making a new account. "
                     "Fix or remove the file, then restart.\n");
            auto_next_ms = now + 60000;
            return;
        }
        syNetGekkoSetTimeLimit(1);
        auto_phase = 1;
        auto_next_ms = now + 400;
        auto_retry_ms = now + auto_retry_delay_ms;
        if (!fc.empty()) {
            port_log("SSB64 SloppiAuto: using saved account %s mode=%s\n", fc.c_str(), mode);
            return; /* sloppi_client_init already queued RefreshMe, which connects it */
        }
        const char *tag = std::getenv("SSB64_SLOPPI_AUTO_TAG");
        if (!tag || !*tag) tag = (std::strstr(mode, "_a") ? "ALPH" : "BETA");
        const char *known = std::getenv("SSB64_SLOPPI_AUTO_PASSWORD");
        const bool has_known = known && *known;
        port_log("SSB64 SloppiAuto: registering tag=%s mode=%s\n", tag, mode);
        Command cmd{ CmdKind::Register };
        cmd.a = tag;
        cmd.b = has_known ? std::string(known) : RandomPassword();
        cmd.i1 = has_known ? 0 : 1;
        {
            std::lock_guard<std::mutex> lk(mu);
            state = SLOPPI_CLI_AUTH_BUSY;
            status_text = "Creating account...";
            cmd.intent = ++auth_intent;
        }
        Enqueue(std::move(cmd));
    }

    /** Not online yet: retry the saved account, slower each time. Never registers. */
    void AutoAccountRetry(uint64_t now) {
        std::string fc, token, password;
        {
            std::lock_guard<std::mutex> lk(mu);
            fc = friend_code;
            token = access_token;
            password = auto_password;
        }
        const char *known = std::getenv("SSB64_SLOPPI_AUTO_PASSWORD");
        if (known && *known) password = known;
        const bool rejected = !fc.empty() && token.empty();
        if (now < auto_retry_ms && !(rejected && !auto_login_tried)) return;
        if (fc.empty()) {
            port_log("SSB64 SloppiAuto: the account was not created; restart to try again.\n");
        } else if (!rejected) {
            port_log("SSB64 SloppiAuto: %s is not online yet; trying its saved sign-in again.\n", fc.c_str());
            Enqueue(Command{ CmdKind::RefreshMe });
        } else if (!password.empty()) {
            port_log("SSB64 SloppiAuto: the saved sign-in for %s was rejected; signing in again.\n", fc.c_str());
            sloppi_client_login(fc.c_str(), password.c_str());
        } else {
            port_log("SSB64 SloppiAuto: the saved sign-in for %s was rejected; not making a new account. "
                     "Sign in to it again, or set SSB64_SLOPPI_AUTO_PASSWORD.\n", fc.c_str());
        }
        auto_login_tried = auto_login_tried || rejected;
        auto_retry_ms = now + auto_retry_delay_ms;
        auto_retry_delay_ms = (std::min)(auto_retry_delay_ms * 2, (uint64_t)900000);
    }

    void TickAutoTest() {
        const char *mode = std::getenv("SSB64_SLOPPI_AUTO");
        if (!mode || !*mode) return;
        uint64_t now = NowMs();
        /* SSB64_SLOPPI_AUTO_NEXT: after the first online session, look for another match in this mode. */
        if (const char *next = std::getenv("SSB64_SLOPPI_AUTO_NEXT"); next && *next && auto_sessions_ended > 0) {
            mode = next;
            if (!auto_next_begun) {
                auto_next_begun = true;
                auto_phase = 2;
                auto_next_ms = now + 3000;
            }
        }
        if (now < auto_next_ms) return;
        if (std::strcmp(mode, "tournament") == 0) {
            TickAutoTournament(now);
            return;
        }

        int st = 0;
        std::string fc;
        {
            std::lock_guard<std::mutex> lk(mu);
            st = state;
            fc = friend_code;
        }

        if (auto_phase == 0) {
            AutoAccountStart(mode, now);
            return;
        }
        if (auto_phase == 1) {
            if (st != SLOPPI_CLI_ONLINE || fc.empty()) {
                AutoAccountRetry(now);
                auto_next_ms = now + 200;
                return;
            }
            const char *opt = std::getenv("SSB64_SLOPPI_AUTO_OPT_IN");
            if (opt && std::strcmp(opt, "1") == 0) {
                std::lock_guard<std::mutex> lk(mu);
                if (SwitchLocked(sloppi::kReplays) == kChecking || SwitchLocked(sloppi::kDebug) == kChecking) {
                    auto_next_ms = now + 200;
                    return;
                }
                for (const auto kind : { sloppi::kReplays, sloppi::kDebug })
                    if (!consent.Id(kind).empty()) AllowLocked(kind, consent.Id(kind));
            }
            const char *my_code_file = std::getenv("SSB64_SLOPPI_AUTO_CODE_FILE");
            if (my_code_file && *my_code_file) {
                std::ofstream out(my_code_file, std::ios::trunc);
                if (out) out << fc;
            }
            auto_phase = 2;
            auto_next_ms = now + 300;
            return;
        }
        if (auto_phase == 3 && (std::strcmp(mode, "queue") == 0 || std::strncmp(mode, "quickplay", 9) == 0)) {
            TickAutoQuickLobby(now);
            return;
        }
        if (auto_phase == 2) {
            if (st != SLOPPI_CLI_ONLINE) return;
            if (std::strcmp(mode, "spectate") == 0) {
                TickAutoSpectate(now);
                return;
            }
            if (std::strcmp(mode, "room_host") == 0 || std::strcmp(mode, "room_join") == 0) {
                TickAutoRoom(std::strcmp(mode, "room_host") == 0, now);
                return;
            }
            const char *fk_env = std::getenv("SSB64_SLOPPI_AUTO_FIGHTER");
            int fkind = (fk_env && *fk_env) ? std::atoi(fk_env) : (std::strstr(mode, "_a") ? 1 : 0);
            if (std::strcmp(mode, "queue") == 0 || std::strncmp(mode, "quickplay", 9) == 0) {
                // The original quickplay_a/b scenarios used the rated queue.
                const char *rank = std::getenv("SSB64_SLOPPI_RANKED");
                const char *stage = std::getenv("SSB64_SLOPPI_STAGE");
                const bool ranked = std::strcmp(mode, "queue") != 0 || !rank || std::strcmp(rank, "0") != 0;
                const int stage_id = stage && *stage ? std::atoi(stage) : 6;
                port_log("SSB64 SloppiAuto: joining quickplay queue fkind=%d ranked=%d stage=%d\n",
                         fkind, ranked, ranked ? 6 : stage_id);
                sloppi_client_queue_join(ranked, stage_id, fkind, 0);
                auto_phase = 3;
            } else if (std::strncmp(mode, "direct", 6) == 0) {
                const char *peer_file = std::getenv("SSB64_SLOPPI_AUTO_PEER_FILE");
                if (!peer_file || !*peer_file) return;
                std::ifstream in(peer_file);
                std::string peer_code;
                if (in) std::getline(in, peer_code);
                if (peer_code.size() < 4) {
                    auto_next_ms = now + 250;
                    return;
                }
                port_log("SSB64 SloppiAuto: direct_connect to %s fkind=%d\n", peer_code.c_str(), fkind);
                sloppi_client_direct_connect(peer_code.c_str(), fkind, 0, 6);
                auto_phase = 3;
            }
        }
    }
};

SloppiClient &Client() {
    static SloppiClient s;
    return s;
}

} // namespace

extern "C" void sloppi_client_init(void) {
    auto &c = Client();
    if (c.running.exchange(true)) return;
    // MAX_FRAMES exits through normal process teardown. Join before Client's static destructor.
    std::atexit(sloppi_client_shutdown);
    {
        std::lock_guard<std::mutex> lk(c.mu);
        c.server_url = ResolveServerUrl();
        c.config_path = ResolveConfigPath();
        c.LoadConfigLocked();
        if (!c.access_token.empty() && !c.friend_code.empty()) {
            c.state = SLOPPI_CLI_AUTH_BUSY;
            c.status_text = "Connecting as " + c.friend_code + "...";
        }
    }
    c.worker = std::thread([&c]() { c.WorkerLoop(); });

    bool has_tok = false;
    {
        std::lock_guard<std::mutex> lk(c.mu);
        has_tok = !c.access_token.empty();
    }
    if (has_tok) {
        c.Enqueue(Command{ CmdKind::RefreshMe });
    }
}

extern "C" void sloppi_client_shutdown(void) {
    auto &c = Client();
    {
        std::lock_guard<std::mutex> lk(c.mu);
        if (!c.running.exchange(false)) return;
    }
    c.cv.notify_all();
    {
        std::lock_guard<std::mutex> lk(c.mu);
        c.CloseSettingsLocked(); // first: a request can keep the worker for a while, and a new copy may be starting after an update
    }
    if (c.worker.joinable()) c.worker.join();
    c.CloseWs();
    sloppi_adapter_close();
}

extern "C" void sloppi_client_poll(void) {
    auto &c = Client();
    if (!c.running.load()) sloppi_client_init();

    c.TickAutoTest();

    {
        /* The watched match's CONFIG is here; start its battle. */
        std::vector<uint8_t> cfg, state;
        int players = 0;
        {
            std::lock_guard<std::mutex> lk(c.mu);
            SpectateView &s = c.spec;
            if (s.phase == SLOPPI_SPECTATE_BUFFERING && !s.launched && !s.cfg.empty() && c.state == SLOPPI_CLI_ONLINE) {
                s.launched = true;
                cfg = s.cfg;
                state = s.state;
                players = s.players;
            }
        }
        if (!cfg.empty() && port_netplay_spectate_begin(cfg.data(), (uint32_t)cfg.size(), players, state.data(),
                                                         (uint32_t)state.size()) == 0) {
            std::lock_guard<std::mutex> lk(c.mu);
            c.SendLocked(json{ { "type", "spectate_leave" } });
            c.spec = SpectateView{};
            c.status_text = "Can't watch: another game version or rules.";
        }
    }

    /* Drive UDP hole punch / relay transition on game thread when paired. */
    bool should_begin_adapter = false;
    bool should_launch_match = false;
    ActiveMatch launch_copy;
#ifdef SRD_RMGK_CORE
    // An online CSS session owns the socket until a player leaves. The room's own next-game launch and adapter
    // close (the old ready-up flow) wait; rematches happen on the CSS.
    if (syNetGekkoOnlineActive() != 0) return;
#endif
    {
        std::lock_guard<std::mutex> lk(c.mu);
        if (c.close_room_adapter) {
            sloppi_adapter_close();
            c.close_room_adapter = false;
        }
        if (c.state == SLOPPI_CLI_CONNECTING_UDP && c.match.active) {
            if (!c.match.adapter_started) {
                c.match.adapter_started = true;
                c.slow = 0;
                c.slow_ms = -1; // of the game before
                should_begin_adapter = true;
                launch_copy = c.match;
            }
        }
    }

    if (should_begin_adapter) {
        if (!sloppi_adapter_begin_room(launch_copy.udp_host.c_str(), launch_copy.udp_port,
                                       launch_copy.session_token, launch_copy.slot,
                                       launch_copy.slot_key ? launch_copy.room_view.player_count : 2,
                                       launch_copy.slot_key)) {
            std::lock_guard<std::mutex> lk(c.mu);
            if (launch_copy.slot_key) return c.LeaveRoomLocked("Couldn't open a network port. Try again.", true);
            c.state = SLOPPI_CLI_ONLINE;
            c.match.active = false;
            c.status_text = "Couldn't open a network port. Try again.";
            return;
        }
        sloppi_adapter_peer_keys(launch_copy.pair_keys, 4);
    }

    int st = 0;
    {
        std::lock_guard<std::mutex> lk(c.mu);
        st = c.state;
    }

    if (st == SLOPPI_CLI_CONNECTING_UDP) {
        sloppi_adapter_poll();
        if (sloppi_adapter_is_ready()) {
            std::lock_guard<std::mutex> lk(c.mu);
            if (c.match.active && !c.match.match_launched && c.SlowCheckLocked()) {
                c.match.match_launched = true;
                c.state = SLOPPI_CLI_IN_MATCH;
                c.last_match_was_sloppi = true;
                c.status_text = sloppi_adapter_is_relayed() ? "In match (via server)" : "In match (direct)";
                launch_copy = c.match;
                should_launch_match = true;
            }
        } else if (sloppi_adapter_state() == SLOPPI_TRANS_FAILED) {
            sloppi_adapter_close();
            std::lock_guard<std::mutex> lk(c.mu);
            if (c.match.slot_key) return c.LeaveRoomLocked("Connection failed. Try again.", true);
            c.state = SLOPPI_CLI_ONLINE;
            c.match.active = false;
            c.status_text = "Connection failed. Try again.";
        }
    }

    if (should_launch_match) {
        bool configured;
        const int count = launch_copy.slot_key ? launch_copy.room_view.player_count : 2;
        if (launch_copy.mode == "ranked") {
            launch_copy.p1.tap_jump_disabled = launch_copy.p2.tap_jump_disabled = kRankedTapJumpDisabled;
            for (auto &pick : launch_copy.room_view.picks) pick.tap_jump_disabled = kRankedTapJumpDisabled;
        }
        if (launch_copy.slot_key) {
            configured = netplay::apply_room_config(launch_copy.room_view, launch_copy.rng_seed,
                                                    launch_copy.shared_settings);
        } else {
            uint8_t cfg[4096];
            uint32_t cfg_len = port_netplay_build_config(&launch_copy.p1, &launch_copy.p2,
                                                         launch_copy.stage_kind, launch_copy.delay,
                                                         launch_copy.rollback_frames, launch_copy.rng_seed,
                                                         cfg, sizeof(cfg));
            configured = cfg_len > 0 && port_netplay_apply_config(cfg, cfg_len);
        }
        if (configured) {
            port_log("SSB64 Sloppi: launching battle match=%s slot=%d relayed=%d\n",
                     launch_copy.match_id.c_str(), launch_copy.slot, sloppi_adapter_is_relayed());
            const char *addresses[NETPLAY_MAX_PLAYERS] = {};
            for (int i = 0; i < count; ++i) addresses[i] = sloppi_adapter_address(i);
            bool online_css = false;
#ifdef SRD_RMGK_CORE
            // A two-player Quick Play or Friend Code match on the RMG-K core goes to the VS CSS in input lockstep.
            // Quick Play pairs through a two-player room (mode ranked/unranked); Friend Code through a plain pairing
            // (mode direct). A tournament set's games (mode direct with a set) keep their own flow.
            bool in_set;
            {
                std::lock_guard<std::mutex> lk(c.mu);
                in_set = !c.active_set.status.empty();
            }
            const bool friend_code = !launch_copy.slot_key && launch_copy.mode == "direct" && !in_set;
            // Ranked Quick Play can instead use a solo CSS (gNetplay.RankedSoloCSS = 1): each player picks alone,
            // the room carries the picks, and each game launches straight into the battle as with the flag off.
            const bool ranked_solo = launch_copy.mode == "ranked" && CVarGetInteger("gNetplay.RankedSoloCSS", 0) != 0;
            const bool quick_play = launch_copy.slot_key && IsQuickPlay(launch_copy.mode) && !ranked_solo;
            if (count == 2 && (friend_code || quick_play) && port_netplay_core_is_rmgk() != 0) {
                port_netplay_set_online_opponent(launch_copy.slot_key ? launch_copy.room_view.tags[1 - launch_copy.slot].c_str()
                                                                      : launch_copy.opponent.c_str());
                online_css = port_netplay_begin_online(launch_copy.slot, addresses, count, 0,
                                                       launch_copy.mode == "ranked" ? 1 : 0) != 0;
                if (online_css) {
                    std::lock_guard<std::mutex> lk(c.mu);
                    c.online_base_id = launch_copy.match_id;
                }
            }
#endif
            if (!online_css) port_netplay_begin_match(launch_copy.slot, addresses, count, 0);
        } else {
            sloppi_adapter_close();
            std::lock_guard<std::mutex> lk(c.mu);
            c.state = SLOPPI_CLI_ONLINE;
            c.match.active = false;
            c.last_match_was_sloppi = false;
            c.status_text = "Match setup failed. Try again.";
            if (launch_copy.slot_key) c.LeaveRoomLocked("Match setup failed. Try again.", true);
        }
    }
}

extern "C" int sloppi_client_state(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.state;
}

extern "C" int sloppi_client_is_signed_in(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return (!c.access_token.empty() && !c.friend_code.empty()) ? 1 : 0;
}

extern "C" const char *sloppi_client_friend_code(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    c.snap_friend_code = c.friend_code;
    return c.snap_friend_code.c_str();
}

extern "C" const char *sloppi_client_status_text(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    // Only what may be lost is worth hiding other news. A copy that does not own the settings says so when there are none.
    const bool online = c.state == SLOPPI_CLI_ONLINE, offline = c.state == SLOPPI_CLI_SIGNED_OUT || c.state == SLOPPI_CLI_AUTH_BUSY;
    bool idle = (c.choice_at_risk && (online || offline)) || (offline && c.own.Held());
    for (const char *no_news : {"Online as ", "Signed in as ", "Sign in or "}) idle |= (online || offline) && c.status_text.rfind(no_news, 0) == 0;
    c.snap_status = c.save_problem && idle ? c.save_problem : c.status_text;
    return c.snap_status.c_str();
}

extern "C" const char *sloppi_client_opponent_code(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    c.snap_opponent = c.opponent_code;
    return c.snap_opponent.c_str();
}

extern "C" const char *sloppi_client_server_url(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    c.snap_url = c.server_url;
    return c.snap_url.c_str();
}

extern "C" int sloppi_client_online_count(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.online_count;
}

extern "C" int sloppi_client_rating(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.rating;
}

extern "C" int sloppi_client_wins(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.wins;
}

extern "C" int sloppi_client_losses(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.losses;
}

// The folder of the sign-in. The replays are in its folder replays (sloppi_client_on_match_end); up to beta5.1 they lay beside the sign-in.
std::filesystem::path sloppi_client_folder() {
    auto &c = Client();
    {
        std::lock_guard<std::mutex> lk(c.mu);
        if (!c.config_path.empty()) return c.config_path.parent_path();
    }
    return ResolveConfigPath().parent_path();
}

extern "C" int sloppi_client_opt_in_replays(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.consent.On(sloppi::kReplays) ? 1 : 0;
}

extern "C" int sloppi_client_opt_in_debug(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.consent.On(sloppi::kDebug) ? 1 : 0;
}

extern "C" int sloppi_client_slow_connection(int *ms, int *seconds_left) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.state != SLOPPI_CLI_CONNECTING_UDP || !c.match.active) return 0;
    if (ms) *ms = c.slow_ms;
    if (seconds_left) *seconds_left = c.slow_left;
    return c.slow;
}

extern "C" void sloppi_client_slow_answer(int yes) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.state != SLOPPI_CLI_CONNECTING_UDP) return;
    if (c.slow == 1 || (c.slow == 2 && !yes)) sloppi_adapter_check_answer(yes);
}

extern "C" int sloppi_client_is_relayed(void) {
    return sloppi_adapter_is_relayed();
}

extern "C" int sloppi_client_active_match(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.last_match_was_sloppi ? 1 : 0;
}

extern "C" void sloppi_client_register(const char *tag, const char *password) {
    auto &c = Client();
    if (!c.running.load()) sloppi_client_init();
    Command cmd{ CmdKind::Register };
    {
        std::lock_guard<std::mutex> lk(c.mu);
        c.state = SLOPPI_CLI_AUTH_BUSY;
        c.status_text = "Creating account...";
        cmd.intent = ++c.auth_intent;
    }
    cmd.a = tag ? tag : "";
    cmd.b = password ? password : "";
    c.Enqueue(std::move(cmd));
}

extern "C" void sloppi_client_login(const char *friend_code, const char *password) {
    auto &c = Client();
    if (!c.running.load()) sloppi_client_init();
    Command cmd{ CmdKind::Login };
    {
        std::lock_guard<std::mutex> lk(c.mu);
        c.state = SLOPPI_CLI_AUTH_BUSY;
        c.status_text = "Signing in...";
        cmd.intent = ++c.auth_intent;
    }
    cmd.a = friend_code ? friend_code : "";
    cmd.b = password ? password : "";
    c.Enqueue(std::move(cmd));
}

extern "C" void sloppi_client_logout(void) {
    sloppi_adapter_close();
    auto &c = Client();
    Command cmd{ CmdKind::Logout };
    {
        // Signed out from here on, whatever answers are still on their way. The server is told with the old token.
        std::lock_guard<std::mutex> lk(c.mu);
        ++c.auth_intent;
        c.pair = DevicePair{};
        cmd.token = c.access_token;
        cmd.i1 = !c.SessionOverLocked();
        if (cmd.i1) c.status_text = kEndNotKept; // now, and not only once the server has answered
    }
    c.Enqueue(std::move(cmd));
}

extern "C" const char *sloppi_client_upload_text(int debug) {
    static const char *const kText[] = { "OFF", "ON", "WAITING", "CHECKING", "OFF HERE" };
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    const auto kind = debug ? sloppi::kDebug : sloppi::kReplays;
    c.drawn[kind] = c.DrawLocked(kind);
    return kText[c.drawn[kind].says];
}

extern "C" int sloppi_client_press_upload(int debug) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.PressLocked(debug ? sloppi::kDebug : sloppi::kReplays) ? 1 : 0;
}

extern "C" void sloppi_client_hide_uploads(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    for (auto &one : c.drawn) one = {};
    c.watch_drawn.reset();
    c.watch_seen = 0;
}

extern "C" const char *sloppi_client_watch_text(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.WatchTextLocked();
}

extern "C" const char *sloppi_client_watch_help(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.WatchHelpLocked();
}

extern "C" int sloppi_client_press_watch(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.PressWatchLocked() ? 1 : 0;
}

extern "C" int sloppi_client_region(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return SloppiClient::RegionIndex(c.region);
}

extern "C" void sloppi_client_set_region(int region) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    c.region = SloppiClient::RegionName(region);
    c.SaveConfigLocked();
}

extern "C" void sloppi_client_queue_join(int ranked, int stage_id, int fkind, int costume) {
    auto &c = Client();
    std::string region;
    {
        std::lock_guard<std::mutex> lk(c.mu);
        region = c.region;
    }
    json j = {
        { "type", "queue_join" },
        { "ranked", ranked != 0 },
        { "region", region },
        { "fkind", fkind },
        { "costume", costume },
        { "tap_jump_disabled", port_netplay_tap_jump_disabled_local() ? 1 : 0 },
        { "lobby", true }  // Stay together at character select between games.
    };
    if (!ranked) j["stage_id"] = stage_id;
    std::lock_guard<std::mutex> lk(c.mu);
    c.quick_ranked = ranked != 0;
    c.state = SLOPPI_CLI_QUEUED;
    c.status_text = c.SearchingText();
    c.SendLocked(j);
}

extern "C" void sloppi_client_presence_request(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.access_token.empty()) return;
    c.SendLocked(json{ { "type", "presence_get" }, { "region", c.region } });
}

extern "C" int sloppi_client_presence_counts(int *online, int *searching, int *playing) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (online) *online = c.presence_counts[0];
    if (searching) *searching = c.presence_counts[1];
    if (playing) *playing = c.presence_counts[2];
    return c.presence_seen ? 1 : 0;
}

extern "C" int sloppi_client_presence_count(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return (int)c.presence.size();
}

extern "C" int sloppi_client_presence_get(int idx, char *code_out, int code_cap, char *opp_out, int opp_cap,
                                          int *state, int *ranked, int *region, int *is_me) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (idx < 0 || idx >= (int)c.presence.size()) return 0;
    const PresenceEntry &e = c.presence[(size_t)idx];
    if (code_out && code_cap > 0) snprintf(code_out, (size_t)code_cap, "%s", e.friend_code.c_str());
    if (opp_out && opp_cap > 0) snprintf(opp_out, (size_t)opp_cap, "%s", e.opponent.c_str());
    if (state) *state = e.state;
    if (ranked) *ranked = e.ranked;
    if (region) *region = e.region;
    if (is_me) *is_me = e.me ? 1 : 0;
    return 1;
}

extern "C" int sloppi_client_quick_play_info(int *ranked, int *stage_id) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    const bool paired = c.match.active && IsQuickPlay(c.match.mode);
    if (!paired && c.state != SLOPPI_CLI_QUEUED) return 0;
    if (ranked) *ranked = c.quick_ranked;
    if (stage_id) *stage_id = paired ? c.match.stage_kind : -1;
    return 1;
}

extern "C" void sloppi_client_queue_leave(void) {
    auto &c = Client();
    Command cmd{ CmdKind::WsSendJson };
    cmd.a = R"({"type":"queue_leave"})";
    c.Enqueue(std::move(cmd));
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.state == SLOPPI_CLI_QUEUED) {
        c.state = SLOPPI_CLI_ONLINE;
        c.status_text = "Online as " + c.friend_code;
    }
}

extern "C" void sloppi_client_direct_connect(const char *friend_code, int fkind, int costume, int stage_kind) {
    auto &c = Client();
    json j = {
        { "type", "direct_connect" },
        { "friend_code", friend_code ? friend_code : "" },
        { "fkind", fkind },
        { "costume", costume },
        { "tap_jump_disabled", port_netplay_tap_jump_disabled_local() ? 1 : 0 },
        { "stage_kind", stage_kind }
    };
    {
        std::lock_guard<std::mutex> lk(c.mu);
        c.state = SLOPPI_CLI_DIRECT_WAIT;
        c.status_text = std::string("Connecting to ") + (friend_code ? friend_code : "") + "...";
    }
    Command cmd{ CmdKind::WsSendJson };
    cmd.a = j.dump();
    c.Enqueue(std::move(cmd));
}

bool sloppi_client_room_view(netplay::LobbyView &view, char *code, int cap) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.room.id.empty()) return false;
    view = c.room.view;
    // Quick Play lobbies have no code to share; the menu shows the mode in its place.
    const char *label = c.room.mode == "ranked" ? "RANKED" : c.room.mode == "unranked" ? "UNRANKED" : c.room.code.c_str();
    std::snprintf(code, cap, "%s", label);
    return true;
}

static void OpenRoom(const json &j) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.state != SLOPPI_CLI_ONLINE || !c.room.id.empty()) return;
#if defined(_WIN32) || defined(SLOPPI_CURL)
    if (!c.ws_open.load()) {
        c.status_text = "Disconnected. Sign in again.";
        return;
    }
#endif
    c.state = SLOPPI_CLI_ROOM_WAIT;
    c.status_text = "Connecting to room...";
    c.SendLocked(j);
}

extern "C" void sloppi_client_room_host(int capacity) {
    OpenRoom({{"type", "room_host"}, {"max_players", capacity}});
}

extern "C" void sloppi_client_room_join(const char *code) {
    OpenRoom({{"type", "room_join"}, {"code", code}});
}

extern "C" void sloppi_client_room_leave(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (!c.room.id.empty() || c.state == SLOPPI_CLI_ROOM_WAIT) c.LeaveRoomLocked("Left room.", true);
}

extern "C" void sloppi_client_room_pick(int fkind, int costume, int ready) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.room.view.state != NP_LOBBY_CONNECTED) return;
    json j = {{"type", "room_pick"}, {"fkind", fkind}, {"costume", costume}, {"ready", ready != 0},
              {"tap_jump_disabled", port_netplay_tap_jump_disabled_local()}};
    if (c.room.mode == "unranked") j["stage_kind"] = c.room.my_stage;
    c.SendLocked(j);
}

extern "C" int sloppi_client_room_quick_mode(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.room.id.empty()) return 0;
    return c.room.mode == "ranked" ? 1 : c.room.mode == "unranked" ? 2 : 0;
}

extern "C" int sloppi_client_room_my_stage(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.room.my_stage;
}

extern "C" void sloppi_client_room_set_stage(int stage_kind) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.room.mode != "unranked" || c.room.view.state != NP_LOBBY_CONNECTED) return;
    const auto &me = c.room.view.picks[c.room.view.local_player];
    c.room.my_stage = stage_kind;
    c.SendLocked({{"type", "room_pick"}, {"fkind", me.fkind}, {"costume", me.costume}, {"ready", me.ready != 0},
                  {"tap_jump_disabled", me.tap_jump_disabled}, {"stage_kind", stage_kind}});
}

extern "C" void sloppi_client_room_rules(int stage, int stocks, int minutes) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.room.view.state != NP_LOBBY_CONNECTED || c.room.view.local_player != 0) return;
    c.SendLocked({{"type", "room_rules"}, {"stage_kind", stage}, {"stocks", stocks}, {"minutes", minutes}});
}

extern "C" void sloppi_client_room_start(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    const auto &v = c.room.view;
    if (!v.can_start()) return;
    if (!netplay::valid_room_picks(v)) {
        c.status_text = "Check fighters and costumes.";
        return;
    }
    uint8_t costumes[NETPLAY_MAX_PLAYERS];
    if (!netplay::match_costumes(v.picks, v.player_count, costumes)) {
        c.status_text = "Too few costumes. Change a fighter.";
        return;
    }
    c.SendLocked({{"type", "room_start"}, {"shared_settings", netplay::shared_settings()}});
}

extern "C" void sloppi_client_cancel(void) {
    auto &c = Client();
    sloppi_adapter_close();
    int st = 0;
    {
        std::lock_guard<std::mutex> lk(c.mu);
        st = c.state;
        if (st == SLOPPI_CLI_QUEUED || st == SLOPPI_CLI_DIRECT_WAIT || st == SLOPPI_CLI_CONNECTING_UDP) {
            c.state = SLOPPI_CLI_ONLINE;
            c.match.active = false;
            c.status_text = "Online as " + c.friend_code;
        }
    }
    if (st == SLOPPI_CLI_QUEUED) {
        sloppi_client_queue_leave();
    }
}

extern "C" void sloppi_client_fetch_leaderboard(const char *mode) {
    Command cmd{ CmdKind::FetchLeaderboard };
    cmd.a = (mode && *mode) ? mode : "unranked";
    Client().Enqueue(std::move(cmd));
}

extern "C" void sloppi_client_fetch_leaderboard_region(int region) {
    Command cmd{ CmdKind::FetchLeaderboard };
    cmd.a = "ranked";
    cmd.b = SloppiClient::RegionName(region);
    Client().Enqueue(std::move(cmd));
}

extern "C" int sloppi_client_leaderboard_count(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return (int)c.leaderboard.size();
}

extern "C" int sloppi_client_leaderboard_get(int idx, char *code_out, int code_cap,
                                             int *rating_out, int *wins_out, int *losses_out) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (idx < 0 || idx >= (int)c.leaderboard.size()) return 0;
    const auto &e = c.leaderboard[idx];
    if (code_out && code_cap > 0) {
        std::snprintf(code_out, (size_t)code_cap, "%s", e.friend_code.c_str());
    }
    if (rating_out) *rating_out = e.rating;
    if (wins_out) *wins_out = e.wins;
    if (losses_out) *losses_out = e.losses;
    return 1;
}

extern "C" int sloppi_client_leaderboard_main(int idx) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (idx < 0 || idx >= (int)c.leaderboard.size()) return -1;
    return c.leaderboard[idx].main_fkind;
}

extern "C" void sloppi_client_fetch_tournaments(void) {
    Client().Enqueue(Command{ CmdKind::FetchTournaments });
}

extern "C" int sloppi_client_tournament_count(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return (int)c.tournaments.size();
}

extern "C" int sloppi_client_tournament_get(int idx, char *id_out, int id_cap,
                                            char *name_out, int name_cap,
                                            char *status_out, int status_cap,
                                            int *players_out, int *max_out) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (idx < 0 || idx >= (int)c.tournaments.size()) return 0;
    const auto &t = c.tournaments[idx];
    if (id_out && id_cap > 0) std::snprintf(id_out, (size_t)id_cap, "%s", t.id.c_str());
    if (name_out && name_cap > 0) std::snprintf(name_out, (size_t)name_cap, "%s", t.name.c_str());
    if (status_out && status_cap > 0) std::snprintf(status_out, (size_t)status_cap, "%s", t.status.c_str());
    if (players_out) *players_out = t.players;
    if (max_out) *max_out = t.max_players;
    return 1;
}

extern "C" void sloppi_client_join_tournament(const char *tournament_id) {
    if (!tournament_id || !*tournament_id) return;
    Command cmd{ CmdKind::JoinTournament };
    cmd.a = tournament_id;
    Client().Enqueue(std::move(cmd));
}

extern "C" void sloppi_client_pair_start(void) {
    auto &c = Client();
    {
        std::lock_guard<std::mutex> lk(c.mu);
        c.pair = DevicePair{};
        c.pair.state = SLOPPI_PAIR_REQUESTING;
    }
    c.Enqueue(Command{ CmdKind::PairStart });
}

extern "C" int sloppi_client_pair_state(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.pair.state;
}

extern "C" int sloppi_client_pair_get(char *code_out, int code_cap, char *url_out, int url_cap) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (code_out && code_cap > 0) std::snprintf(code_out, (size_t)code_cap, "%s", c.pair.code.c_str());
    if (url_out && url_cap > 0) std::snprintf(url_out, (size_t)url_cap, "%s", c.pair.url.c_str());
    uint64_t now = c.NowMs();
    return (c.pair.state == SLOPPI_PAIR_WAITING && c.pair.expires_ms > now) ? (int)((c.pair.expires_ms - now) / 1000) : 0;
}

extern "C" void sloppi_client_pair_cancel(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    c.pair = DevicePair{};
}

extern "C" void sloppi_client_startgg_link_start(void) {
    Client().Enqueue(Command{ CmdKind::StartggLinkStart });
}

extern "C" int sloppi_client_startgg_link_state(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.link.state;
}

extern "C" const char *sloppi_client_startgg_link_code(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    c.snap_link_code = c.link.code;
    return c.snap_link_code.c_str();
}

extern "C" const char *sloppi_client_startgg_link_url(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    c.snap_link_url = c.link.url;
    return c.snap_link_url.c_str();
}

extern "C" const char *sloppi_client_startgg_gamer_tag(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    c.snap_gamer_tag = c.link.gamer_tag;
    return c.snap_gamer_tag.c_str();
}

extern "C" void sloppi_client_startgg_unlink(void) {
    Client().Enqueue(Command{ CmdKind::StartggUnlink });
}

extern "C" void sloppi_client_fetch_my_sets(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.fetching_sets || c.access_token.empty()) return;
    c.fetching_sets = true;
    c.my_sets.clear();
    c.queue.push_back(Command{ CmdKind::FetchMySets });
    c.cv.notify_one();
}

extern "C" int sloppi_client_refresh_x_down(void) {
    // Borrow controllers already opened by the port. N64 pads use Z instead.
    int count = SDL_NumJoysticks();
    for (int i = 0; i < count; ++i) {
        auto *pad = SDL_GameControllerFromInstanceID(SDL_JoystickGetDeviceInstanceID(i));
        if (pad && SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_X)) return 1;
    }
    return 0;
}

extern "C" int sloppi_client_my_set_count(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return (int)c.my_sets.size();
}

extern "C" int sloppi_client_my_set_get(int idx, char *id_out, int id_cap, char *event_out, int event_cap,
                                       char *round_out, int round_cap, char *opponent_out, int opponent_cap,
                                       int *online_out, int *best_of_out, int *me_out, int *opponent_score_out,
                                       char *status_out, int status_cap) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (idx < 0 || idx >= (int)c.my_sets.size()) return 0;
    const auto &s = c.my_sets[idx];
    if (id_out && id_cap > 0) std::snprintf(id_out, (size_t)id_cap, "%s", s.id.c_str());
    if (event_out && event_cap > 0) std::snprintf(event_out, (size_t)event_cap, "%s", s.event.c_str());
    if (round_out && round_cap > 0) std::snprintf(round_out, (size_t)round_cap, "%s", s.round.c_str());
    if (opponent_out && opponent_cap > 0) std::snprintf(opponent_out, (size_t)opponent_cap, "%s", s.opponent.c_str());
    if (online_out) *online_out = s.online;
    if (best_of_out) *best_of_out = s.best_of;
    if (me_out) *me_out = s.me;
    if (opponent_score_out) *opponent_score_out = s.them;
    if (status_out && status_cap > 0) std::snprintf(status_out, (size_t)status_cap, "%s", s.status.c_str());
    return 1;
}

extern "C" void sloppi_client_set_join(const char *set_id) {
    if (!set_id || !*set_id) return;
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.state != SLOPPI_CLI_ONLINE) return;
    for (const auto &entry : c.my_sets) {
        if (entry.id != set_id || (entry.status != "callable" && entry.status != "in_progress")) continue;
        auto &s = c.active_set;
        s = SetContext{entry};
        s.game = s.me + s.them + 1;
        s.status = "joining";
        c.state = SLOPPI_CLI_DIRECT_WAIT;
        c.status_text = "Waiting for " + s.opponent + "...";
        json j = { { "type", "set_join" }, { "set_id", s.id } };
        c.queue.push_back(Command{ CmdKind::WsSendJson, j.dump() });
        c.cv.notify_one();
        return;
    }
}

extern "C" void sloppi_client_set_mode(int friendly) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    auto &s = c.active_set;
    if (s.status != "in_progress" || s.friendly == (friendly != 0)) return;
    s.friendly = friendly != 0;
    c.status_text = s.friendly ? "Warm-up games do not count." : "This game counts toward the set.";
    c.SendModeLocked();
}

extern "C" int sloppi_client_set_friendly(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.active_set.friendly;
}

extern "C" int sloppi_client_set_opponent_friendly(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.active_set.opponent_friendly;
}

extern "C" void sloppi_client_set_ready(const char *set_id, int game_number, int fkind, int costume, int stage_kind) {
    if (!set_id || !*set_id || game_number < 1) return;
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.state != SLOPPI_CLI_ONLINE) return;
    if (game_number == 1 && c.active_set.id.empty()) {
        // The original automatic tournament driver readies game one directly.
        c.active_set = SetContext{};
        c.active_set.id = set_id;
        for (const auto &s : c.my_sets) {
            if (s.id == set_id) {
                c.active_set = SetContext{s};
                break;
            }
        }
    } else if (c.active_set.id != set_id || c.active_set.status != "in_progress" ||
               c.active_set.game != game_number) {
        return;
    }
    auto &s = c.active_set;
    if (!s.friendly && s.picker != 1) stage_kind = -1;
    else if (std::find(s.stages.begin(), s.stages.end(), stage_kind) == s.stages.end()) return;
    json j = {
        { "type", "set_ready" }, { "set_id", s.id }, { "game_number", game_number },
        { "friendly", s.friendly }, { "fkind", fkind }, { "costume", costume },
        { "tap_jump_disabled", port_netplay_tap_jump_disabled_local() ? 1 : 0 },
        { "stage_kind", stage_kind < 0 ? json(nullptr) : json(stage_kind) }
    };
    s.status = "waiting";
    c.state = SLOPPI_CLI_DIRECT_WAIT;
    c.status_text = "Waiting for opponent...";
    c.queue.push_back(Command{ CmdKind::WsSendJson, j.dump() });
    c.cv.notify_one();
}

extern "C" void sloppi_client_set_cancel(void) {
    auto &c = Client();
    bool close_adapter = false;
    {
        std::lock_guard<std::mutex> lk(c.mu);
        auto &s = c.active_set;
        if (s.id.empty() || c.state == SLOPPI_CLI_IN_MATCH) return;
        bool unready = s.status == "waiting" && !s.stages.empty();
        if (s.status == "joining" || s.status == "waiting" || s.status == "playing" || s.status == "in_progress") {
            close_adapter = c.state == SLOPPI_CLI_CONNECTING_UDP;
            c.CancelSetLocked(unready);
            c.match.active = false;
            c.status_text = unready ? "Choose your mode and fighter." : "Set cancelled.";
        }
        if (!unready) s = SetContext{};
    }
    if (close_adapter) sloppi_adapter_close();
}

extern "C" const char *sloppi_client_set_id(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    c.snap_set_id = c.active_set.id;
    return c.snap_set_id.c_str();
}

extern "C" const char *sloppi_client_set_event_name(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    c.snap_set_event = c.active_set.event;
    return c.snap_set_event.c_str();
}

extern "C" const char *sloppi_client_set_round_text(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    c.snap_set_round = c.active_set.round;
    return c.snap_set_round.c_str();
}

extern "C" const char *sloppi_client_set_opponent_tag(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    c.snap_set_opponent = c.active_set.opponent;
    return c.snap_set_opponent.c_str();
}

extern "C" int sloppi_client_set_game_number(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.active_set.game;
}

extern "C" int sloppi_client_set_best_of(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.active_set.best_of;
}

extern "C" void sloppi_client_set_score(int *me_out, int *opponent_out) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (me_out) *me_out = c.active_set.me;
    if (opponent_out) *opponent_out = c.active_set.them;
}

extern "C" int sloppi_client_set_stage_picker(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.active_set.picker;
}

extern "C" int sloppi_client_set_stage_count(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return (int)c.active_set.stages.size();
}

extern "C" int sloppi_client_set_stage_kind(int idx) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    const auto &stages = c.active_set.stages;
    return idx < 0 || idx >= (int)stages.size() ? -1 : stages[idx];
}

extern "C" const char *sloppi_client_set_status(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    c.snap_set_status = c.active_set.status;
    return c.snap_set_status.c_str();
}

extern "C" int sloppi_client_set_reported(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.active_set.reported;
}

extern "C" void sloppi_client_online_ended(void) {
    Client().auto_sessions_ended++; /* TickAutoTest */
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    c.online_base_id.clear();
    if (c.state == SLOPPI_CLI_IN_MATCH) {
        // A pending match nobody finished stays pending on the server (it times out there).
        c.state = SLOPPI_CLI_ONLINE;
        c.status_text = "Left the match.";
    }
    c.match.active = false;
    c.last_match_was_sloppi = false;
}

extern "C" int port_netplay_scene_get_battle_fkind(int player); /* mnnetplay.c */

extern "C" void sloppi_client_on_match_start(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.last_match_was_sloppi && c.match.active) c.MatchBeginsLocked();
}

extern "C" void sloppi_client_on_match_end(int reason, uint32_t final_tick, uint32_t final_full_hash,
                                           int player_count, const int32_t *stocks, const int32_t *damage, uint32_t desyncs) {
    // Every match that the player was in stays on this PC, whatever the uploads setting says. Only the two uploads at the end of this function
    // send anything, each with the permission that this match began with. Nothing looks for files of earlier matches.
    const std::filesystem::path kept = netplay::telemetry::WriteReplay(sloppi_client_folder() / "replays");
    auto &c = Client();
    std::string mid;
    int slot = 0;
    bool was_sloppi = false;
    bool room_game = false;
    sloppi::Consent::Permission replay_allowed, debug_allowed;
    int64_t log_from = -1;
    std::string mode, token; /* all of the session this match belongs to */
    {
        std::lock_guard<std::mutex> lk(c.mu);
        was_sloppi = c.last_match_was_sloppi && c.match.active;
        if (was_sloppi) {
            mid = c.match.match_id;
            slot = c.match.slot;
            replay_allowed = c.MatchAllowsLocked(sloppi::kReplays);
            debug_allowed = c.MatchAllowsLocked(sloppi::kDebug);
            log_from = c.log_from;
            room_game = c.match.slot_key != 0;
            token = c.access_token;
            // Quick Play lobby games launch like room games but are stored as Ranked/Unranked rows.
            mode = room_game && !IsQuickPlay(c.match.mode) ? "room" : c.match.mode;
            if (room_game && desyncs) reason = 2;
            c.match.active = false;
            c.last_match_was_sloppi = false;
            c.state = SLOPPI_CLI_ONLINE;
            c.status_text = (reason == 0) ? "Match complete! Result submitted."
                                          : (reason == 1 ? kOpponentDisconnected : "Match ended (desync).");
            if (room_game) {
                ++c.room_games;
                if (c.room.view.state == NP_LOBBY_STARTING) {
                    c.room.view.state = NP_LOBBY_POST_MATCH;
                    if (reason != 1) c.status_text = "Waiting for room results...";
                } else if (reason != 1) {
                    c.status_text = c.room.id.empty() ? "Room closed." : "A player left.";
                }
            } else if (c.active_set.status == "playing" && c.active_set.friendly) {
                // A direct friendly has no bracket update to wait for.
                c.active_set.status = "in_progress";
                port_log("SSB64 Sloppi: friendly %d done\n", ++c.active_set.friendlies_done);
            } else if (c.active_set.status == "playing") {
                c.active_set.status = "verifying";
                c.status_text = "Waiting for set result...";
            }
        }
    }
    if (!was_sloppi || mid.empty()) return;

    const int stocks_p1 = stocks[0], stocks_p2 = stocks[1];
    int winner_slot = -1;
    std::string end_reason = "time";
    if (reason == 1) {
        winner_slot = slot;
        end_reason = "disconnect";
    } else if (reason == 2) {
        winner_slot = -1;
        end_reason = "desync";
    } else {
        // Most stocks wins. At time, lower damage breaks ties. A tied lead is a draw.
        int best = 0, survivors = stocks[0] > 0;
        bool tied = false;
        for (int i = 1; i < player_count; ++i) {
            survivors += stocks[i] > 0;
            if (stocks[i] > stocks[best] || (stocks[i] == stocks[best] && damage[i] < damage[best])) {
                best = i;
                tied = false;
            } else if (stocks[i] == stocks[best] && damage[i] == damage[best]) {
                tied = true;
            }
        }
        if (!tied) winner_slot = best;
        end_reason = survivors <= 1 ? "stocks" : "time";
    }

    Command cmd{ CmdKind::SubmitResult };
    cmd.a = mid;
    cmd.b = end_reason;
    cmd.i1 = winner_slot;
    cmd.i2 = ((stocks_p1 & 0xFF) << 8) | (stocks_p2 & 0xFF);
    cmd.u1 = final_tick;
    cmd.u2 = final_full_hash;
    cmd.netcode = netplay::telemetry::Report(mode, desyncs, final_tick, final_full_hash);
    if (room_game) cmd.stocks.assign(stocks, stocks + player_count);
    cmd.token = token;
    cmd.fkind = port_netplay_scene_get_battle_fkind(slot);
    c.Enqueue(std::move(cmd));

    /* Refresh leaderboard after match */
    sloppi_client_fetch_leaderboard("unranked");

    if (replay_allowed.permit) {
        Command up{CmdKind::UploadFile, "replay", "", mid};
        up.file = kept;
        up.token = token;
        up.allowed = replay_allowed;
        if (!up.file.empty()) c.Enqueue(std::move(up));
    }
    if (debug_allowed.permit && (desyncs || reason == 2)) {
        Command up{CmdKind::UploadFile, "logtail", "", mid};
        up.token = token;
        up.allowed = debug_allowed;
        up.logtail = netplay::telemetry::LogTail(c.PrivateValues(), log_from);
        if (!up.logtail.empty()) c.Enqueue(std::move(up));
    }
}

/* ------------------------------------------------------------------------------------------------------------------
 * spectating (sloppi_client.h).
 * ------------------------------------------------------------------------------------------------------------------ */
extern "C" int sloppi_client_presence_match_id(int idx, char *out, int cap) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (idx < 0 || idx >= (int)c.presence.size()) return 0;
    const PresenceEntry &e = c.presence[(size_t)idx];
    if (e.state != SLOPPI_PRESENCE_PLAYING || e.match_id.empty()) return 0;
    if (out && cap > 0) snprintf(out, (size_t)cap, "%s", e.match_id.c_str());
    return 1;
}

extern "C" void sloppi_client_spectate_request(const char *match_id) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (!match_id || !*match_id || c.spec.launched || c.state != SLOPPI_CLI_ONLINE || c.PlayingLocked()) return;
    c.spec = SpectateView{};
    c.spec.match_id = match_id;
    c.spec.phase = SLOPPI_SPECTATE_JOINING;
    c.status_text = "Joining the match...";
    c.SendLocked(json{ { "type", "spectate_request" }, { "match_id", c.spec.match_id } });
    port_log("SSB64 Sloppi: spectate_request match=%s\n", match_id);
}

extern "C" int sloppi_client_playing(void) {
    return Client().Playing() ? 1 : 0;
}

extern "C" void sloppi_client_spectate_leave(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.spec.phase == SLOPPI_SPECTATE_NONE) return;
    if (c.spec.launched) {
        c.spec.abort = true; /* the battle ends on its next input fetch, then spectate_finished */
        return;
    }
    c.SendLocked(json{ { "type", "spectate_leave" } });
    c.spec = SpectateView{};
    c.status_text = "Stopped watching.";
}

extern "C" int sloppi_client_spectate_state(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    return c.spec.phase;
}

extern "C" int sloppi_client_spectate_begin_game(int game) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    c.spectate_upload_id.clear();
    if (game <= 0) {
        if (!c.match.active || !c.match.match_launched || c.match.match_id.empty()) return 0;
        c.spectate_upload_id = c.match.match_id;
        return 1;
    }
    if (c.online_base_id.empty()) return 0;
    c.spectate_upload_id = c.online_base_id + ".g" + std::to_string(game + 1);
    c.SendLocked(json{ { "type", "spectate_next" }, { "match_id", c.online_base_id }, { "game", game + 1 } });
    return 1;
}

extern "C" void sloppi_client_spectate_end_game(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.spectate_upload_id.find(".g") != std::string::npos) {
        c.SendLocked(json{ { "type", "spectate_game_end" }, { "match_id", c.spectate_upload_id } });
    }
    c.spectate_upload_id.clear();
}

extern "C" int sloppi_client_spectate_catchup(uint32_t tick) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    const SpectateView &s = c.spec;
    if (!s.launched || !s.rolling || s.abort || tick >= s.have) return 0;
    const uint32_t behind = s.have - tick;
    /* Behind the delay by more than half a second: up to 8x speed until back at the delay (or at the end). */
    const uint32_t target = s.ended ? 0 : s.delay_ticks;
    if (behind <= target + 30) return 0;
    return (int)std::min<uint32_t>(7, behind - target);
}

extern "C" int sloppi_client_spectate_peek(uint32_t tick, uint32_t *out, int players) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    const SpectateView &s = c.spec;
    if (!s.launched || s.abort || players != s.players || tick >= s.have) return 0;
    std::memcpy(out, s.ticks.data() + size_t(tick) * size_t(players), sizeof(uint32_t) * size_t(players));
    return 1;
}

extern "C" void sloppi_client_spectate_upload(uint32_t from_tick, const uint8_t *data, uint32_t len,
                                              const char *settings_hash) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.spectate_upload_id.empty() || !data || !len) return;
    json j{ { "type", "spectate_data" }, { "match_id", c.spectate_upload_id }, { "from_tick", from_tick },
            { "inputs", Base64Encode(data, len) } };
    if (settings_hash && *settings_hash) j["settings_hash"] = settings_hash;
    c.SendLocked(j);
}

extern "C" int sloppi_client_spectate_inputs(uint32_t tick, uint32_t *out, int players) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    SpectateView &s = c.spec;
    if (!s.launched || s.abort || players != s.players) return -1;
    if (!s.rolling) {
        /* Play delay_ms behind the uploads (the first time), half that after running dry, to hide jitter. */
        const uint32_t ahead = s.started ? s.delay_ticks / 2 : s.delay_ticks;
        if (!s.ended && s.have < tick + ahead) return 0;
        s.rolling = s.started = true;
        s.phase = SLOPPI_SPECTATE_WATCHING;
        c.status_text = "Watching.";
    }
    if (tick < s.have) {
        std::memcpy(out, s.ticks.data() + size_t(tick) * size_t(players), sizeof(uint32_t) * size_t(players));
        return 1;
    }
    if (s.ended) return -1;
    s.rolling = false;
    s.phase = SLOPPI_SPECTATE_BUFFERING;
    return 0;
}

extern "C" void sloppi_client_spectate_finished(void) {
    auto &c = Client();
    std::lock_guard<std::mutex> lk(c.mu);
    if (c.spec.phase == SLOPPI_SPECTATE_NONE) return;
    port_log("SSB64 Sloppi: spectating ended match=%s ticks=%u reason=%s\n", c.spec.match_id.c_str(), c.spec.have,
             c.spec.end_reason.empty() ? "left" : c.spec.end_reason.c_str());
    if (!c.spec.ended) c.SendLocked(json{ { "type", "spectate_leave" } });
    c.spec = SpectateView{};
    c.status_text = "Done watching.";
}
