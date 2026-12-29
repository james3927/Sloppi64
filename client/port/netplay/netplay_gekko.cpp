/**
 * netplay_gekko.cpp - GekkoNet 2-4 player sessions for LAN lobbies and the two-player bootstrap.
 *
 * Start-up (port_netplay_bootstrap, from port.cpp after the Remix toggles are built), when SSB64_NETPLAY_GEKKO is set:
 *   host: SSB64_NETPLAY_GEKKO=host, binds SSB64_NETPLAY_PORT (default 7000), waits for a HELLO, sends the match CONFIG
 *         (Dream Land, 4 stock, 8 min, items off, both fighters, seed, input delay, the sim-relevant CVars and every
 *         Remix toggle), waits for the ACK.
 *   join: SSB64_NETPLAY_GEKKO=join, SSB64_NETPLAY_PEER=<host ip>[:port], binds SSB64_NETPLAY_PORT (default 7001).
 *   Each side picks its own fighter: SSB64_NETPLAY_FIGHTER=<fkind number> (default 0, Mario), SSB64_NETPLAY_COSTUME.
 * Both peers then boot straight into the match (decomp/src/sys/netgekko.c). At battle start a GekkoNet game session
 * runs on the same UDP ports; GekkoNet owns the input delay for both players.
 *
 * Rollback: SSB64_NETPLAY_ROLLBACK=R on the host (default 7, at most 8; 0 = delay-only lockstep, prediction window 0),
 * or port_netplay_set_rollback_frames() before the handshake; the CONFIG carries it to the joiner. With R > 0 the
 * session predicts up to R frames, saves every frame (the game snapshots into its own ring, netrollback.c) and
 * checks a 32-bit checksum of confirmed frames between the peers (desync detection).
 *
 * Test network conditions: SSB64_NETPLAY_SIM_LATENCY_MS (added to every packet this peer sends) and
 * SSB64_NETPLAY_SIM_LOSS_PCT (drops that share of them), SSB64_NETPLAY_SIM_JITTER_MS (up to this much more, so packets
 * also arrive out of order) and SSB64_NETPLAY_SIM_GAP=<tick>:<ms> (sends nothing for that long from that battle tick
 * on, once) wrap GekkoNet's UDP adapter; set them on both peers.
 *
 * GekkoNet: HeatXD/GekkoNet (BSD-2) 14cbd83, with its bundled asio (BSL-1.0). No RMG-K code in this file.
 *
 * RMG-K core: on a SRD_RMGK_CORE build with SSB64_NET_CORE=rmgk, a rollback match (R > 0) runs its
 * session through RMG-K's vendored rmgk_gekko instead (rmgk_core_shim.cpp), on the same adapter (Sloppi or direct
 * UDP, inside the test latency/loss wrapper). The build id carries the core choice, so the two cores never pair.
 * Without SRD_NETPLAY the session functions are stubs and the handshake refuses to run.
 */

#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>
#include <ctime>
#include <string>
#include <thread>
#include <vector>
#include <algorithm>
#include <cmath>

#include <libultraship/bridge/consolevariablebridge.h>

extern "C" {
#include <SDL2/SDL.h>
#include "port_log.h"
}

#ifdef REGION_REMIX
#include "remix/remix_toggles.h"
#include "enhancements/enhancements.h"
#endif

#ifdef SRD_NETPLAY
#include <gekkonet.h>
#endif

#include "netplay_lobby.h"
#include "log_peer.h"
#include "netplay_telemetry.h"
#include "match_start.h"
#include "build_id.h"
#include "sloppi_adapter.h"
#include "sloppi_client.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
typedef SOCKET NPSocket;
#define NP_BAD_SOCKET INVALID_SOCKET
#define np_close_socket closesocket
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>
typedef int NPSocket;
#define NP_BAD_SOCKET (-1)
#define np_close_socket close
#endif

#ifdef SRD_RMGK_CORE
/* rmgk_core_shim.cpp (srd_rmgk_core) */
extern "C" {
int port_netplay_core_is_rmgk(void);
int port_rmgk_core_session_start(int players, int local_player, const char *const *addresses, int delay,
                                 int prediction, void *adapter);
void port_rmgk_core_session_stop(void);
int port_rmgk_core_session_active(void);
int port_rmgk_core_stats(int *ping_ms, float *avg_ping_ms, float *jitter_ms, float *frames_ahead, int *rollbacks,
                         int *max_rollback, unsigned *desyncs, int *delay, int *stalls, long long *wait_ms);
}
#else
extern "C" int port_rmgk_core_session_active(void) { return 0; }
extern "C" int port_rmgk_core_begin_frame(uint32_t) { return 0; }
extern "C" void port_rmgk_core_end_frame(void) {}
extern "C" int port_rmgk_core_fetch_inputs(void *, int, int) { return 0; }
extern "C" int port_rmgk_core_visible_frame(void) { return 0; }
extern "C" int port_rmgk_core_remote_ready(int, int) { return 0; }
extern "C" void port_rmgk_core_set_gameplay(int) {}
extern "C" int port_rmgk_core_hold_submit(uint32_t) { return 0; }
extern "C" int port_rmgk_core_current_delay(void) { return 0; }
extern "C" void port_rmgk_core_new_game(void) {}
#endif

/* The player allows input delay 0 in gameplay (default 1, a setting for 0). CVar
 * gNetplay.AllowDelay0 (a menu toggle), or SSB64_NETPLAY_DELAY0=1 for tests. Only the RMG-K core uses it, in GO
 * at a ping of 20 ms or less. */
/* Runahead frames (0-2, default 1): this peer draws its own presses up to that many frames sooner, at most its
 * current delay. CVar gNetplay.Runahead, or SSB64_NETPLAY_RUNAHEAD for tests (0 turns it off). RMG-K core matches only.
 * Default 1: with late latch (on by default) it measures 22-29 ms pad -> Present at delay 2, steady, no
 * desyncs. */
extern "C" int port_netplay_runahead_setting(void) {
    const char *env = std::getenv("SSB64_NETPLAY_RUNAHEAD");
    const int r = (env != nullptr && env[0] != 0) ? std::atoi(env) : CVarGetInteger("gNetplay.Runahead", 1);
    return std::clamp(r, 0, 2);
}

extern "C" int port_netplay_allow_delay0(void) {
    const char *env = std::getenv("SSB64_NETPLAY_DELAY0");
    if (env != nullptr && env[0] != '\0') return env[0] != '0' ? 1 : 0;
    return CVarGetInteger("gNetplay.AllowDelay0", 0) != 0 ? 1 : 0;
}

extern "C" {
/* decomp/src/sys/netgekko.c */
uint32_t syNetGekkoBuildMetadata(uint8_t *out, uint32_t capacity, const uint8_t *fighters, const uint8_t *costumes,
                                 uint32_t player_count, uint32_t stocks, uint32_t minutes, uint32_t seed);
int32_t syNetGekkoAcceptMetadata(const uint8_t *bytes, uint32_t size, uint32_t player_count);
uint32_t syNetGekkoSpectateMetadata(uint8_t *out, uint32_t capacity);
uint32_t syNetGekkoSpectateBattleState(uint8_t *out, uint32_t capacity);
int32_t syNetGekkoSpectateApplyBattleState(const uint8_t *bytes, uint32_t size);
int32_t syNetGekkoSpectateCheckBattleState(const uint8_t *bytes, uint32_t size);
int32_t syNetGekkoIsFighterKnown(int32_t fkind, int32_t costume);
int32_t syNetGekkoMenuSyncActive(void);
uint32_t syNetInputGetTick(void);
#ifdef REGION_REMIX
int32_t syNetGekkoBoundsSelfTest(void);
#endif
int32_t syNetGekkoStartOnlineSession(int32_t ranked); /* online session */
int32_t syNetGekkoOnlineActive(void);
}

namespace {

constexpr uint32_t kMagic = 0x504E5253; /* "SRNP" */
constexpr uint8_t kVersion = 3; /* 2: CONFIG carries the rollback frames; 3: the build id carries the netcode core */
constexpr uint8_t kHello = 1, kConfig = 2, kAck = 3;
constexpr int kInputBytes = 4;

// Match the decomp controller/event ABI without pulling game headers into the port.
#ifndef MAXCONTROLLERS
constexpr int MAXCONTROLLERS = NETPLAY_MAX_PLAYERS;
#endif
static_assert(MAXCONTROLLERS == NETPLAY_MAX_PLAYERS);
const char *const kTapJumpCVars[MAXCONTROLLERS] = {
    "gEnhancements.TapJumpDisabled.P1", "gEnhancements.TapJumpDisabled.P2",
    "gEnhancements.TapJumpDisabled.P3", "gEnhancements.TapJumpDisabled.P4"
};
const char *const kSharedCVars[] = { "gEnhancements.CasualRules.AutoZCancel", "gEnhancements.NeutralSpawns",
                                     "gEnhancements.StageHazardsDisabled" };
constexpr int kSharedCVarCount = sizeof(kSharedCVars) / sizeof(kSharedCVars[0]);

bool sConfigured = false;
int sLocalPlayer = 0;
uint16_t sLocalPort = 0;
int sPlayerCount = 2;
std::string sAddresses[MAXCONTROLLERS]; // Indexed by actor handle, empty for the local player.
int sDelay = 2;
int sRollback = -1; /* -1 = not set: SSB64_NETPLAY_ROLLBACK or 7 (host) */
uint32_t sBuildId = 0;

#ifdef SRD_NETPLAY
GekkoSession *sSession = nullptr;
bool sStarted = false;
bool sDisconnected = false;
bool sUsingSloppiAdapter = false;
bool sRmgkSession = false; // this match runs on RMG-K's core (sSession stays null)
bool sSpectating = false;  // This battle replays a live match's uploaded inputs (no session, no local player)
int sSpectateLeaveHeld = 0; // frames the viewer has held B (one second leaves)
uint32_t sLastLoggedTick = 0;
int sWindow = -1;
static int sWindowCfg = 0;        // the configured rollback window (sWindow follows the live one, 0 before GO)
static bool sAutoDelayDone = false; // AutoDelayFromPing ran this session
uint32_t sLastTick = 0;
uint32_t sLastFullHash = 0;
#endif

/* Both ids come from the compile time of this file (build_id.h). */
constexpr char kStamp[] = __DATE__ " " __TIME__;
/* The same, for scripts: game/build.py works out the play id from it without starting the game. The volatile read keeps it in the program. */
const char *const volatile kStampForScripts = "SLOPPI64_STAMP=" __DATE__ " " __TIME__ ";";

/* The play id: peers must calculate the same fight. */
uint32_t BuildId(bool rmgk) {
    (void)*kStampForScripts;
    const uint32_t id = netplay::play_stamp_id(kStamp);
    return rmgk ? netplay::rmgk_build_id(id) : id;
}

/* Whether this executable plays that build's matches again. Either core's id: the netcode is not part of the
 * simulation. */
bool PlaysBuild(uint32_t id) { return id == BuildId(false) || id == BuildId(true); }

uint32_t BuildId() {
#ifdef SRD_RMGK_CORE
    return BuildId(port_netplay_core_is_rmgk() != 0);
#else
    return BuildId(false);
#endif
}

int EnvInt(const char *name, int fallback) {
    const char *v = std::getenv(name);
    return (v != nullptr && *v != '\0') ? std::atoi(v) : fallback;
}

struct Writer {
    std::vector<uint8_t> b;
    void u8(uint8_t v) { b.push_back(v); }
    void u16(uint16_t v) { u8((uint8_t)(v >> 8)); u8((uint8_t)v); }
    void u32(uint32_t v) { u16((uint16_t)(v >> 16)); u16((uint16_t)v); }
    void u64(uint64_t v) { u32((uint32_t)(v >> 32)); u32((uint32_t)v); }
    void bytes(const uint8_t *p, size_t n) { b.insert(b.end(), p, p + n); }
};

struct Reader {
    const uint8_t *p; size_t n; size_t at = 0; bool ok = true;
    uint8_t u8() { if (at + 1 > n) { ok = false; return 0; } return p[at++]; }
    uint16_t u16() { uint16_t hi = u8(); return (uint16_t)((hi << 8) | u8()); }
    uint32_t u32() { uint32_t hi = u16(); return (hi << 16) | u16(); }
    uint64_t u64() { uint64_t hi = u32(); return (hi << 32) | u32(); }
    const uint8_t *bytes(size_t k) { if (at + k > n) { ok = false; return nullptr; } const uint8_t *r = p + at; at += k; return r; }
};

void Header(Writer &w, uint8_t type) {
    w.u32(kMagic); w.u8(type); w.u8(kVersion); w.u32(sBuildId);
}

/* Returns the packet type, 0 when it is not ours; sets *build_ok when the build id matches. */
uint8_t ReadHeader(Reader &r, bool *build_ok) {
    if (r.u32() != kMagic) return 0;
    const uint8_t type = r.u8();
    if (r.u8() != kVersion) return 0;
    *build_ok = (r.u32() == sBuildId);
    return r.ok ? type : 0;
}

bool ParseAddr(const std::string &text, uint16_t default_port, sockaddr_in *out, std::string *normalised) {
    std::string host = text;
    uint16_t port = default_port;
    const size_t colon = text.rfind(':');
    if (colon != std::string::npos) {
        host = text.substr(0, colon);
        port = (uint16_t)std::atoi(text.c_str() + colon + 1);
    }
    std::memset(out, 0, sizeof(*out));
    out->sin_family = AF_INET;
    out->sin_port = htons(port);
    if (inet_pton(AF_INET, host.c_str(), &out->sin_addr) != 1) return false;
    *normalised = host + ":" + std::to_string(port);
    return true;
}

std::string AddrString(const sockaddr_in &a) {
    char ip[INET_ADDRSTRLEN] = {};
    inet_ntop(AF_INET, &a.sin_addr, ip, sizeof(ip));
    return std::string(ip) + ":" + std::to_string(ntohs(a.sin_port));
}

NPSocket OpenSocket(uint16_t port) {
    NPSocket s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (s == NP_BAD_SOCKET) return s;
    sockaddr_in a = {};
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_ANY);
    a.sin_port = htons(port);
    if (bind(s, (sockaddr *)&a, sizeof(a)) != 0) {
        np_close_socket(s);
        return NP_BAD_SOCKET;
    }
    return s;
}

int sHandshakeErrors = 0, sHandshakeLastError = 0, sHandshakePackets = 0;

/* Waits up to timeout_ms for one datagram; returns its length, 0 on timeout. */
int Receive(NPSocket s, uint8_t *buf, int cap, sockaddr_in *from, int timeout_ms) {
    fd_set set;
    FD_ZERO(&set);
    FD_SET(s, &set);
    timeval tv = { timeout_ms / 1000, (timeout_ms % 1000) * 1000 };
    if (select((int)s + 1, &set, nullptr, nullptr, &tv) <= 0) return 0;
    socklen_t len = sizeof(*from);
    const int n = recvfrom(s, (char *)buf, cap, 0, (sockaddr *)from, &len);
    if (n > 0) {
        sHandshakePackets++;
    } else {
        sHandshakeErrors++;
#ifdef _WIN32
        sHandshakeLastError = WSAGetLastError();
#else
        sHandshakeLastError = errno;
#endif
    }
    return (n > 0) ? n : 0;
}

void Send(NPSocket s, const std::vector<uint8_t> &b, const sockaddr_in &to) {
    sendto(s, (const char *)b.data(), (int)b.size(), 0, (const sockaddr *)&to, sizeof(to));
}

NetplayPick ReadLocalChoice() {
    NetplayPick c{};
    c.fkind = (uint8_t)EnvInt("SSB64_NETPLAY_FIGHTER", 0);
    c.costume = (uint8_t)EnvInt("SSB64_NETPLAY_COSTUME", 0);
    c.tap_jump_disabled = (uint8_t)(CVarGetInteger(kTapJumpCVars[0], 0) != 0);
    return c;
}

/* CONFIG body: delay, rollback, metadata, one tap-jump flag per player, shared CVars and Remix toggles. */
std::vector<uint8_t> BuildConfig(const NetplayPick *picks, int player_count, int stocks, int minutes, uint32_t seed,
                                 const std::vector<uint8_t> &settings = netplay::shared_settings()) {
    uint8_t fighters[MAXCONTROLLERS] = {}, costumes[MAXCONTROLLERS] = {};
    for (int i = 0; i < player_count; ++i) fighters[i] = picks[i].fkind;
    if (!netplay::match_costumes(picks, player_count, costumes)) return {};
    uint8_t metadata[256];
    const uint32_t metadata_len = syNetGekkoBuildMetadata(metadata, sizeof(metadata), fighters, costumes,
                                                         player_count, stocks, minutes, seed);
    if (!metadata_len) return {};
    Writer w;
    Header(w, kConfig);
    w.u8((uint8_t)sDelay);
    w.u8((uint8_t)sRollback);
    w.u16((uint16_t)metadata_len);
    w.bytes(metadata, metadata_len);
    for (int i = 0; i < player_count; ++i) w.u8(picks[i].tap_jump_disabled);
    w.bytes(settings.data(), settings.size());
    return w.b;
}

/* This run's Remix toggle overrides from before a match, which replaces them. Tap jump and the shared settings are not
 * here: a match holds its own values for those (port_enhancement_set_match_rule) and never writes the player's. */
struct SavedCVars {
    bool saved = false;
    std::vector<std::pair<bool, int>> toggles; /* set, value */
};

SavedCVars LocalCVars() {
    SavedCVars kept;
    kept.saved = true;
#ifdef REGION_REMIX
    for (const auto &t : remix_toggles::All()) {
        int value = 0;
        const bool set = remix_toggle_get_runtime(t.entryAddr, &value) != 0;
        kept.toggles.push_back({ set, value });
    }
#endif
    return kept;
}

void PutLocalCVars(const SavedCVars &kept) {
#ifdef REGION_REMIX
    const auto &all = remix_toggles::All();
    for (size_t i = 0; i < all.size() && i < kept.toggles.size(); i++) {
        if (kept.toggles[i].first) remix_toggle_set_runtime(all[i].entryAddr, kept.toggles[i].second);
        else remix_toggle_clear_runtime(all[i].entryAddr);
    }
#else
    (void)kept;
#endif
}

/* The rules as they are in force here, or (`standard`) with the shared settings at their standard values. */
std::vector<uint8_t> SharedSettings(bool standard = false) {
    Writer w;
    w.u8((uint8_t)kSharedCVarCount);
    for (int i = 0; i < kSharedCVarCount; i++) w.u8(standard ? 0 : (uint8_t)port_enhancement_rule(kSharedCVars[i]));
#ifdef REGION_REMIX
    const auto &toggles = remix_toggles::All();
    w.u16((uint16_t)toggles.size());
    for (const auto &t : toggles) w.u16((uint16_t)(int16_t)remix_toggle_get(t.entryAddr));
    w.u64(remix_toggles_hash());
#else
    w.u16(0);
    w.u64(0);
#endif
    return w.b;
}

/* Applies a CONFIG on either peer (the host applies its own). */
bool ApplyConfig(const uint8_t *p, size_t n, int player_count) {
    if (player_count < 2 || player_count > MAXCONTROLLERS) return false;
    Reader r{ p, n };
    bool build_ok = false;
    if (ReadHeader(r, &build_ok) != kConfig || !build_ok) return false;
    sDelay = r.u8();
    const int rollback = r.u8();
    const uint16_t metadata_len = r.u16();
    const uint8_t *metadata = r.bytes(metadata_len);
    uint8_t tap[MAXCONTROLLERS] = {};
    for (int i = 0; i < player_count; ++i) {
        tap[i] = r.u8();
        if (tap[i] > 1) return false;
    }
    const uint8_t shared_count = r.u8();
    uint8_t shared[8] = {};
    for (int i = 0; i < shared_count; i++) {
        const uint8_t v = r.u8();
        if (i < 8) shared[i] = v;
    }
    const uint16_t toggle_count = r.u16();
    if (!r.ok || r.n - r.at != 2u * toggle_count + 8u) return false;
    std::vector<int16_t> toggles(toggle_count);
    for (auto &v : toggles) v = (int16_t)r.u16();
    const uint64_t toggles_hash = r.u64();
    if (!r.ok || r.at != n || !metadata || shared_count != kSharedCVarCount || sDelay > 8 || rollback > 8) return false;
    sRollback = rollback;

    if (syNetGekkoAcceptMetadata(metadata, metadata_len, player_count) == 0) {
        port_log("SSB64 Netplay: the match config is invalid\n");
        return false;
    }
    /* These are the match's rules (played or watched), not this player's saved settings: RestoreLocalCVars drops them. */
    for (int i = 0; i < player_count; ++i) port_enhancement_set_match_rule(kTapJumpCVars[i], tap[i]);
    for (int i = 0; i < kSharedCVarCount; i++) port_enhancement_set_match_rule(kSharedCVars[i], shared[i]);
    char jumps[64] = "";
    for (int i = 0, at = 0; i < player_count; ++i)
        at += std::snprintf(jumps + at, sizeof(jumps) - at, " P%d %s", i + 1, tap[i] ? "off" : "on");
    port_log("SSB64 Netplay: tap jump in this match:%s\n", jumps);
#ifdef REGION_REMIX
    const auto &all = remix_toggles::All();
    if (all.size() != toggle_count) {
        port_log("SSB64 Netplay: toggle count differs (%zu here, %u from host)\n", all.size(), (unsigned)toggle_count);
        return false;
    }
    for (size_t i = 0; i < all.size(); i++) remix_toggle_set_runtime(all[i].entryAddr, toggles[i]);
    remix_toggles_hold(1); /* the menu's "toggle all" and profile buttons now change only the player's own values */
    const uint64_t mine = remix_toggles_hash();
    port_log("SSB64 Netplay: Remix toggles hash %016llx (host %016llx) %s\n", (unsigned long long)mine,
             (unsigned long long)toggles_hash, (mine == toggles_hash) ? "match" : "MISMATCH");
    if (mine != toggles_hash) return false;
#else
    (void)toggles_hash;
#endif
    return true;
}

/* A match to play again (a live stream, a saved replay): whether its start state belongs to its CONFIG, checked before
 * any of it is applied. */
bool WatchedStartIsSound(const uint8_t *cfg, size_t n, int player_count, const uint8_t *state, size_t state_len) {
    Reader r{ cfg, n };
    bool build_ok = false;
    if (ReadHeader(r, &build_ok) != kConfig) return false;
    r.u16(); /* delay, rollback */
    const uint16_t metadata_len = r.u16();
    const uint8_t *metadata = r.bytes(metadata_len);
    return r.ok && syNetGekkoAcceptMetadata(metadata, metadata_len, (uint32_t)player_count) != 0 &&
           syNetGekkoSpectateCheckBattleState(state, (uint32_t)state_len) != 0;
}

/* A CONFIG to play a match again (a live stream, a saved replay), from either core. Rollback stays off. */
bool ApplyWatchedConfig(const uint8_t *p, size_t n, int player_count) {
    Reader r{ p, n };
    r.u32(); /* magic, type and version: ApplyConfig checks them */
    r.u16();
    const uint32_t build = r.u32(), mine = sBuildId;
    if (!r.ok || !PlaysBuild(build)) return false;
    sBuildId = build; /* the id ApplyConfig expects */
    const bool ok = ApplyConfig(p, n, player_count);
    sBuildId = mine;
    return ok;
}

bool RunHost(NPSocket s, int timeout_s) {
    uint8_t buf[2048];
    sockaddr_in peer = {};
    std::vector<uint8_t> config;
    NetplayPick picks[2] = { ReadLocalChoice(), {} };
    const time_t deadline = time(nullptr) + timeout_s;
    port_log("SSB64 Netplay: hosting on UDP %u, waiting for the other player (up to %d s)\n", sLocalPort, timeout_s);

    time_t flushed = 0;
    while (time(nullptr) < deadline) {
        // The window exists already. Windows makes other processes' window creation wait on windows that stop
        // answering messages: a blocked handshake froze a second local instance at start-up for two minutes.
        SDL_PumpEvents();
        if (time(nullptr) != flushed) { // the game loop is not running yet: show progress and flush the log
            flushed = time(nullptr);
            port_log("SSB64 Netplay: handshake waiting: %d packets, %d receive errors (last %d)\n", sHandshakePackets,
                     sHandshakeErrors, sHandshakeLastError);
            port_log_flush();
        }
        sockaddr_in from = {};
        const int n = Receive(s, buf, sizeof(buf), &from, 200);
        if (n <= 0) {
            if (!config.empty()) Send(s, config, peer);
            continue;
        }
        Reader r{ buf, (size_t)n };
        bool build_ok = false;
        const uint8_t type = ReadHeader(r, &build_ok);
        if (type == kHello) {
            if (!build_ok) {
                port_log("SSB64 Netplay: %s runs a different build; both players need the same exe\n",
                         LogPeer(AddrString(from)).c_str());
                continue;
            }
            if (config.empty()) {
                picks[1] = { r.u8(), r.u8(), r.u8(), 0 };
                if (!r.ok) continue;
                if (!syNetGekkoIsFighterKnown(picks[1].fkind, picks[1].costume)) {
                    port_log("SSB64 Netplay: %s sent fighter %u costume %u, which this game does not have; ignored\n",
                             LogPeer(AddrString(from)).c_str(), picks[1].fkind, picks[1].costume);
                    continue;
                }
                const uint32_t seed = (uint32_t)time(nullptr) ^ ((uint32_t)picks[0].fkind << 8) ^ picks[1].fkind;
                config = BuildConfig(picks, 2, 4, 0, seed);
                if (config.empty()) return false;
                peer = from;
                sAddresses[1] = AddrString(from);
                port_log("SSB64 Netplay: %s joined (fighter %u); sending the match config\n",
                         LogPeer(sAddresses[1]).c_str(), picks[1].fkind);
            }
            Send(s, config, peer);
        } else if (type == kAck && !config.empty() && from.sin_addr.s_addr == peer.sin_addr.s_addr &&
                   from.sin_port == peer.sin_port) {
            return ApplyConfig(config.data(), config.size(), 2);
        }
    }
    port_log("SSB64 Netplay: nobody joined in time\n");
    return false;
}

bool RunJoin(NPSocket s, const sockaddr_in &host_addr, int timeout_s) {
    uint8_t buf[2048];
    const NetplayPick me = ReadLocalChoice();
    Writer hello;
    Header(hello, kHello);
    hello.u8(me.fkind);
    hello.u8(me.costume);
    hello.u8(me.tap_jump_disabled);
    Writer ack;
    Header(ack, kAck);
    const time_t deadline = time(nullptr) + timeout_s;
    port_log("SSB64 Netplay: joining %s from UDP %u (up to %d s)\n", LogPeer(sAddresses[0]).c_str(), sLocalPort,
             timeout_s);

    time_t flushed = 0;
    while (time(nullptr) < deadline) {
        // The window exists already. Windows makes other processes' window creation wait on windows that stop
        // answering messages: a blocked handshake froze a second local instance at start-up for two minutes.
        SDL_PumpEvents();
        if (time(nullptr) != flushed) { // the game loop is not running yet: show progress and flush the log
            flushed = time(nullptr);
            port_log("SSB64 Netplay: handshake waiting: %d packets, %d receive errors (last %d)\n", sHandshakePackets,
                     sHandshakeErrors, sHandshakeLastError);
            port_log_flush();
        }
        Send(s, hello.b, host_addr);
        sockaddr_in from = {};
        const int n = Receive(s, buf, sizeof(buf), &from, 200);
        if (n <= 0) continue;
        Reader r{ buf, (size_t)n };
        bool build_ok = false;
        const uint8_t type = ReadHeader(r, &build_ok);
        if (type != kConfig) continue;
        if (!build_ok) {
            port_log("SSB64 Netplay: the host runs a different build; both players need the same exe\n");
            return false;
        }
        if (!ApplyConfig(buf, (size_t)n, 2)) return false;
        for (int i = 0; i < 10; i++) {
            Send(s, ack.b, host_addr);
#ifdef _WIN32
            Sleep(20);
#else
            usleep(20000);
#endif
        }
        return true;
    }
    port_log("SSB64 Netplay: the host did not answer in time\n");
    return false;
}

} // namespace

extern "C" int port_netplay_is_configured(void) {
    return sConfigured ? 1 : 0;
}

extern "C" int port_netplay_local_player(void) {
    return sLocalPlayer;
}

/** Rollback frames for the next handshake (host) / match: 0 = delay-only, 1..8 = prediction window. */
extern "C" void port_netplay_set_rollback_frames(int r) {
    sRollback = (r < 0) ? 0 : (r > 8 ? 8 : r);
}

/** The match's rollback frames (the host's choice, from the CONFIG); 0 = delay-only. */
extern "C" int port_netplay_rollback_frames(void) {
    return (sConfigured && sRollback > 0) ? sRollback : 0;
}

/** Runs the start-up handshake when SSB64_NETPLAY_GEKKO=host|join. Returns 1 when a match is configured. */
#if defined(SRD_NETPLAY) && defined(SRD_RMGK_CORE)
void port_netplay_add_wait_overlay(void); /* netplay_wait_overlay.cpp */
#endif

extern "C" int port_netplay_bootstrap(void) {
#if defined(SRD_NETPLAY) && defined(SRD_RMGK_CORE)
    port_netplay_add_wait_overlay();
#endif
#ifdef REGION_REMIX
    const char *selftest = std::getenv("SSB64_NETPLAY_BOUNDS_SELFTEST");
    if (selftest != nullptr && std::strcmp(selftest, "1") == 0) {
        const int32_t failures = syNetGekkoBoundsSelfTest();
        port_log_flush();
        port_exit_process(failures == 0 ? 0 : 7);
    }
#endif
    port_log("SSB64 Netplay: build id stamp=%08x rmgk=%08x exact=%08x\n", BuildId(false), BuildId(true),
             netplay::exact_stamp_id(kStamp)); /* per release */
#ifdef SLOPPI_PLAY_ID
#define NP_TEXT_OF(x) #x
#define NP_TEXT(x) NP_TEXT_OF(x)
    /* In the log, and in the finished program as a text: so that nobody gives out a Linux build with another build's id
     * without noticing it. */
    port_log("SSB64 Netplay: play id of another build: %s\n", "SLOPPI64_PLAY_ID=" NP_TEXT(SLOPPI_PLAY_ID) ";");
#endif
    const char *mode = std::getenv("SSB64_NETPLAY_GEKKO");
    if (mode == nullptr || *mode == '\0') return 0;
#ifndef SRD_NETPLAY
    port_log("SSB64 Netplay: this build has no netplay (SRD_NETPLAY off)\n");
    return 0;
#else
    const bool host = (std::strcmp(mode, "host") == 0);
    if (!host && std::strcmp(mode, "join") != 0) {
        port_log("SSB64 Netplay: SSB64_NETPLAY_GEKKO must be host or join\n");
        return 0;
    }
    sBuildId = BuildId();
    sPlayerCount = 2;
    sLocalPlayer = host ? 0 : 1;
    sLocalPort = (uint16_t)EnvInt("SSB64_NETPLAY_PORT", host ? 7000 : 7001);
    sDelay = EnvInt("SSB64_NETPLAY_DELAY", 2);
    if (sDelay < 0) sDelay = 0;
    if (sDelay > 8) sDelay = 8;
    if (host && sRollback < 0) port_netplay_set_rollback_frames(EnvInt("SSB64_NETPLAY_ROLLBACK", 7));
    const int timeout_s = EnvInt("SSB64_NETPLAY_TIMEOUT", 600);

#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return 0;
#endif
    sockaddr_in host_addr = {};
    if (!host) {
        const char *peer = std::getenv("SSB64_NETPLAY_PEER");
        if (peer == nullptr || !ParseAddr(peer, 7000, &host_addr, &sAddresses[0])) {
            port_log("SSB64 Netplay: set SSB64_NETPLAY_PEER=<host ip>[:port]\n");
            return 0;
        }
    }
    NPSocket s = OpenSocket(sLocalPort);
    if (s == NP_BAD_SOCKET) {
        port_log("SSB64 Netplay: cannot bind UDP port %u\n", sLocalPort);
        return 0;
    }
    const bool ok = host ? RunHost(s, timeout_s) : RunJoin(s, host_addr, timeout_s);
    np_close_socket(s);
    sConfigured = ok;
    port_log("SSB64 Netplay: handshake %s (%s, local player %d, peer %s, delay %d, rollback %d)\n", ok ? "done" : "FAILED",
             host ? "host" : "join", sLocalPlayer + 1, LogPeer(sAddresses[1 - sLocalPlayer]).c_str(), sDelay,
             ok ? sRollback : -1);
    return ok ? 1 : 0;
#endif
}

#ifdef SRD_NETPLAY

namespace {
void GekkoLog(GekkoLogLevel level, const char *message) {
    port_log("SSB64 Netplay: gekko[%d] %s\n", (int)level, message);
}

/* Simulated network conditions: a wrapper around GekkoNet's default UDP adapter that holds each outgoing packet for
 * SSB64_NETPLAY_SIM_LATENCY_MS and drops SSB64_NETPLAY_SIM_LOSS_PCT percent of them. Held packets go out from the
 * next send or receive call (GekkoNet polls receive at least once per frame), so the added delay has frame-sized
 * granularity on top of the set value. */
struct SimPacket {
    uint64_t due_us;
    std::string addr;
    std::vector<char> data;
};
GekkoNetAdapter sSimAdapter;
GekkoNetAdapter *sRealAdapter = nullptr;
std::vector<SimPacket> sSimQueue;
int sSimLatencyMs = 0, sSimLossPct = 0, sSimJitterMs = 0;
uint32_t sSimGapTick = 0, sSimGapMs = 0;
uint64_t sSimGapUntil = 0;
uint32_t sSimRng = 0x9E3779B9u;
uint64_t sSimSent = 0, sSimDropped = 0;

uint64_t NowUs() {
    return (uint64_t)std::chrono::duration_cast<std::chrono::microseconds>(
               std::chrono::steady_clock::now().time_since_epoch()).count();
}

void SimFlush() {
    const uint64_t now = NowUs();
    size_t kept = 0;
    for (size_t i = 0; i < sSimQueue.size(); i++) {
        SimPacket &p = sSimQueue[i];
        if (p.due_us <= now) {
            GekkoNetAddress a = { (void *)p.addr.data(), (unsigned int)p.addr.size() };
            sRealAdapter->send_data(&a, p.data.data(), (int)p.data.size());
        } else {
            if (kept != i) sSimQueue[kept] = std::move(p);
            kept++;
        }
    }
    sSimQueue.resize(kept);
}

void SimSend(GekkoNetAddress *addr, const char *data, int length) {
    sSimSent++;
    if (sSimGapMs > 0 && !syNetGekkoMenuSyncActive() && syNetInputGetTick() >= sSimGapTick) {
        port_log("SSB64 Netplay: simulated gap of %u ms at tick %u\n", sSimGapMs, syNetInputGetTick());
        sSimGapUntil = NowUs() + (uint64_t)sSimGapMs * 1000u;
        sSimGapMs = 0;
    }
    if (NowUs() < sSimGapUntil) {
        sSimDropped++;
        return;
    }
    sSimRng = sSimRng * 1664525u + 1013904223u;
    if (sSimLossPct > 0 && (int)((sSimRng >> 8) % 100) < sSimLossPct) {
        sSimDropped++;
        SimFlush();
        return;
    }
    SimPacket p;
    p.due_us = NowUs() + ((uint64_t)sSimLatencyMs + (sSimRng >> 4) % (uint32_t)(sSimJitterMs + 1)) * 1000u;
    p.addr.assign((const char *)addr->data, addr->size);
    p.data.assign(data, data + length);
    sSimQueue.push_back(std::move(p));
    SimFlush();
}

GekkoNetResult **SimReceive(int *length) {
    SimFlush();
    return sRealAdapter->receive_data(length);
}

GekkoNetAdapter *MakeAdapter(GekkoNetAdapter *real) {
    sSimLatencyMs = std::max(0, EnvInt("SSB64_NETPLAY_SIM_LATENCY_MS", 0));
    sSimLossPct = EnvInt("SSB64_NETPLAY_SIM_LOSS_PCT", 0);
    sSimJitterMs = std::max(0, EnvInt("SSB64_NETPLAY_SIM_JITTER_MS", 0));
    sSimGapTick = sSimGapMs = 0;
    sSimGapUntil = 0;
    if (const char *gap = std::getenv("SSB64_NETPLAY_SIM_GAP")) std::sscanf(gap, "%u:%u", &sSimGapTick, &sSimGapMs);
    sSimSent = sSimDropped = 0;
    if (sSimLatencyMs <= 0 && sSimLossPct <= 0 && sSimJitterMs <= 0 && sSimGapMs == 0) return real;
    sRealAdapter = real;
    sSimAdapter = *real;
    sSimAdapter.send_data = SimSend;
    sSimAdapter.receive_data = SimReceive;
    sSimQueue.clear();
    sSimRng ^= (uint32_t)sLocalPort * 2654435761u;
    port_log("SSB64 Netplay: simulated network: +%d ms per sent packet, %d%% loss, %d ms jitter\n", sSimLatencyMs, sSimLossPct,
             sSimJitterMs);
    return &sSimAdapter;
}

/* Events of the last port_netplay_rb_update, for netgekko.c (rollback mode). */
struct RbEvent {
    int32_t type;
    int32_t frame;
    int32_t rolling_back;
    uint32_t inputs[MAXCONTROLLERS];
    uint32_t *checksum;
    uint32_t *state_len;
    uint8_t *state;
    uint32_t load_len;
};
GekkoGameEvent **sRbEvents = nullptr;
int sRbEventCount = 0;
uint32_t sRbDesyncs = 0;
} // namespace

extern "C" void port_netplay_session_stop(void);
static GekkoNetworkStats SlowestLink();
namespace {
void RestoreLocalCVars(); /* below, with the lobby providers */
} // namespace

#ifdef SRD_RMGK_CORE
extern "C" uint32_t port_netplay_build_id(void);
extern "C" int port_get_frame_count(void); /* gameloop.cpp */

static int sRmgkRollback = 0;

/* The match report the server checks, per game. This core keeps no Gekko recording: netgekko.c hands every tick's
 * inputs to port_netplay_record_inputs for the replay. Every match is recorded and kept on this PC, Direct IP too; uploading
 * one is another matter (sloppi_client.cpp, sloppi_client_on_match_end). */
static void RmgkTelemetryGameBegin(void) {
    netplay::telemetry::BeginManual(port_netplay_build_id(), sPlayerCount, sLocalPlayer, sRmgkRollback, sUsingSloppiAdapter && sloppi_adapter_is_relayed() != 0, true);
}

static void RmgkTelemetryGameEnd(void) {
    int ping = -1, rollbacks = 0, max_rb = 0, delay = 0, stalls = 0;
    float avg = 0.f, jitter = 0.f, ahead = 0.f;
    unsigned desyncs = 0;
    long long wait_ms = 0;
    port_rmgk_core_stats(&ping, &avg, &jitter, &ahead, &rollbacks, &max_rb, &desyncs, &delay, &stalls, &wait_ms);
    sRbDesyncs = desyncs;
    if (ping > 0) netplay::telemetry::SamplePing((uint32_t)ping);
    netplay::telemetry::FinishCounts(syNetInputGetTick(), delay, sSimSent, sSimDropped, (uint32_t)std::max(rollbacks, 0), 0.0f,
                                     (uint32_t)std::max(max_rb, 0), (uint32_t)std::max(stalls, 0));
}

/* RMG-K core session: the same adapter the legacy session would use, handed to the core by the shim. */
static int RmgkSessionStart(int rollback) {
    GekkoNetAdapter *adapter;
    if (sloppi_adapter_is_ready()) {
        sUsingSloppiAdapter = true;
        adapter = MakeAdapter(sloppi_adapter_get());
    } else {
        sUsingSloppiAdapter = false;
        adapter = MakeAdapter(gekko_default_adapter(sLocalPort));
    }
    const char *addresses[MAXCONTROLLERS] = {};
    for (int i = 0; i < sPlayerCount; ++i) addresses[i] = sAddresses[i].c_str();
    sStarted = false;
    sDisconnected = false;
    sRbDesyncs = 0;
    sLastLoggedTick = 0;
    sLastTick = sLastFullHash = 0;
    if (port_rmgk_core_session_start(sPlayerCount, sLocalPlayer, addresses, sDelay, rollback, adapter) == 0) {
        port_log("SSB64 Netplay: RMG-K core session start FAILED\n");
        RestoreLocalCVars(); /* it plays on locally: with this player's own settings */
        sRealAdapter = nullptr;
        if (sUsingSloppiAdapter) {
            sloppi_adapter_close();
            sUsingSloppiAdapter = false;
        } else {
            gekko_default_adapter_destroy();
        }
        return 0;
    }
    sRmgkSession = true;
    sStarted = true;
    sRmgkRollback = rollback;
    RmgkTelemetryGameBegin();
    std::string peers;
    for (int player = 0; player < sPlayerCount; ++player) {
        if (player == sLocalPlayer) continue;
        if (!peers.empty()) peers += ", ";
        peers += "P" + std::to_string(player + 1) + "=" + sAddresses[player];
    }
    // The legacy line's shape (the netplay tests read it), then the core and transport.
    port_log("SSB64 Netplay: session up (%d players, port %u, peers %s, player %d, delay %d, rollback %d) core=rmgk %s\n",
             sPlayerCount, sLocalPort, LogPeer(peers).c_str(), sLocalPlayer + 1, std::max(sDelay, 1), rollback,
             sUsingSloppiAdapter ? (sloppi_adapter_is_relayed() ? "sloppi-relay" : "sloppi-direct") : "direct-udp");
    return 1;
}

static void RmgkSessionStop(void) {
    int ping = -1, rollbacks = 0, max_rb = 0, delay = 0;
    float avg = 0.f, jitter = 0.f, ahead = 0.f;
    unsigned desyncs = 0;
    int stalls = 0;
    long long wait_ms = 0;
    port_rmgk_core_stats(&ping, &avg, &jitter, &ahead, &rollbacks, &max_rb, &desyncs, &delay, &stalls, &wait_ms);
    if (!syNetGekkoOnlineActive()) RmgkTelemetryGameEnd(); /* online: each game's report closed at its end */
    port_rmgk_core_session_stop();
    // Test adapter only: let the last packets reach slower peers.
    if (sRealAdapter) {
        const uint64_t drain_until = NowUs() + (uint64_t)std::min(1000, sSimLatencyMs) * 1000u;
        while (!sSimQueue.empty() && NowUs() < drain_until) {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            SimFlush();
        }
        SimFlush();
    }
    port_log("SSB64 Netplay: session end rollbacks=%d avg=0.00 max=%d stalls=%d desyncs=%u sim_sent=%llu "
             "sim_dropped=%llu core=rmgk delay=%d wait_ms=%lld\n", rollbacks, max_rb, stalls, desyncs,
             (unsigned long long)sSimSent, (unsigned long long)sSimDropped, delay, wait_ms);
    sSimQueue.clear();
    sRealAdapter = nullptr;
    if (sUsingSloppiAdapter) {
        sloppi_adapter_close();
        sUsingSloppiAdapter = false;
    } else {
        gekko_default_adapter_destroy();
    }
    sRmgkSession = false;
    sStarted = false;
}
#endif

extern "C" int port_netplay_session_start(void) {
    if (sSpectating) {
        /* viewer: lockstep on the uploaded inputs (rollback 0 in the CONFIG), no network session of its own. */
        if (!sConfigured) return 0;
        sSpectateLeaveHeld = 0;
        port_log("SSB64 Netplay: spectating session up (%d players)\n", sPlayerCount);
        return 1;
    }
    if (!sConfigured || sSession != nullptr || sRmgkSession) return 0;
#ifdef SRD_RMGK_CORE
    /* The RMG-K core has no lockstep mode (its prediction window is 1..10): a delay-only match stays legacy. */
    if (port_netplay_core_is_rmgk() != 0 && port_netplay_rollback_frames() > 0)
        return RmgkSessionStart(port_netplay_rollback_frames());
#endif
    gekko_set_log_callback(GekkoLog);
    if (!gekko_create(&sSession, GekkoGameSession)) return 0;
    GekkoConfig cfg = {};
    cfg.num_players = (unsigned char)sPlayerCount;
    cfg.max_spectators = 0;
    const int rollback = port_netplay_rollback_frames();
    cfg.max_input_prediction_window = (unsigned char)rollback; /* 0: lockstep */
    cfg.input_size = kInputBytes;
    cfg.state_size = (rollback > 0) ? 16 : 4; /* rollback: the key of the game's own snapshot (netgekko.c) */
    cfg.limited_saving = (rollback == 0);
    cfg.desync_detection = (rollback > 0);
    cfg.check_distance = 0;
    gekko_start(sSession, &cfg);
    /* Sloppi (hole-punched or relayed UDP) when the hub set one up, else direct UDP; both go through the test
     * latency/loss wrapper. */
    if (sloppi_adapter_is_ready()) {
        sUsingSloppiAdapter = true;
        gekko_net_adapter_set(sSession, MakeAdapter(sloppi_adapter_get()));
    } else {
        sUsingSloppiAdapter = false;
        gekko_net_adapter_set(sSession, MakeAdapter(gekko_default_adapter(sLocalPort)));
    }
    // One adapter, one actor per slot. Handle order is also the order of GekkoNet's packed inputs.
    std::string peers;
    for (int player = 0; player < sPlayerCount; ++player) {
        int handle;
        if (player == sLocalPlayer) {
            handle = gekko_add_actor(sSession, GekkoLocalPlayer, nullptr);
        } else {
            const auto &address = sAddresses[player];
            GekkoNetAddress addr = { (void *)address.c_str(), (unsigned int)address.size() };
            handle = gekko_add_actor(sSession, GekkoRemotePlayer, &addr);
            if (!peers.empty()) peers += ", ";
            peers += "P" + std::to_string(player + 1) + "=" + address;
        }
        if (handle != player) {
            port_log("SSB64 Netplay: could not add actor for player %d (handle %d)\n", player + 1, handle);
            port_netplay_session_stop();
            return 0;
        }
    }
    gekko_set_local_delay(sSession, sLocalPlayer, (unsigned char)sDelay);
    sStarted = false;
    sAutoDelayDone = false;
    sDisconnected = false;
    sWindow = rollback;
    sWindowCfg = rollback;
    sRbEvents = nullptr;
    sRbEventCount = 0;
    sRbDesyncs = 0;
    sLastLoggedTick = 0;
    sLastTick = sLastFullHash = 0;
    if (sUsingSloppiAdapter) {
        netplay::telemetry::Begin(sSession, sBuildId, sPlayerCount, sLocalPlayer, rollback,
                                  sloppi_adapter_is_relayed() != 0, true);
    }
    port_log("SSB64 Netplay: session up (%d players, port %u, peers %s, player %d, delay %d, rollback %d)\n",
             sPlayerCount, sLocalPort, LogPeer(peers).c_str(), sLocalPlayer + 1, sDelay, rollback);
    return 1;
}

extern "C" void port_netplay_session_stop(void) {
    if (sSpectating) {
        sSpectating = false;
        port_log("SSB64 Netplay: spectating session end tick=%u\n", syNetInputGetTick());
        sloppi_client_spectate_finished();
        return;
    }
#ifdef SRD_RMGK_CORE
    if (sRmgkSession) {
        RmgkSessionStop();
        return;
    }
#endif
    if (sSession == nullptr) return;
    if (sUsingSloppiAdapter && sStarted) netplay::telemetry::SamplePing(SlowestLink().last_ping);
    // Test adapter only. Let the last input reach slower peers before we discard the delay queue.
    // With loss enabled, allow two 200 ms GekkoNet retries without advancing the game.
    if (sRealAdapter && sStarted && !sDisconnected) {
        const uint64_t retry_until = NowUs() + (sSimLossPct > 0 ? 420000 : 0);
        const uint64_t drain_until = retry_until + std::min(1000, sSimLatencyMs) * 1000u;
        while (NowUs() < retry_until) {
            gekko_network_poll(sSession);
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        while (!sSimQueue.empty() && NowUs() < drain_until) {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            SimFlush();
        }
        SimFlush();
    }
    if (port_netplay_rollback_frames() > 0) {
        GekkoRollbackStats rs = {};
        gekko_rollback_stats(sSession, &rs);
        port_log("SSB64 Netplay: session end rollbacks=%u avg=%.2f max=%u stalls=%u desyncs=%u sim_sent=%llu sim_dropped=%llu\n",
                 rs.total_count, rs.avg_frames, rs.max_frames, rs.total_stalls, sRbDesyncs,
                 (unsigned long long)sSimSent, (unsigned long long)sSimDropped);
    }
    if (sUsingSloppiAdapter) netplay::telemetry::Finish(sSession, syNetInputGetTick(), sDelay, sSimSent, sSimDropped);
    sRbEvents = nullptr;
    sRbEventCount = 0;
    gekko_destroy(&sSession);
    sSimQueue.clear();
    sRealAdapter = nullptr;
    if (sUsingSloppiAdapter) {
        sloppi_adapter_close();
        sUsingSloppiAdapter = false;
    } else {
        gekko_default_adapter_destroy();
    }
    sSession = nullptr;
    sStarted = false;
}

namespace {
void HandleSessionEvents() {
    int count = 0;
    GekkoSessionEvent **events = gekko_session_events(sSession, &count);
    for (int i = 0; i < count; i++) {
        switch (events[i]->type) {
        case GekkoPlayerConnected:
            port_log("SSB64 Netplay: player %d connected\n", events[i]->data.connected.handle + 1);
            break;
        case GekkoSessionStarted:
            sStarted = true;
            port_log("SSB64 Netplay: session started\n");
            break;
        case GekkoPlayerDisconnected:
            port_log("SSB64 Netplay: player %d disconnected\n", events[i]->data.disconnected.handle + 1);
            sDisconnected = true;
            break;
        case GekkoDesyncDetected:
            sRbDesyncs++;
            port_log("SSB64 Netplay: DESYNC at frame %d (local %08x remote %08x)\n", events[i]->data.desynced.frame,
                     events[i]->data.desynced.local_checksum, events[i]->data.desynced.remote_checksum);
            break;
        default:
            break;
        }
    }
}
} // namespace

/** One sim tick: 1 = all inputs for the next frame are in out_inputs, 0 = stall, -1 = the opponent left. */
extern "C" int port_netplay_advance(uint32_t local_input, uint32_t *out_inputs, int32_t *out_frame) {
    if (sSpectating) {
        /* Holding B for a second leaves; otherwise the next uploaded tick, or wait for it. */
        sSpectateLeaveHeld = (local_input & 0x4000u) ? sSpectateLeaveHeld + 1 : 0;
        if (sSpectateLeaveHeld >= 60) {
            port_log("SSB64 Netplay: the viewer left the match\n");
            sloppi_client_spectate_leave();
            return -1;
        }
        const uint32_t tick = syNetInputGetTick();
        const int r = sloppi_client_spectate_inputs(tick, out_inputs, sPlayerCount);
        if (r > 0) *out_frame = (int32_t)tick;
        return r;
    }
    if (sSession == nullptr) return -1;
    if (sDisconnected) return -1;
    gekko_network_poll(sSession);
    gekko_add_local_input(sSession, sLocalPlayer, &local_input);
    HandleSessionEvents();
    if (sDisconnected) return -1;
    int count = 0;

    int advanced = 0;
    GekkoGameEvent **updates = gekko_update_session(sSession, &count);
    for (int i = 0; i < count; i++) {
        GekkoGameEvent *ev = updates[i];
        if (ev->type == GekkoAdvanceEvent && !advanced) {
            std::memcpy(out_inputs, ev->data.adv.inputs, sPlayerCount * kInputBytes);
            *out_frame = ev->data.adv.frame;
            advanced = 1;
        } else if (ev->type == GekkoSaveEvent) {
            /* Lockstep with limited saving should not ask; answer with an empty state if it does. */
            *ev->data.save.state_len = 4;
            *ev->data.save.checksum = 0;
            std::memset(ev->data.save.state, 0, 4);
        }
    }
    return advanced;
}

/** Rollback mode: one host frame. Sets the prediction window, adds the local input and runs GekkoNet; the game events
 *  are then read with port_netplay_rb_event. Returns -1 when the opponent left, else 0. */
extern "C" int port_netplay_rb_update(uint32_t local_input, int32_t window, int32_t *out_count) {
    *out_count = 0;
    sRbEvents = nullptr;
    sRbEventCount = 0;
    if (sSession == nullptr || sDisconnected) return -1;
    if (window != sWindow) {
        gekko_set_input_prediction_window(sSession, (unsigned char)window);
        sWindow = window;
    }
    gekko_network_poll(sSession);
    gekko_add_local_input(sSession, sLocalPlayer, &local_input);
    HandleSessionEvents();
    if (sDisconnected) return -1;
    int count = 0;
    sRbEvents = gekko_update_session(sSession, &count);
    sRbEventCount = count;
    *out_count = count;
    return 0;
}

extern "C" void port_netplay_rb_event(int32_t index, RbEvent *out) {
    std::memset(out, 0, sizeof(*out));
    out->type = -1;
    if (sRbEvents == nullptr || index < 0 || index >= sRbEventCount) return;
    const GekkoGameEvent *ev = sRbEvents[index];
    out->type = (int32_t)ev->type;
    switch (ev->type) {
    case GekkoAdvanceEvent:
        out->frame = ev->data.adv.frame;
        out->rolling_back = ev->data.adv.rolling_back ? 1 : 0;
        std::memcpy(out->inputs, ev->data.adv.inputs, sPlayerCount * kInputBytes);
        break;
    case GekkoSaveEvent:
        out->frame = ev->data.save.frame;
        out->checksum = ev->data.save.checksum;
        out->state_len = ev->data.save.state_len;
        out->state = ev->data.save.state;
        break;
    case GekkoLoadEvent:
        out->frame = ev->data.load.frame;
        out->state = ev->data.load.state;
        out->load_len = ev->data.load.state_len;
        break;
    default:
        break;
    }
}

// Keep the existing single ping field meaningful for a mesh by reporting the slowest link.
static GekkoNetworkStats SlowestLink() {
    GekkoNetworkStats slowest = {};
    for (int i = 0; i < sPlayerCount; ++i) {
        if (i == sLocalPlayer) continue;
        GekkoNetworkStats stats = {};
        gekko_network_stats(sSession, i, &stats);
        if (stats.last_ping >= slowest.last_ping) slowest = stats;
    }
    return slowest;
}

/** Rollback counters: the game's (rollbacks, resimulated ticks, saves) and GekkoNet's, plus ping. */
extern "C" void port_netplay_rb_log_stats(uint32_t tick, uint32_t rollbacks, uint32_t resim_ticks, uint32_t refused,
                                          uint32_t saves, uint32_t loads, double save_ms) {
#ifdef SRD_RMGK_CORE
    if (sRmgkSession) {
        int ping = -1, rbs = 0, max_rb = 0, delay = 0;
        float avg = 0.f, jitter = 0.f, ahead = 0.f;
        unsigned desyncs = 0;
        int stalls = 0;
        long long wait_ms = 0;
        port_rmgk_core_stats(&ping, &avg, &jitter, &ahead, &rbs, &max_rb, &desyncs, &delay, &stalls, &wait_ms);
        sRbDesyncs = desyncs;
        // The legacy line's fields, in its order (netplay_local_test.py reads them); stalls are the core's hitches.
        port_log("SSB64 Netplay: rollback tick %u rollbacks=%u resim_ticks=%u refused_saves=%u saves=%u loads=%u "
                 "save_avg=%.3fms gekko_rollbacks=%d gekko_avg=0.00 gekko_max=%d stalls=%d desyncs=%u ping=%dms "
                 "sim_sent=%llu sim_dropped=%llu wall_ms=%llu core=rmgk delay=%d wait_ms=%lld\n",
                 tick, rollbacks, resim_ticks, refused, saves, loads, save_ms, rbs, max_rb, stalls, desyncs, ping,
                 (unsigned long long)sSimSent, (unsigned long long)sSimDropped, (unsigned long long)(NowUs() / 1000),
                 delay, wait_ms);
        return;
    }
#endif
    if (sSession == nullptr) return;
    GekkoRollbackStats rs = {};
    gekko_rollback_stats(sSession, &rs);
    const auto ns = SlowestLink();
    port_log("SSB64 Netplay: rollback tick %u rollbacks=%u resim_ticks=%u refused_saves=%u saves=%u loads=%u "
             "save_avg=%.3fms gekko_rollbacks=%u gekko_avg=%.2f gekko_max=%u stalls=%u desyncs=%u ping=%ums "
             "sim_sent=%llu sim_dropped=%llu wall_ms=%llu\n",
             tick, rollbacks, resim_ticks, refused, saves, loads, save_ms, rs.total_count, rs.avg_frames, rs.max_frames,
             rs.total_stalls, sRbDesyncs, (unsigned)ns.last_ping, (unsigned long long)sSimSent,
             (unsigned long long)sSimDropped, (unsigned long long)(NowUs() / 1000));
}

/** Logs the sim's Full hash every few seconds so both peers' logs can be compared for desyncs. */
// Input delay from the measured ping. The prediction window (sWindow frames) only hides latency it covers: at a
// one-way latency past it GekkoNet stalls every frame and the match plays lockstep. Once, in the pre-GO countdown (the
// window is 0 there anyway), raise this peer's local delay so delay + window covers the one-way latency plus one frame.
// Delay is local to each peer and does not touch the simulation. SSB64_NETPLAY_AUTO_DELAY=0 turns it off.

static void AutoDelayFromPing(uint32_t tick) {
    if (sAutoDelayDone || tick < 120) return;
    sAutoDelayDone = true;
    if (EnvInt("SSB64_NETPLAY_AUTO_DELAY", 1) == 0) return;
    const auto stats = SlowestLink();
    const double one_way_ms = stats.avg_ping / 2.0;
    int want = (int)std::ceil(one_way_ms / (1000.0 / 60.0)) - sWindowCfg + 1;
    want = std::clamp(want, 0, 4);
    port_log("SSB64 Netplay: auto delay: avg ping %.1fms, window %d, delay %d -> %d\n", stats.avg_ping, sWindowCfg, sDelay,
             std::max(want, sDelay));
    if (want <= sDelay) return;
    sDelay = want;
    gekko_set_local_delay(sSession, sLocalPlayer, (unsigned char)sDelay);
}

/* Tests only, SSB64_NETPLAY_TEST_MENU="tick:cvar=value,...": changes a setting at that match tick, as the port menu does
 * (and writes the settings file, as it does). */
static void TestMenuChanges(uint32_t tick) {
    static const char *const plan = std::getenv("SSB64_NETPLAY_TEST_MENU");
    static uint32_t done_tick = 0;
    if (plan == nullptr || tick == done_tick) return;
    done_tick = tick;
    for (std::string rest = plan; !rest.empty();) {
        const size_t comma = rest.find(',');
        const std::string item = rest.substr(0, comma);
        rest = (comma == std::string::npos) ? std::string() : rest.substr(comma + 1);
        const size_t colon = item.find(':'), equals = item.find('=');
        if (colon == std::string::npos || equals == std::string::npos || equals < colon) continue;
        if ((uint32_t)std::atoi(item.c_str()) != tick) continue;
        const std::string name = item.substr(colon + 1, equals - colon - 1);
        const int value = std::atoi(item.c_str() + equals + 1);
        CVarSetInteger(name.c_str(), value);
        CVarSave();
        port_log("SSB64 Netplay: test menu change at tick %u: %s=%d\n", tick, name.c_str(), value);
    }
}

extern "C" void port_netplay_note_tick(uint32_t tick, uint32_t full_hash) {
    TestMenuChanges(tick);
#ifdef SRD_RMGK_CORE
    if (sRmgkSession) {
        // The core sets its own delay from ping (RMG-K's auto delay); this samples ping and logs.
        sLastTick = tick;
        sLastFullHash = full_hash;
        int ping = -1, rbs = 0, max_rb = 0, delay = 0;
        float avg = 0.f, jitter = 0.f, ahead = 0.f;
        unsigned desyncs = 0;
        int stalls = 0;
        long long wait_ms = 0;
        port_rmgk_core_stats(&ping, &avg, &jitter, &ahead, &rbs, &max_rb, &desyncs, &delay, &stalls, &wait_ms);
        if (sUsingSloppiAdapter && ping > 0) netplay::telemetry::SamplePing((uint32_t)ping);
        netplay::telemetry::SampleSpeed(ahead, port_get_frame_count());
        if (tick - sLastLoggedTick < 300 && tick != 0) return;
        sLastLoggedTick = tick;
        port_log("SSB64 Netplay: tick %u full=%08x ping=%dms avg=%.1fms jitter=%.1f ahead=%.2f delay=%d core=rmgk\n",
                 tick, full_hash, ping, avg, jitter, ahead, delay);
        return;
    }
#endif
    if (sSession == nullptr) return;
    sLastTick = tick;
    sLastFullHash = full_hash;
    AutoDelayFromPing(tick);
    if (sUsingSloppiAdapter) netplay::telemetry::SamplePing(SlowestLink().last_ping);
    if (tick - sLastLoggedTick < 300 && tick != 0) return;
    sLastLoggedTick = tick;
    const auto stats = SlowestLink();
    port_log("SSB64 Netplay: tick %u full=%08x ping=%ums avg=%.1fms jitter=%.1f ahead=%.2f\n", tick, full_hash,
             (unsigned)stats.last_ping, stats.avg_ping, stats.jitter, gekko_frames_ahead(sSession));
}

/* ------------------------------------------------------------------------------------------------------------------
 * spectating. Players upload each battle's confirmed inputs to the Sloppi server (spectate.py), which fans them out
 * to viewers; a viewer replays them from tick 0 (the sim is deterministic from the CONFIG and the inputs).
 *
 * The stream: spectate_data {from_tick, inputs} chunks of kSpectateChunk ticks on fixed boundaries, so both players'
 * copies of a chunk are identical and the server keeps the first. Each tick is a u32 per player, little-endian (the
 * .slrp body record). The chunk at tick 0 starts with the match start record (match_start.h, "SLSP" version 3): the
 * CONFIG a host sends (build id, the battle's metadata with its own seed, tap jump, shared settings and Remix toggles;
 * rollback 0), which the viewer applies as a joining peer would, and the battle's start state
 * (syNetGekkoSpectateBattleState: the online CSS's VS settings that the metadata does not hold). A saved replay
 * (.slrp version 2) opens with the same record.
 * ------------------------------------------------------------------------------------------------------------------ */
extern "C" uint32_t syNetGekkoOnlineGameIndex(void);
extern "C" void syNetGekkoRequestStartMatch(void);

namespace {
void SaveLocalCVars();    /* below, with the lobby providers */
void RestoreLocalCVars();
constexpr uint32_t kSpectateChunk = 60;
constexpr uint32_t kSpectateMaxTicks = 60u * 60u * 30u; /* the server keeps about 30 minutes */

struct SpectateUpload {
    bool armed = false;
    int players = 0;
    uint32_t sent = 0;  // ticks uploaded
    uint32_t final = 0; // ticks that can no longer change
    std::vector<uint32_t> ticks;
    std::vector<uint8_t> header;
    std::string hash; // settings_hash: FNV-1a 64 of the CONFIG
} sUp;

void SpectateSend(uint32_t end) {
    std::vector<uint8_t> out;
    if (sUp.sent == 0) out = sUp.header;
    for (uint32_t t = sUp.sent; t < end; ++t) {
        for (int p = 0; p < sUp.players; ++p) {
            const uint32_t v = sUp.ticks[size_t(t) * size_t(sUp.players) + size_t(p)];
            for (int k = 0; k < 4; ++k) out.push_back(uint8_t(v >> (8 * k)));
        }
    }
    sloppi_client_spectate_upload(sUp.sent, out.data(), (uint32_t)out.size(), sUp.sent == 0 ? sUp.hash.c_str() : nullptr);
    sUp.sent = end;
}

uint32_t SpectateRecorded() {
    return sUp.players > 0 ? (uint32_t)(sUp.ticks.size() / size_t(sUp.players)) : 0;
}
} // namespace

/* netgekko.c, battle start (after the battle's metadata is final): arm the upload when this is a live Sloppi match. */
extern "C" void port_netplay_spectate_battle_start(void) {
    /* Tests only: a slow PC, whose game hears and sends nothing while it loads the stage. */
    static const int load_ms = EnvInt("SSB64_NETPLAY_TEST_LOAD_MS", 0);
    if (load_ms > 0) SDL_Delay((Uint32)load_ms);
    sloppi_client_on_match_start(); /* what may be uploaded of this match is what counts now */
    sUp = SpectateUpload{};
    /* game 1 streams as the match; an online-CSS rematch as <match>.g<N> (sloppi_client_spectate_begin_game) */
    if (sSpectating || sloppi_client_spectate_begin_game((int)syNetGekkoOnlineGameIndex()) == 0) return;
    netplay::MatchStart start;
    if (!netplay::match_start_capture(start)) return;
    uint64_t h = 1469598103934665603ull;
    for (uint8_t b : start.config) h = (h ^ b) * 1099511628211ull;
    char hex[17];
    std::snprintf(hex, sizeof(hex), "%016llx", (unsigned long long)h);
    sUp.hash = hex;
    sUp.header = netplay::match_start_write("SLSP", netplay::kStreamVersion, start);
    if (sUp.header.empty()) return;
    sUp.players = sPlayerCount;
    sUp.armed = true;
    port_log("SSB64 Netplay: spectate upload armed (%d players, config %zu bytes, settings %s)\n", sPlayerCount,
             start.config.size(), hex);
}

/* netgekko.c: ticks [0, final_ticks) of this battle ran on confirmed input; upload the whole chunks among them. */
extern "C" void port_netplay_spectate_final(uint32_t final_ticks) {
    if (!sUp.armed) return;
    sUp.final = std::max(sUp.final, std::min(final_ticks, SpectateRecorded()));
    while (sUp.final >= sUp.sent + kSpectateChunk) SpectateSend(sUp.sent + kSpectateChunk);
}

/* The battle ended: the rest. After a normal end every tick played is final; after a disconnect only those known. */
static void SpectateBattleEnd(int reason) {
    if (!sUp.armed) return;
    const uint32_t end = (reason == 0) ? std::min(syNetInputGetTick(), SpectateRecorded()) : sUp.final;
    while (end >= sUp.sent + kSpectateChunk) SpectateSend(sUp.sent + kSpectateChunk);
    if (end > sUp.sent) SpectateSend(end);
    port_log("SSB64 Netplay: spectate upload done (%u ticks)\n", sUp.sent);
    sloppi_client_spectate_end_game();
    sUp = SpectateUpload{};
}

/* netgekko.c, viewer fast-forward: extra ticks to run this frame, and the inputs of one. */
static uint32_t sSpectateFastFrom = UINT32_MAX;
extern "C" int32_t port_netplay_spectate_catchup(uint32_t tick) {
    if (!sSpectating) return 0;
    const int n = sloppi_client_spectate_catchup(tick);
    if (n > 0 && sSpectateFastFrom == UINT32_MAX) {
        sSpectateFastFrom = tick;
        port_log("SSB64 Netplay: spectate fast-forward from tick %u\n", tick);
    } else if (n <= 0 && sSpectateFastFrom != UINT32_MAX) {
        port_log("SSB64 Netplay: spectate caught up at tick %u (from %u)\n", tick, sSpectateFastFrom);
        sSpectateFastFrom = UINT32_MAX;
    }
    return n;
}

extern "C" int32_t port_netplay_spectate_peek(uint32_t tick, uint32_t *inputs) {
    return sSpectating ? sloppi_client_spectate_peek(tick, inputs, sPlayerCount) : 0;
}

/* The viewer: apply the uploaded CONFIG (it carries the build id; a different build or Remix toggles refuse it) and
 * start the battle from the menu. */
extern "C" int port_netplay_spectate_begin(const uint8_t *cfg, uint32_t len, int players, const uint8_t *state,
                                           uint32_t state_len) {
    if (sSession != nullptr || sRmgkSession || sSpectating || players < 2 || players > MAXCONTROLLERS) return 0;
    port_netplay_build_id();
    if (!WatchedStartIsSound(cfg, len, players, state, state_len)) {
        port_log("SSB64 Netplay: spectate battle state refused (%u bytes)\n", state_len);
        return 0;
    }
    SaveLocalCVars();
    if (!ApplyWatchedConfig(cfg, len, players) || sRollback != 0) {
        RestoreLocalCVars();
        port_log("SSB64 Netplay: spectate CONFIG refused (another build or rules)\n");
        return 0;
    }
    sPlayerCount = players;
    sLocalPlayer = 0;
    for (auto &a : sAddresses) a.clear();
    sLocalPort = 0;
    sConfigured = true;
    sSpectating = true;
    sSpectateFastFrom = UINT32_MAX;
    port_log("SSB64 Netplay: spectating: %d players, delay %d\n", players, sDelay);
    syNetGekkoRequestStartMatch();
    syNetGekkoSpectateApplyBattleState(state, state_len); /* WatchedStartIsSound checked it, so it cannot fail */
    return 1;
}

#else /* !SRD_NETPLAY */

extern "C" int port_netplay_session_start(void) { return 0; }
extern "C" void port_netplay_session_stop(void) {}
extern "C" int port_netplay_advance(uint32_t, uint32_t *, int32_t *) { return -1; }
extern "C" void port_netplay_note_tick(uint32_t, uint32_t) {}
extern "C" int port_netplay_rb_update(uint32_t, int32_t, int32_t *out_count) { *out_count = 0; return -1; }
extern "C" void port_netplay_rb_event(int32_t, void *out) { std::memset(out, 0, 4); }
extern "C" void port_netplay_rb_log_stats(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, double) {}
/* spectating: no uploads and no viewer without netplay (netgekko.c and sloppi_client.cpp call these). */
extern "C" void port_netplay_spectate_battle_start(void) {}
extern "C" void port_netplay_spectate_final(uint32_t) {}
extern "C" int32_t port_netplay_spectate_catchup(uint32_t) { return 0; }
extern "C" int32_t port_netplay_spectate_peek(uint32_t, uint32_t *) { return 0; }
extern "C" int port_netplay_spectate_begin(const uint8_t *, uint32_t, int, const uint8_t *, uint32_t) { return 0; }

#endif

/* netgekko.c, RMG-K core matches only: each tick's inputs (a resimulated tick again), for the replay. */
extern "C" void port_netplay_record_inputs(uint32_t tick, const uint32_t *inputs, int32_t players) {
#ifdef SRD_NETPLAY
    if (sRmgkSession) netplay::telemetry::RecordInputs(tick, inputs, players);
    if (sUp.armed && players == sUp.players && tick < kSpectateMaxTicks && tick >= sUp.sent) {
        const size_t at = size_t(tick) * size_t(players);
        if (sUp.ticks.size() < at + size_t(players)) sUp.ticks.resize(at + size_t(players), 0);
        std::memcpy(sUp.ticks.data() + at, inputs, sizeof(uint32_t) * size_t(players));
    }
#else
    (void)tick;
    (void)inputs;
    (void)players;
#endif
}

/* ------------------------------------------------------------------------------------------------------------------
 * Lobby providers (port/netplay/netplay_lobby.cpp drives host/join/picks/start from the port menu).
 * ------------------------------------------------------------------------------------------------------------------ */
#ifdef REGION_REMIX
#include "remix/remix_css_data.h"
#include "remix/remix_roster_data.h"
#endif

extern "C" {
int32_t mnRemixCostumeGetMaxID(int32_t fkind);
void grRemixGetStageTitle(int32_t gkind, char *out_title);
void syNetGekkoSetStageKind(int32_t gkind);
void syNetGekkoRequestStartMatch(void);
void port_netplay_lobby_on_match_end(int reason);
}

namespace {
struct LobbyFighter { int fkind; std::string name; };

/* The match changes these CVars in memory (they are the match's rules); each player's own values come back after. */
SavedCVars sSaved;

void SaveLocalCVars() {
    if (sSaved.saved) return;
    sSaved = LocalCVars();
}

void RestoreLocalCVars() {
    port_enhancement_clear_match_rules();
#ifdef REGION_REMIX
    remix_toggles_hold(0);
#endif
    if (!sSaved.saved) return;
    PutLocalCVars(sSaved);
    sSaved.saved = false;
}

std::string TitleCase(const char *upper) {
    std::string s = upper ? upper : "?";
    bool start = true;
    for (char &c : s) {
        if (c >= 'A' && c <= 'Z' && !start) c = (char)(c - 'A' + 'a');
        start = (c == ' ' || c == '.' || c == '-');
    }
    return s;
}

const std::vector<LobbyFighter> &Fighters() {
    static std::vector<LobbyFighter> list;
    if (!list.empty()) return list;
#ifdef REGION_REMIX
    /* The 30 main VS CSS fighters + the bonus row, minus Ebisumaru (its neutral-B roll used the audio tic; patched, but
     * untested under netplay). R2-lobby-lists.md. */
    for (int i = 0; i < REMIX_CSS_NUM_SLOTS; i++) list.push_back({ kRemixCssSlotIds[i], TitleCase(kRemixRoster[kRemixCssSlotIds[i]].name) });
    for (int i = 0; i < REMIX_CSS_NUM_BONUS_CHARS; i++) {
        const int fk = kRemixCssBonusIds[i];
        if (fk == 0x46) continue;
        list.push_back({ fk, TitleCase(kRemixRoster[fk].name) });
    }
    list.erase(std::remove_if(list.begin(), list.end(), [](const LobbyFighter &f) { return f.fkind >= 0x1B && f.fkind <= 0x1C; }),
               list.end());
#else
    static const char *const kNames[12] = { "Mario", "Fox", "DK", "Samus", "Luigi", "Link", "Yoshi", "Captain Falcon",
                                            "Kirby", "Pikachu", "Jigglypuff", "Ness" };
    for (int i = 0; i < 12; i++) list.push_back({ i, kNames[i] });
#endif
    return list;
}

/* Dream Land is the verified stage; the other two are hazard-free and low risk (R2-lobby-lists.md 2.2). */
const int kStageKinds[] = { 0x06, 0x31, 0x10 };
const char *const kStageNames[] = { "Dream Land", "Battlefield", "Final Destination" };
} // namespace

extern "C" uint32_t port_netplay_build_id(void) {
    if (sBuildId == 0) sBuildId = BuildId();
    return sBuildId;
}

/* Which executable this is, in the form of the core it runs, like the build id. Never compared with another player's. */
extern "C" uint32_t port_netplay_exact_id(void) {
    const uint32_t id = netplay::exact_stamp_id(kStamp);
#ifdef SRD_RMGK_CORE
    if (port_netplay_core_is_rmgk()) return netplay::rmgk_build_id(id);
#endif
    return id;
}

extern "C" int port_netplay_fighter_count(void) { return (int)Fighters().size(); }
extern "C" const char *port_netplay_fighter_name(int i) {
    return (i >= 0 && i < (int)Fighters().size()) ? Fighters()[i].name.c_str() : "?";
}
extern "C" int port_netplay_fighter_kind(int i) {
    return (i >= 0 && i < (int)Fighters().size()) ? Fighters()[i].fkind : 0;
}
extern "C" int port_netplay_costume_count(int fkind) {
#ifdef REGION_REMIX
    const int max_id = mnRemixCostumeGetMaxID(fkind);
    return (max_id > 0) ? (max_id + 1) : 4;
#else
    (void)fkind;
    return 4;
#endif
}
extern "C" int port_netplay_stage_count(void) { return (int)(sizeof(kStageKinds) / sizeof(kStageKinds[0])); }
extern "C" const char *port_netplay_stage_name(int i) { return (i >= 0 && i < port_netplay_stage_count()) ? kStageNames[i] : "?"; }
extern "C" int port_netplay_stage_kind(int i) { return (i >= 0 && i < port_netplay_stage_count()) ? kStageKinds[i] : 0x06; }

extern "C" int port_netplay_tap_jump_disabled_local(void) {
    return CVarGetInteger(kTapJumpCVars[0], 0) != 0;
}

std::vector<uint8_t> netplay::shared_settings() {
    return SharedSettings();
}

/* What a player who changed nothing has. Quick Play and friend code have no host to choose the rules, so both players
 * build these; each one's own saved rules would make two different battles. */
std::vector<uint8_t> netplay::standard_settings() {
    const SavedCVars kept = LocalCVars();
#ifdef REGION_REMIX
    for (const auto &t : remix_toggles::All()) remix_toggle_set_runtime(t.entryAddr, t.defaults[0]);
#endif
    auto settings = SharedSettings(true);
    PutLocalCVars(kept);
    return settings;
}

/* This battle's start, at battle start (netgekko.c: after its metadata is final). */
bool netplay::match_start_capture(MatchStart &out) {
    uint8_t metadata[256], state[MATCH_STATE_BYTES];
    const uint32_t metadata_len = syNetGekkoSpectateMetadata(metadata, sizeof(metadata));
    const uint32_t state_len = syNetGekkoSpectateBattleState(state, sizeof(state));
    if (!metadata_len || !state_len) return false;
    out.build = port_netplay_build_id();
    out.players = sPlayerCount;
    Writer w;
    Header(w, kConfig);
    w.u8(0); /* delay */
    w.u8(0); /* rollback: whoever plays it again runs in lockstep on confirmed input */
    w.u16((uint16_t)metadata_len);
    w.bytes(metadata, metadata_len);
    for (int i = 0; i < sPlayerCount; ++i) w.u8((uint8_t)(port_enhancement_rule(kTapJumpCVars[i]) ? 1 : 0));
    const auto settings = SharedSettings();
    w.bytes(settings.data(), settings.size());
    out.config = std::move(w.b);
    out.state.assign(state, state + state_len);
    return true;
}

/* netreplay.c: an offline playback file (.ssb64r) carries an online match's start as a "SLSP" record. The rules apply
 * when the file loads; the start state after the battle was built from the file's metadata. */
static netplay::MatchStart sReplayStart;

extern "C" int32_t port_netplay_replay_rules(const uint8_t *bytes, uint32_t size) {
    netplay::MatchStart start;
    sReplayStart = {};
    if (netplay::match_start_read("SLSP", netplay::kStreamVersion, bytes, size, start) != size) {
        port_log("SSB64 Replay: the match start record is damaged or of an unknown version\n");
        return 0;
    }
    if (!PlaysBuild(start.build)) {
        port_log("SSB64 Replay: recorded on build %08x, this is build %08x\n", start.build, port_netplay_build_id());
        return 0;
    }
    if (!WatchedStartIsSound(start.config.data(), start.config.size(), start.players, start.state.data(),
                             start.state.size())) {
        port_log("SSB64 Replay: the match start record names a battle this game cannot play\n");
        return 0;
    }
    const int delay = sDelay, rollback = sRollback;
    SaveLocalCVars();
    const bool ok = ApplyWatchedConfig(start.config.data(), start.config.size(), start.players);
    sDelay = delay;
    sRollback = rollback;
    if (!ok) {
        RestoreLocalCVars();
        port_log("SSB64 Replay: the match's rules do not fit this build\n");
        return 0;
    }
    sReplayStart = std::move(start);
    return 1;
}

extern "C" int32_t port_netplay_replay_state(void) {
    if (sReplayStart.state.empty()) return 1; /* not an online match's file */
    const bool ok = syNetGekkoSpectateApplyBattleState(sReplayStart.state.data(), (uint32_t)sReplayStart.state.size());
    port_log("SSB64 Replay: online match start state %s\n", ok ? "applied" : "REFUSED: not this file's battle");
    return ok ? 1 : 0;
}

/* The playback is over: this player's own settings come back. */
extern "C" void port_netplay_replay_end(void) {
    if (sReplayStart.state.empty()) return;
    sReplayStart = {};
    RestoreLocalCVars();
}

bool netplay::valid_room_picks(const LobbyView &room) {
    if (room.player_count < 2 || room.player_count > MAXCONTROLLERS) return false;
    const auto &list = Fighters();
    for (int i = 0; i < room.player_count; ++i) {
        const auto &pick = room.picks[i];
        if (std::none_of(list.begin(), list.end(), [&](const auto &f) { return f.fkind == pick.fkind; }) ||
            pick.costume >= port_netplay_costume_count(pick.fkind)) return false;
    }
    return true;
}

bool netplay::apply_room_config(const LobbyView &room, uint32_t seed, const std::vector<uint8_t> &settings) {
    if (!valid_room_picks(room) || settings.size() > 4096) return false;
    if (std::find(std::begin(kStageKinds), std::end(kStageKinds), room.stage_kind) == std::end(kStageKinds))
        return false;
    port_netplay_build_id();
    sDelay = room.delay;
    port_netplay_set_rollback_frames(room.rollback_frames);
    syNetGekkoSetStageKind(room.stage_kind);
    /* No settings from a host: Quick Play. */
    const auto cfg = BuildConfig(room.picks, room.player_count, room.stocks, room.minutes, seed,
                                 settings.empty() ? netplay::standard_settings() : settings);
    return !cfg.empty() && port_netplay_apply_config(cfg.data(), (uint32_t)cfg.size(), room.player_count);
}

extern "C" uint32_t port_netplay_build_config(const NetplayPick *picks, int player_count, int stage_kind, int delay,
                                              int rollback_frames, int stocks, int minutes, uint32_t seed,
                                              uint8_t *out, uint32_t cap) {
    if (!picks || player_count < 2 || player_count > MAXCONTROLLERS) return 0;
    port_netplay_build_id();
    sDelay = std::clamp(delay, 0, 8);
    port_netplay_set_rollback_frames(rollback_frames);
    syNetGekkoSetStageKind(stage_kind);
    const auto cfg = BuildConfig(picks, player_count, stocks, minutes, seed);
    if (cfg.empty() || cfg.size() > cap) return 0;
    std::memcpy(out, cfg.data(), cfg.size());
    return (uint32_t)cfg.size();
}

extern "C" uint32_t port_netplay_build_standard_config(const NetplayPick *picks, int player_count, int stage_kind,
                                                       int delay, int rollback_frames, uint32_t seed, uint8_t *out,
                                                       uint32_t cap) {
    if (!picks || player_count < 2 || player_count > MAXCONTROLLERS) return 0;
    port_netplay_build_id();
    sDelay = std::clamp(delay, 0, 8);
    port_netplay_set_rollback_frames(rollback_frames);
    syNetGekkoSetStageKind(stage_kind);
    const auto cfg = BuildConfig(picks, player_count, 4, 0, seed, netplay::standard_settings());
    if (cfg.empty() || cfg.size() > cap) return 0;
    std::memcpy(out, cfg.data(), cfg.size());
    return (uint32_t)cfg.size();
}

extern "C" int port_netplay_apply_config(const uint8_t *cfg, uint32_t len, int player_count) {
    port_netplay_build_id();
    SaveLocalCVars();
    if (ApplyConfig(cfg, len, player_count)) return 1;
    RestoreLocalCVars();
    return 0;
}

extern "C" void port_netplay_cancel_config(void) {
    RestoreLocalCVars();
}

extern "C" void port_netplay_begin_match(int local_player, const char *const *addresses, int player_count, uint16_t local_port) {
    if (player_count < 2 || player_count > MAXCONTROLLERS || local_player < 0 || local_player >= player_count) return;
    sPlayerCount = player_count;
    sLocalPlayer = local_player;
    for (int i = 0; i < MAXCONTROLLERS; ++i)
        sAddresses[i] = (i < player_count && i != local_player) ? addresses[i] : "";
    sLocalPort = local_port;
    sConfigured = true;
    port_log("SSB64 Netplay: lobby start: player %d of %d, UDP %u, delay %d, rollback %d\n",
             sLocalPlayer + 1, sPlayerCount, sLocalPort, sDelay, sRollback);
    syNetGekkoRequestStartMatch();
}

/** Like port_netplay_begin_match, but the connected players go to the VS CSS in an input-lockstep
 *  session (RMG-K core) instead of straight to the battle. Falls back to begin_match's flow when no such session can
 *  start (legacy core, delay-only). Returns 1 for the online CSS. */
extern "C" int port_netplay_begin_online(int local_player, const char *const *addresses, int player_count,
                                         uint16_t local_port, int ranked) {
    if (player_count < 2 || player_count > MAXCONTROLLERS || local_player < 0 || local_player >= player_count) return 0;
    sPlayerCount = player_count;
    sLocalPlayer = local_player;
    for (int i = 0; i < MAXCONTROLLERS; ++i)
        sAddresses[i] = (i < player_count && i != local_player) ? addresses[i] : "";
    sLocalPort = local_port;
    sConfigured = true;
    if (syNetGekkoStartOnlineSession(ranked ? 1 : 0) != 0) {
        port_log("SSB64 Netplay: online CSS: player %d of %d, delay %d, rollback %d, ranked %d\n", sLocalPlayer + 1,
                 sPlayerCount, sDelay, sRollback, ranked ? 1 : 0);
        return 1;
    }
    port_log("SSB64 Netplay: no online CSS session; starting the battle directly\n");
    syNetGekkoRequestStartMatch();
    return 0;
}

static std::string sOnlineOpponent;
extern "C" void port_netplay_set_online_opponent(const char *tag) { sOnlineOpponent = tag ? tag : ""; }
extern "C" const char *port_netplay_online_opponent_tag(void) { return sOnlineOpponent.c_str(); }

/** The online session ended (0 this player left, 1 the other player left, 2 desync). */
/* Test only, SSB64_NETPLAY_STATE_DUMP=<path prefix>, Linux: before the first tick of each
 * scene of a netplay match, all of this program's variables (.data and .bss) go into <prefix>.<number>.<scene>, and the
 * memory map into the same name + ".maps". Two players' files must be equal but for addresses. */
#ifdef __linux__
extern "C" char __data_start, _end;
#endif
static int sStateDumpLast = -1; /* the scene written last; a new session writes its first scene again */
extern "C" void port_netplay_test_state_dump(int scene) {
#ifdef __linux__
    static const char *const prefix = std::getenv("SSB64_NETPLAY_STATE_DUMP");
    static int number = 0;
    if (prefix == nullptr || scene == sStateDumpLast) return;
    sStateDumpLast = scene;
    const std::string name = std::string(prefix) + "." + std::to_string(++number) + "." + std::to_string(scene);
    if (FILE *f = std::fopen(name.c_str(), "wb")) {
        const uint64_t start = (uint64_t)(uintptr_t)&__data_start;
        std::fwrite(&start, sizeof(start), 1, f);
        std::fwrite(&__data_start, 1, (size_t)(&_end - &__data_start), f);
        std::fclose(f);
    }
    FILE *in = std::fopen("/proc/self/maps", "rb"), *out = std::fopen((name + ".maps").c_str(), "wb");
    char buf[4096];
    for (size_t n; in != nullptr && out != nullptr && (n = std::fread(buf, 1, sizeof(buf), in)) > 0;) std::fwrite(buf, 1, n, out);
    if (in != nullptr) std::fclose(in);
    if (out != nullptr) std::fclose(out);
#else
    (void)scene;
#endif
}

extern "C" void port_netplay_online_ended(int reason) {
    port_log("SSB64 Netplay: online session ended (reason %d)\n", reason);
    sConfigured = false;
    sStateDumpLast = -1;
    RestoreLocalCVars();
    port_netplay_lobby_on_match_end(reason); /* a hosted room's lobby (in its match) leaves, freeing the room */
    sOnlineOpponent.clear();
#ifdef SRD_NETPLAY
    sloppi_client_online_ended();
#endif
}

/** The netplay battle scene has exited (0 normal end, 1 opponent left, 2 desync). The game returns to the VS menu, or
 *  in an online session to the results and the CSS, with the session still up. */
extern "C" void port_netplay_match_ended(int reason, const int32_t *stocks, const int32_t *damage) {
    static const char *const kReasons[] = { "match over", "the other player left", "desync" };
    const bool online = syNetGekkoOnlineActive() != 0;
    port_log("SSB64 Netplay: %s; back to the menu%s\n", kReasons[(reason >= 0 && reason <= 2) ? reason : 0],
             online ? " (online CSS)" : "");
#ifdef SRD_NETPLAY
    SpectateBattleEnd(reason);
#endif
    if (!online) {
        sConfigured = false;
        RestoreLocalCVars();
        /* Tests: a player saves settings at any later time; this does it now, so that a match value left behind shows. */
        if (std::getenv("SSB64_NETPLAY_TEST_MENU") != nullptr) CVarSave();
        port_netplay_lobby_on_match_end(reason);
    }
#if defined(SRD_NETPLAY) && defined(SRD_RMGK_CORE)
    if (online) RmgkTelemetryGameEnd();
#endif
#ifdef SRD_NETPLAY
    std::string stock_line, damage_line;
    for (int i = 0; i < sPlayerCount; ++i) {
        stock_line += (i ? "-" : "") + std::to_string(stocks[i]);
        damage_line += (i ? "-" : "") + std::to_string(damage[i]);
    }
    port_log("SSB64 Netplay: battle end stocks %s damage %s\n", stock_line.c_str(), damage_line.c_str());
    sloppi_client_on_match_end(reason, sLastTick, sLastFullHash, sPlayerCount, stocks, damage, sRbDesyncs);
#endif
#if defined(SRD_NETPLAY) && defined(SRD_RMGK_CORE)
    if (online && reason == 0) RmgkTelemetryGameBegin(); /* the next game's report (rematch) */
#endif
}
