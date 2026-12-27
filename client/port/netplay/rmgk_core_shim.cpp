// rmgk_core_shim.cpp: the RMG-Core functions RMG-K's rmgk_gekko.cpp calls, over Sloppi64.
//
// RMG-K drives a mupen64plus core through RMG-Core (RollbackNetcode.cpp sends M64CMD_ROLLBACK_* to the emulator).
// Sloppi has no emulator: this file defines the same Core* functions directly, so rmgk_gekko.cpp and RMG-K's
// GekkoNet fork compile unchanged. RollbackNetcode.cpp is not built; its header declares what is defined here.
//
//   CoreRollbackRunFrame                    a resimulated (hidden) tick: netgekko.c's syNetGekkoRmgkResimTick
//   CoreRollbackSave*Into / Load / Free     a token naming a key of netrollback.c's snapshot ring; netgekko.c maps
//                                           GekkoNet frames to keys (syNetGekkoRmgkSave/Load), as RMG-K's delta
//                                           saves name an undo history
//   CoreRollbackSampleInput                 this host frame's local pad (port_rmgk_core_begin_frame's argument)
//   CoreRollbackSetInputCallback            stored; port_rmgk_core_fetch_inputs() reads the latched inputs
//   CoreRollbackSetTimesyncScale            stored; port_rmgk_core_timesync_scale() (gameloop.cpp's frame wait)
//   CoreRollbackExecute                     keeps rmgk_gekko's begin/end-frame callbacks for Sloppi's port loop,
//                                           which owns the frames, and returns at once
//   CoreGetCurrentFrameCount                the session tick (syNetInputGetTick)
//   CoreSettings*                           env vars for the three rollback diagnostics, otherwise defaults
//   CoreSetError / CoreAddCallbackMessage   port_log
//   gekko_default_adapter                   the fork's asio adapter is not built (GEKKONET_NO_ASIO: the bundled asio
//                                           1.38 lacks address::from_string). It returns the adapter the match
//                                           handed over (Sloppi's punched/relayed socket or direct UDP, inside the
//                                           test latency/loss wrapper), translating peer addresses both ways
//   gekko_create / destroy                  the core's calls are routed here (srd_rmgk_rename.h) to keep the
//                                           session pointer
//   gekko_update_session (both forms)       routed here too: a frame's checksum is filled in before the update that
//                                           sends it, snapshot or not (FillChecksums), and the update's desync and
//                                           disconnect events are read (ReadSessionEvents)
//                                           A long wait hands the host frame back from here (WaitTurn)
//   gekko_network_poll                      routed here too: a poll can also find a player gone
//   gekko_set_disconnect_timeout            routed here too: Sloppi's own timeout (kDropTimeoutMs)
//   everything else                         logged stubs
//
// Match flow: netplay_gekko.cpp's port_netplay_session_start calls port_rmgk_core_session_start, which starts
// a lobby-style session (one remote per seat, legacy endpoints) and calls rmgk_gekko::execute() once to collect the
// frame callbacks. Each host frame netgekko.c calls port_rmgk_core_begin_frame, runs the tick, and calls
// port_rmgk_core_end_frame at the next tick boundary.
//
// Built only into the srd_rmgk_core library (SRD_RMGK_CORE_LIB, CMake option SRD_RMGK_CORE). The port/*.cpp glob
// also compiles this file into the exe; there it is empty.

#if defined(SRD_RMGK_CORE_LIB)

#include "rmgk_gekko.hpp"

#include "Callback.hpp"
#include "Emulation.hpp"
#include "Error.hpp"
#include "Library.hpp"
#include "NetplaySave.hpp"
#include "Plugins.hpp"
#include "PreciseWait.hpp"
#include "RollbackNetcode.hpp"
#include "Settings.hpp"

#include <gekkonet.h> // the fork's, renamed by srd_rmgk_rename.h
#include "log_peer.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

extern "C" {
void port_log(const char *fmt, ...);
unsigned int syNetInputGetTick(void);
/* decomp/src/sys/netgekko.c */
int syNetGekkoRmgkSave(int frame, unsigned int *checksum, int *key_out);
unsigned int syNetGekkoRmgkChecksum(int frame);
int syNetGekkoRmgkLoad(int key);
int syNetGekkoRmgkResimTick(void);
void syNetGekkoNoteDesync(int frame);
int syNetGekkoLeaveIsHeld(void);
void port_service_thread_park(void);   /* port/stubs/n64_stubs.c */
int port_coroutine_in_coroutine(void); /* port/coroutine.h */
}

// The fork's own entry points, which srd_rmgk_rename.h points rmgk_gekko.cpp's calls away from.
extern "C" bool SrdRmgk_gekko_create(GekkoSession **session, GekkoSessionType session_type);
extern "C" bool SrdRmgk_gekko_destroy(GekkoSession **session);
extern "C" GekkoSessionEvent **SrdRmgk_gekko_session_events(GekkoSession *session, int *count);
extern "C" void SrdRmgk_gekko_set_disconnect_timeout(GekkoSession *session, unsigned int timeout_ms);
extern "C" void SrdRmgk_gekko_network_poll(GekkoSession *session);
extern "C" GekkoGameEvent **SrdRmgk_gekko_update_session(GekkoSession *session, int *count);
extern "C" GekkoGameEvent **SrdRmgk_gekko_update_session_with_input_wait(GekkoSession *session, int *count,
                                                                         GekkoInputWait wait, void *context);
extern "C" int SrdRmgk_gekko_add_actor(GekkoSession *session, GekkoPlayerType player_type, GekkoNetAddress *addr);
extern "C" void SrdRmgk_gekko_set_local_delay(GekkoSession *session, int player, unsigned char delay);
extern "C" void SrdRmgk_gekko_add_local_input(GekkoSession *session, int player, void *input);
extern "C" int port_netplay_allow_delay0(void); /* netplay_gekko.cpp: the player's "delay 0 in gameplay" setting */

namespace {

// A saved state is this token; the snapshot itself stays in netrollback.c's ring (SYNETRB_RING = 20 keys, more than
// RMG-K's prediction window + 1). Like an RMG-K delta state, it loads only in this process.
struct SrdRmgkStateToken {
    std::uint32_t magic;
    std::int32_t key;
    std::uint32_t valid; // 0: netrollback.c refused the snapshot (a fiber thread lived); loading it is fatal
};
constexpr std::uint32_t kTokenMagic = 0x32425253u; // "SRB2"
constexpr int kSnapshotRing = 20;

// A player heard nothing from for this long mid-battle has left, and the match ends. RMG-K waits 30 s, because its lobby
// server reports drops and the timeout is only a fallback there; here nothing else notices, and the game stands still for
// all of it. The same limit covers a player whose own game stands still (a dragged window, a very slow load).
constexpr unsigned int kDropTimeoutMs = 10000;
constexpr unsigned int kLoadDropTimeoutMs = 30000; // while a battle's first stage may load: port_rmgk_core_remote_ready decides
unsigned int sDropTimeoutMs = kDropTimeoutMs;      // what the core asked for, at most kDropTimeoutMs

CoreRollbackInputCallback sInputCallback = nullptr;
m64p_rollback_execute_callbacks sFrameCallbacks{};
bool sHaveFrameCallbacks = false;
std::uint32_t sLocalInput = 0;
GekkoSession *sCoreSession = nullptr;
std::atomic<unsigned> sDesyncs{0};
bool sSessionActive = false;
std::uint32_t sSessionStarts = 0; // Per-session state elsewhere resets when this moves
int sLocalHandle = -1;             // This peer's GekkoNet actor and its current local delay
int sCurrentDelay = -1;
bool sInGameplay = false;          // netgekko.c: the tick runs in GO with rollback (window R)
bool sMayLeave = false; // the wait at the start of a battle has gone on so long that this player may end it
bool sAllConnected = false; // GekkoNet has started this session: every player's copy has answered
bool sPeerLeft = false; // a remote seat disconnected: Sloppi ends the match (a lobby session would play on without it)
std::atomic<double> sTimesyncScale{1.0};
int sInputPlayers = 0;
bool sDeterministic = false;
bool sVerboseStats = false;
int sFrameOutput = -1;
CoreRollbackRunFrameStats sLastRunFrame;
std::mutex sAllocMutex;
std::unordered_set<unsigned char *> sAllocated;

// The checksums peers compare to find a desync. rmgk_gekko skips the save hook for a frame no rollback can need any more
// (on a good link that is nearly every frame) and writes checksum 0 for it, though GekkoNet asks for the checksum of a
// skipped snapshot too (gekkonet.h, state_optional). So the shim keeps each save event's checksum address and fills in
// the frame's own value before the next update, which is what sends them. By then the frame has run, and so has any
// resimulation of it: that makes a new save event, and the value is taken again.
struct FrameChecksum {
    int frame = 0;
    unsigned int value = 0;
    bool pending = false;
};
std::unordered_map<unsigned int *, FrameChecksum> sChecksums; // by address: one per slot of GekkoNet's state ring

void FillChecksums(GekkoSession *session) {
    if (session != sCoreSession) return;
    for (auto &[out, sum] : sChecksums) {
        if (sum.pending) {
            sum.value = syNetGekkoRmgkChecksum(sum.frame);
            sum.pending = false;
        }
        *out = sum.value; // every time: a deferred save writes 0 here after the update that asked for it
    }
}

GekkoGameEvent **NoteChecksums(GekkoSession *session, GekkoGameEvent **events, const int *count) {
    for (int i = 0; session == sCoreSession && events != nullptr && i < *count; ++i)
        if (events[i] != nullptr && events[i]->type == GekkoSaveEvent && events[i]->data.save.checksum != nullptr)
            sChecksums[events[i]->data.save.checksum] = {events[i]->data.save.frame, 0, true};
    return events;
}

// What the last update reported, or (after_poll) a disconnect a network poll found since. rmgk_gekko itself reads these
// only while one of its debug logs is on, and the next update clears them.
void ReadSessionEvents(GekkoSession *session, bool after_poll = false) {
    if (session != sCoreSession) return;
    int count = 0;
    GekkoSessionEvent **events = SrdRmgk_gekko_session_events(session, &count);
    for (int i = 0; events != nullptr && i < count; ++i) {
        const GekkoSessionEvent *ev = events[i];
        if (ev == nullptr) continue;
        if (after_poll && (ev->type != GekkoPlayerDisconnected || sPeerLeft)) continue; // the update's, already read
        if (ev->type == GekkoDesyncDetected) {
            sDesyncs.fetch_add(1);
            port_log("SSB64 Netplay: DESYNC at frame %d (local %08x remote %08x) core=rmgk\n", ev->data.desynced.frame,
                     ev->data.desynced.local_checksum, ev->data.desynced.remote_checksum);
            syNetGekkoNoteDesync(ev->data.desynced.frame); // logs once per battle
        } else if (ev->type == GekkoPlayerDisconnected) {
            sPeerLeft = true;
            port_log("SSB64 Netplay: player %d disconnected (rmgk core)\n", ev->data.disconnected.handle + 1);
        } else if (ev->type == GekkoSessionStarted) {
            sAllConnected = true;
            sMayLeave = false;
            port_log("SSB64 Netplay: session started (rmgk core)\n");
        }
    }
}

// How long this session has waited for another player's input. rmgk_gekko's begin_frame waits in a loop of its own and
// returns only with a frame, so nothing would pump the window or draw meanwhile. Past kWaitShownMs each turn of that loop
// hands the host frame back to the port's main loop (the game runs in a coroutine), which handles the window, draws the
// last picture with the message (netplay_wait_overlay.cpp) and resumes here. The simulation stays inside its input read
// and every other game thread stands still, as they did in the core's own wait. Shorter waits keep the core's own fine-grained loop.
constexpr int kWaitShownMs = 1000;
std::chrono::steady_clock::time_point sWaitSince;
bool sWaitShown = false;

int WaitedMs() {
    if (sWaitSince == std::chrono::steady_clock::time_point{}) return 0;
    return (int)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - sWaitSince)
        .count();
}

void NoteWait(bool waiting) {
    if (waiting) {
        if (sWaitSince == std::chrono::steady_clock::time_point{}) sWaitSince = std::chrono::steady_clock::now();
        if (!sWaitShown && WaitedMs() >= kWaitShownMs) {
            sWaitShown = true;
            port_log("SSB64 RMGK core: waiting for another player at tick %u\n", syNetInputGetTick());
        }
        return;
    }
    if (sWaitShown)
        port_log("SSB64 RMGK core: the wait ended after %d ms at tick %u\n", WaitedMs(), syNetInputGetTick());
    sWaitSince = {};
    sWaitShown = false;
}

// How long a player's copy may be silent before the match ends without it, how long before this player may end it by holding
// B for a second, and the most that one look at the clock may add (a game that was busy itself heard nobody).
constexpr auto kLoadPeerTimeout = std::chrono::seconds(25), kHoldPeerTimeout = std::chrono::seconds(8);
constexpr auto kLeaveHeldFor = std::chrono::seconds(1);
constexpr auto kLongestStep = std::chrono::milliseconds(100);
std::chrono::steady_clock::time_point sHeardAt[4]; // by seat; the longest silence tells how close a match came to
int sLongestSilenceMs = 0;                         // kDropTimeoutMs
std::string sPeerCore[4];                          // by 0-based seat: the core's name for the peer

// The wait for a session to start. ROOMS, Direct IP and tournament games start one with every battle, after loading the stage,
// so a slow PC answers late, and one whose game died there never does. GekkoNet's own limit counts only players it has
// heard before; here nothing would ever end the wait. A player who left the wait takes the match along for everybody.
struct FirstWait {
    std::chrono::steady_clock::time_point asked, heard[4];
    std::chrono::steady_clock::duration silent[4]{}, leaveHeld{};
} sFirst;

bool FirstWaitIsOver() {
    if (sPeerLeft) return true;
    const auto now = std::chrono::steady_clock::now();
    const auto step = std::min<std::chrono::steady_clock::duration>(now - sFirst.asked, kLongestStep);
    sFirst.asked = now;
    std::chrono::steady_clock::duration longest{};
    for (int seat = 0; seat < 4; ++seat) {
        if (sPeerCore[seat].empty()) continue;
        sFirst.silent[seat] = sHeardAt[seat] == sFirst.heard[seat] ? sFirst.silent[seat] + step : step;
        sFirst.heard[seat] = sHeardAt[seat];
        longest = std::max(longest, sFirst.silent[seat]);
    }
    sMayLeave = longest > kHoldPeerTimeout;
    sFirst.leaveHeld = sMayLeave && syNetGekkoLeaveIsHeld() != 0 ? sFirst.leaveHeld + step : std::chrono::steady_clock::duration{};
    const bool leaves = sFirst.leaveHeld > kLeaveHeldFor;
    if (!leaves && longest <= kLoadPeerTimeout) return false;
    sPeerLeft = true;
    if (leaves) port_log("SSB64 Netplay: this player ended the wait for the other player\n");
    else
        port_log("SSB64 Netplay: a player's game has not answered for %d s at the start; treating it as a disconnect\n",
                 (int)std::chrono::seconds(kLoadPeerTimeout).count());
    return true;
}

// After an update inside begin_frame's loop: count 0 = nothing to run, the loop turns again.
void WaitTurn(GekkoSession *session, const int *count) {
    if (session != sCoreSession) return;
    if (*count == 0 && !sAllConnected && FirstWaitIsOver()) {
        sMayLeave = false;
        // The loop drops these next, and then has nobody to wait for: the session starts, and begin_frame returns its first
        // frame, which port_rmgk_core_begin_frame doesn't run (sPeerLeft). (request_stop works only inside execute.)
        for (int seat = 0; seat < 4; ++seat)
            if (!sPeerCore[seat].empty()) rmgk_gekko::request_disconnect_player(seat + 1);
    }
    NoteWait(*count == 0 && !sPeerLeft);
    if (sWaitShown && port_coroutine_in_coroutine() != 0) port_service_thread_park();
}

bool EnvFlag(const char *name) {
    const char *v = std::getenv(name);
    return v != nullptr && v[0] != '\0' && v[0] != '0';
}

void LogOnce(std::atomic<bool> &done, const char *what) {
    if (!done.exchange(true)) port_log("SSB64 RMGK core: %s (stub)\n", what);
}

bool SaveToken(CoreRollbackState &state, unsigned char *buffer, int capacity, int frame) {
    if (buffer == nullptr || capacity < (int)sizeof(SrdRmgkStateToken)) {
        CoreSetError("rmgk shim: state buffer too small for a snapshot token");
        return false;
    }
    unsigned int checksum = 0;
    int key = 0;
    const int saved = syNetGekkoRmgkSave(frame, &checksum, &key);
    if (saved < 0) return false; // netgekko.c has ended the match
    // As netgekko.c's legacy loop: a refused snapshot is recorded, and only loading it is fatal.
    const SrdRmgkStateToken token{kTokenMagic, key, saved > 0 ? 1u : 0u};
    std::memcpy(buffer, &token, sizeof token);
    state.buffer = buffer;
    state.len = (int)sizeof token;
    state.checksum = (int)checksum; // the netsync Full hash every 30 ticks, 0 otherwise: what peers compare
    state.frame = frame;
    return true;
}

} // namespace

// ---- RollbackNetcode.hpp ----

bool CoreRollbackSaveGameState(CoreRollbackState &state, int frame) {
    auto *buffer = static_cast<unsigned char *>(std::malloc(sizeof(SrdRmgkStateToken)));
    if (buffer == nullptr) return false;
    if (!SaveToken(state, buffer, (int)sizeof(SrdRmgkStateToken), frame)) {
        std::free(buffer);
        return false;
    }
    std::lock_guard<std::mutex> lock(sAllocMutex);
    sAllocated.insert(buffer);
    return true;
}

bool CoreRollbackSaveGameStateInto(CoreRollbackState &state, unsigned char *buffer, int capacity, int frame) {
    return SaveToken(state, buffer, capacity, frame);
}

bool CoreRollbackSaveFullStateInto(CoreRollbackState &, unsigned char *, int, int) {
    // A full state crosses machines (spectate keyframe, late join, user save). Sloppi has no portable snapshot yet.
    static std::atomic<bool> logged{false};
    LogOnce(logged, "CoreRollbackSaveFullStateInto: no portable full state; keyframes and late join are off");
    return false;
}

bool CoreRollbackStartDeltaSaves(int maxFrames) {
    return maxFrames >= 1 && maxFrames <= kSnapshotRing;
}

void CoreRollbackStopDeltaSaves(void) {}

bool CoreRollbackSaveDeltaStateInto(CoreRollbackState &state, unsigned char *buffer, int capacity, int frame) {
    return SaveToken(state, buffer, capacity, frame);
}

bool CoreRollbackLoadGameState(const CoreRollbackState &state) {
    SrdRmgkStateToken token{};
    if (state.buffer == nullptr || state.len != (int)sizeof token) {
        CoreSetError("rmgk shim: load of a state that is not a snapshot token");
        return false;
    }
    std::memcpy(&token, state.buffer, sizeof token);
    if (token.magic != kTokenMagic) {
        CoreSetError("rmgk shim: load of a state with a bad token");
        return false;
    }
    if (token.valid == 0) {
        CoreSetError("rmgk shim: load of tick " + std::to_string(token.key) + ", whose snapshot was refused");
        return false;
    }
    return syNetGekkoRmgkLoad(token.key) != 0;
}

bool CoreRollbackLoadGameStateDeferred(const CoreRollbackState &state) {
    // Sloppi loads between ticks, never inside one, so there is nothing to defer.
    return CoreRollbackLoadGameState(state);
}

void CoreRollbackFreeGameState(CoreRollbackState &state) {
    std::lock_guard<std::mutex> lock(sAllocMutex);
    auto it = sAllocated.find(state.buffer);
    if (it != sAllocated.end()) {
        std::free(*it);
        sAllocated.erase(it);
    }
    state.buffer = nullptr;
    state.len = 0;
}

bool CoreRollbackAdvanceFrame(void) {
    return CoreRollbackRunFrame(CoreFrameOutput_All);
}

bool CoreRollbackSampleInput(void *values, int size, int players) {
    // One local seat: this host frame's pad, packed by netgekko.c (buttons, stick x, stick y).
    if (values == nullptr || size != (int)sizeof(std::uint32_t) || players < 1) return false;
    std::memset(values, 0, (size_t)size * (size_t)players);
    std::memcpy(values, &sLocalInput, sizeof sLocalInput);
    return true;
}

bool CoreRollbackSetInputCallback(CoreRollbackInputCallback callback) {
    sInputCallback = callback;
    return true;
}

bool CoreRollbackSetInputPlayers(int players) {
    sInputPlayers = players;
    return players >= 1 && players <= 4;
}

bool CoreRollbackSetDeterministic(bool enabled) {
    sDeterministic = enabled; // Sloppi's sim is deterministic either way.
    return true;
}

bool CoreRollbackSetVerboseStats(bool enabled) {
    sVerboseStats = enabled;
    return true;
}

bool CoreRollbackSetTimesyncScale(double scale) {
    // gameloop.cpp's PortPushFrame reads it through port_rmgk_core_timesync_scale().
    sTimesyncScale.store(scale, std::memory_order_relaxed);
    return true;
}

bool CoreRollbackExecute(m64p_rollback_execute_callbacks &callbacks) {
    // RMG-K's emulator owns its frame loop and calls these back per frame. Sloppi's port loop owns the frames: keep
    // them for port_rmgk_core_begin_frame / end_frame and return. (execute() leaves its present pacer off, as Sloppi
    // paces its own presents.)
    sFrameCallbacks = callbacks;
    sHaveFrameCallbacks = callbacks.begin_frame != nullptr && callbacks.end_frame != nullptr;
    return sHaveFrameCallbacks;
}

bool CoreRollbackRunFrame(int flags) {
    // rmgk_gekko runs only hidden frames here (rolled-back advances; runahead is 0). The visible frame is the port
    // loop's own tick, after begin_frame returns.
    if ((flags & CoreFrameOutput_Video) != 0) {
        CoreSetError("rmgk shim: a visible core frame; Sloppi's port loop runs those");
        return false;
    }
    const auto begin = std::chrono::steady_clock::now();
    if (syNetGekkoRmgkResimTick() == 0) return false;
    sLastRunFrame = CoreRollbackRunFrameStats{};
    sLastRunFrame.totalUs = (uint64_t)std::chrono::duration_cast<std::chrono::microseconds>(
                                std::chrono::steady_clock::now() - begin)
                                .count();
    sLastRunFrame.outputFlags = flags;
    return true;
}

bool CoreRollbackGetRunFrameStats(CoreRollbackRunFrameStats &stats) {
    stats = sLastRunFrame;
    return true;
}

// ---- Emulation.hpp ----

int CoreGetCurrentFrameCount(void) { return (int)syNetInputGetTick(); }

void CoreSetFrameOutput(int flags) { sFrameOutput = flags; }

// ---- Error.hpp, Callback.hpp ----

void CoreSetError(std::string error) { port_log("SSB64 RMGK core: error: %s\n", error.c_str()); }

void CoreAddCallbackMessage(CoreDebugMessageType type, std::string message) {
    // TODO: Info/Warning/Error as a toast.
    port_log("SSB64 RMGK core: [%d] %s\n", (int)type, message.c_str());
}

// ---- Library.hpp ----

std::filesystem::path CoreGetLibraryDirectory(void) {
    const char *dir = std::getenv("SSB64_RMGK_DIR");
    if (dir != nullptr && dir[0] != '\0') return std::filesystem::path(dir);
    std::error_code ec;
    auto cwd = std::filesystem::current_path(ec);
    return ec ? std::filesystem::path(".") : cwd;
}

// ---- Settings.hpp ----

bool CoreSettingsSectionExists(std::string) { return false; }

bool CoreSettingsGetBoolValue(SettingsID id, std::string) {
    switch (id) {
    case SettingsID::Rollback_PacingTrace: return EnvFlag("SSB64_RMGK_PACING_TRACE");
    case SettingsID::Rollback_StallDiagnostics: return EnvFlag("SSB64_RMGK_STALL_LOG");
    case SettingsID::Rollback_VerboseStats: return EnvFlag("SSB64_RMGK_VERBOSE");
    default: return false;
    }
}

int CoreSettingsGetIntValue(SettingsID, std::string) { return 0; }

std::string CoreSettingsGetStringValue(SettingsID, std::string) { return std::string(); }

// ---- Plugins.hpp ----

bool CorePluginsGetCurrent(CorePluginType type, CorePlugin &plugin) {
    plugin = CorePlugin{};
    plugin.Type = type;
    plugin.File = "sloppi64";
    plugin.Name = "Sloppi64 native";
    return true;
}

bool CorePluginsGfxRdramWritesTracked(void) { return true; }

bool CorePluginsSetGfxSkipHiddenRendering(bool) { return false; } // hidden frames already skip the draw

InputPadScheduleFn CoreGetInputPadSchedule(void) { return nullptr; }
InputPadStateAgeFn CoreGetInputPadStateAge(void) { return nullptr; }
InputArmPadSamplesFn CoreGetInputArmPadSamples(void) { return nullptr; }
RaphnetArmHintFn CoreGetRaphnetArmHint(void) { return nullptr; }
RaphnetArmPadSamplesFn CoreGetRaphnetArmPadSamples(void) { return nullptr; }
bool CoreRaphnetAutoUsesCache(void) { return false; }
bool CoreHasRaphnetLatencyWarning(void) { return false; }

// ---- NetplaySave.hpp ----

void CoreNetplaySaveTrackReset(void) {}
void CoreNetplaySaveTrackStateSaved(int) {}
void CoreNetplaySaveTrackEndFrame(int) {}
void CoreNetplaySaveTrackSessionEnd(int) {}
std::uint32_t CoreGetNetplayExtraRam(void) { return 0; }

// ---- PreciseWait.hpp ----

namespace rmgk::timing {
void PreciseWaitFor(std::chrono::microseconds duration, std::chrono::microseconds spin) {
    const auto deadline = std::chrono::steady_clock::now() + duration;
    if (duration > spin) std::this_thread::sleep_for(duration - spin);
    while (std::chrono::steady_clock::now() < deadline) std::this_thread::yield();
}
} // namespace rmgk::timing

// ---- gekkonet.h: the default adapter (the fork lib is built with GEKKONET_NO_ASIO) ----
//
// The core names a legacy-endpoint peer "ip:port" (LobbyRemotePeer). Sloppi's adapters name peers their own way
// ("sloppi_peer", a slot key, or the Direct IP "host:port"), so each seat gets a placeholder endpoint 10.83.0.<seat>
// here and the wrapper translates on the way out and in. The handed-over adapter has upstream GekkoNet's struct
// layout, which the fork shares field for field.

namespace {

struct UpstreamAddress {
    void *data;
    unsigned int size;
};
struct UpstreamResult {
    UpstreamAddress addr;
    unsigned int data_len;
    void *data;
};
struct UpstreamAdapter {
    void (*send_data)(UpstreamAddress *addr, const char *data, int length);
    UpstreamResult **(*receive_data)(int *length);
    void (*free_data)(void *data_ptr);
};
static_assert(sizeof(UpstreamAddress) == sizeof(GekkoNetAddress) && sizeof(UpstreamResult) == sizeof(GekkoNetResult),
              "the fork's adapter structs differ from upstream GekkoNet's");

UpstreamAdapter *sMatchAdapter = nullptr;
std::string sPeerSloppi[4]; // by 0-based seat: the match adapter's name for the peer
std::vector<GekkoNetResult *> sTranslated;

std::string CoreIp(int seat) { return "10.83.0." + std::to_string(seat + 1); }
unsigned short CorePort(int seat) { return (unsigned short)(7000 + seat); }

void WrapSend(GekkoNetAddress *addr, const char *data, int length) {
    if (sMatchAdapter == nullptr || addr == nullptr || addr->data == nullptr) return;
    const std::string core((const char *)addr->data, addr->size);
    for (int seat = 0; seat < 4; ++seat) {
        if (sPeerCore[seat].empty() || sPeerCore[seat] != core) continue;
        UpstreamAddress out{(void *)sPeerSloppi[seat].data(), (unsigned int)sPeerSloppi[seat].size()};
        sMatchAdapter->send_data(&out, data, length);
        return;
    }
}

GekkoNetResult **WrapReceive(int *length) {
    sTranslated.clear();
    int n = 0;
    UpstreamResult **in = sMatchAdapter != nullptr ? sMatchAdapter->receive_data(&n) : nullptr;
    for (int i = 0; in != nullptr && i < n; ++i) {
        UpstreamResult *r = in[i];
        if (r == nullptr) continue;
        const std::string from((const char *)r->addr.data, r->addr.size);
        int seat = -1;
        for (int s = 0; s < 4 && seat < 0; ++s)
            if (!sPeerSloppi[s].empty() && sPeerSloppi[s] == from) seat = s;
        // Direct IP plays on the lobby's port. A player whose game died and who is back in the lobby (netplay_lobby.cpp) sends
        // from the same address, but that is no sign of life in this match.
        if (r->data_len >= 4 && std::memcmp(r->data, "SRNL", 4) == 0) seat = -1;
        if (seat < 0) { // not a seat of this match
            sMatchAdapter->free_data(r->addr.data);
            sMatchAdapter->free_data(r->data);
            sMatchAdapter->free_data(r);
            continue;
        }
        const auto now = std::chrono::steady_clock::now();
        if (sHeardAt[seat] != std::chrono::steady_clock::time_point{})
            sLongestSilenceMs = std::max(
                sLongestSilenceMs,
                (int)std::chrono::duration_cast<std::chrono::milliseconds>(now - sHeardAt[seat]).count());
        sHeardAt[seat] = now;
        // Swap the address for the core's name of the seat; the payload and the result struct pass through, and
        // the core frees all three through WrapFree.
        const std::string &core = sPeerCore[seat];
        void *name = std::malloc(core.size());
        if (name == nullptr) {
            sMatchAdapter->free_data(r->addr.data);
            sMatchAdapter->free_data(r->data);
            sMatchAdapter->free_data(r);
            continue;
        }
        std::memcpy(name, core.data(), core.size());
        sMatchAdapter->free_data(r->addr.data);
        r->addr.data = name;
        r->addr.size = (unsigned int)core.size();
        sTranslated.push_back(reinterpret_cast<GekkoNetResult *>(r));
    }
    if (length != nullptr) *length = (int)sTranslated.size();
    return sTranslated.data();
}

void WrapFree(void *data_ptr) {
    // Sloppi's adapters (sloppi_adapter.cpp, the test wrapper, upstream's asio adapter) allocate with std::malloc,
    // as the address copies above do.
    std::free(data_ptr);
}

GekkoNetAdapter sWrapAdapter{WrapSend, WrapReceive, WrapFree};

} // namespace

GekkoNetAdapter *gekko_default_adapter(unsigned short port) {
    // rmgk_gekko catches std::exception around this call and fails the session start cleanly.
    if (sMatchAdapter == nullptr)
        throw std::runtime_error("rmgk shim: no match adapter for port " + std::to_string(port));
    return &sWrapAdapter;
}

bool gekko_default_adapter_destroy() { return true; } // the match's owner (netplay_gekko.cpp) closes its adapter

// ---- the core's session calls, routed here by srd_rmgk_rename.h ----

bool SrdRmgkShim_gekko_create(GekkoSession **session, GekkoSessionType session_type) {
    sChecksums.clear();
    const bool ok = SrdRmgk_gekko_create(session, session_type);
    sCoreSession = (ok && session != nullptr) ? *session : nullptr;
    return ok;
}

int SrdRmgkShim_gekko_add_actor(GekkoSession *session, GekkoPlayerType player_type, GekkoNetAddress *addr) {
    const int handle = SrdRmgk_gekko_add_actor(session, player_type, addr);
    if (player_type == GekkoLocalPlayer && handle >= 0) sLocalHandle = handle;
    return handle;
}

void SrdRmgkShim_gekko_set_local_delay(GekkoSession *session, int player, unsigned char delay) {
    if (player == sLocalHandle) sCurrentDelay = delay;
    SrdRmgk_gekko_set_local_delay(session, player, delay);
}

bool SrdRmgkShim_gekko_destroy(GekkoSession **session) {
    if (session != nullptr && *session == sCoreSession) {
        sCoreSession = nullptr;
        sChecksums.clear(); // they point into the session
    }
    return SrdRmgk_gekko_destroy(session);
}

void SrdRmgkShim_gekko_set_disconnect_timeout(GekkoSession *session, unsigned int timeout_ms) {
    sDropTimeoutMs = timeout_ms == 0 ? 0 : std::min(timeout_ms, kDropTimeoutMs);
    SrdRmgk_gekko_set_disconnect_timeout(session, sDropTimeoutMs);
}

void SrdRmgkShim_gekko_network_poll(GekkoSession *session) {
    SrdRmgk_gekko_network_poll(session);
    ReadSessionEvents(session, true);
}

GekkoGameEvent **SrdRmgkShim_gekko_update_session(GekkoSession *session, int *count) {
    FillChecksums(session);
    GekkoGameEvent **events = SrdRmgk_gekko_update_session(session, count);
    ReadSessionEvents(session);
    WaitTurn(session, count);
    return NoteChecksums(session, events, count);
}

GekkoGameEvent **SrdRmgkShim_gekko_update_session_with_input_wait(GekkoSession *session, int *count, GekkoInputWait wait,
                                                                  void *context) {
    FillChecksums(session);
    GekkoGameEvent **events = SrdRmgk_gekko_update_session_with_input_wait(session, count, wait, context);
    ReadSessionEvents(session);
    WaitTurn(session, count);
    return NoteChecksums(session, events, count);
}

// ---- Sloppi side ----

extern "C" {

// N3: the RMG-K core is the default on a SRD_RMGK_CORE build. SSB64_NET_CORE=legacy selects the legacy GekkoNet session
// (any other value, or none, is RMG-K). Both peers must agree: the core is folded into the build id.
int port_netplay_core_is_rmgk(void) {
    static const int selected = [] {
        const char *v = std::getenv("SSB64_NET_CORE");
        return (v != nullptr && std::strcmp(v, "legacy") == 0) ? 0 : 1;
    }();
    return selected;
}

// The inputs rmgk_gekko latched for the tick being run (the visible frame, or a resimulated one), through its input
// callback. 1 when they were there.
int port_rmgk_core_fetch_inputs(void *values, int size, int players) {
    return sInputCallback != nullptr ? sInputCallback(values, size, players) : 0;
}

double port_rmgk_core_timesync_scale(void) {
    return sSessionActive ? sTimesyncScale.load(std::memory_order_relaxed) : 1.0;
}

void port_rmgk_core_session_stop(void);

// Called where Sloppi pairs a match: a log line. The session itself starts at battle start
// (port_rmgk_core_session_start, from netplay_gekko.cpp).
void port_netplay_rmgk_core_note_match(const char *mode, int slot, const char *peer_host, int peer_port, int delay,
                                       int prediction) {
    if (port_netplay_core_is_rmgk() == 0) return;
    port_log("SSB64 RMGK core: selected for match mode=%s slot=%d peer=%s:%d delay=%d prediction=%d\n",
             mode != nullptr ? mode : "", slot, LogPeer(peer_host).c_str(), peer_port, delay, prediction);
}

// players 2-4; local_player and addresses are 0-based by seat (addresses[local_player] is unused); adapter is the
// upstream GekkoNetAdapter the legacy session would have used. Returns 1 when the core's session is up.
int port_rmgk_core_session_start(int players, int local_player, const char *const *addresses, int delay,
                                 int prediction, void *adapter) {
    if (sSessionActive) port_rmgk_core_session_stop();
    if (players < 2 || players > 4 || local_player < 0 || local_player >= players || addresses == nullptr ||
        adapter == nullptr)
        return 0;
    sMatchAdapter = static_cast<UpstreamAdapter *>(adapter);
    std::vector<LobbyRemotePeer> remotes;
    for (int seat = 0; seat < 4; ++seat) {
        sPeerSloppi[seat].clear();
        sPeerCore[seat].clear();
        if (seat >= players || seat == local_player) continue;
        if (addresses[seat] == nullptr || addresses[seat][0] == '\0') {
            port_log("SSB64 RMGK core: no address for seat %d\n", seat + 1);
            sMatchAdapter = nullptr;
            return 0;
        }
        sPeerSloppi[seat] = addresses[seat];
        sPeerCore[seat] = CoreIp(seat) + ":" + std::to_string(CorePort(seat));
        LobbyRemotePeer peer;
        peer.slot = seat + 1;
        peer.userId = 0;
        peer.ip = CoreIp(seat);
        peer.port = CorePort(seat);
        remotes.push_back(peer);
    }
    // A delay of 0 would let a held tick (netgekko.c, outside GO) wait on an input the peer adds only once it has
    // ours for the same frame: keep at least 1.
    const int clampedDelay = std::clamp(delay, 1, 10);
    sLocalInput = 0;
    sPeerLeft = sMayLeave = sAllConnected = false;
    sFirst = {};
    NoteWait(false);
    for (auto &at : sHeardAt) at = {};
    sLongestSilenceMs = 0;
    sDesyncs.store(0);
    sHaveFrameCallbacks = false;
    sLocalHandle = -1;
    sCurrentDelay = -1;
    sInGameplay = false;
    rmgk_gekko::clear_external_socket();
    if (!rmgk_gekko::start_lobby_session("Sloppi64", players, (int)sizeof(std::uint32_t), local_player + 1, 0,
                                         remotes.data(), (int)remotes.size(), clampedDelay, prediction)) {
        port_log("SSB64 RMGK core: start_lobby_session failed\n");
        rmgk_gekko::close_session();
        sMatchAdapter = nullptr;
        return 0;
    }
    rmgk_gekko::execute(); // hands its frame callbacks to CoreRollbackExecute and returns
    if (!sHaveFrameCallbacks || sCoreSession == nullptr) {
        port_log("SSB64 RMGK core: no frame callbacks or no session after execute()\n");
        rmgk_gekko::close_session();
        sMatchAdapter = nullptr;
        return 0;
    }
    sTimesyncScale.store(1.0);
    sSessionActive = true;
    ++sSessionStarts;
    port_log("SSB64 RMGK core: session up: seat %d of %d, delay %d, prediction %d\n", local_player + 1, players,
             clampedDelay, prediction);
    return 1;
}

void port_rmgk_core_session_stop(void) {
    if (!sSessionActive) return;
    NoteWait(false);
    port_log("SSB64 RMGK core: longest silence from a player %d ms\n", sLongestSilenceMs);
    rmgk_gekko::request_stop();
    rmgk_gekko::close_session();
    rmgk_gekko::clear_core_input_callback();
    sSessionActive = false;
    sHaveFrameCallbacks = false;
    sCoreSession = nullptr;
    sMatchAdapter = nullptr;
    sTranslated.clear();
    sTimesyncScale.store(1.0);
    for (auto &name : sPeerSloppi) name.clear();
    for (auto &name : sPeerCore) name.clear();
}

int port_rmgk_core_session_active(void) { return sSessionActive ? 1 : 0; }

// 1 while a wait for another player is long enough to tell the player about.
// 2: and may leave now (port_rmgk_core_remote_ready).
int port_rmgk_core_waiting(void) { return sSessionActive && sWaitShown ? (sMayLeave ? 2 : 1) : 0; }

// One host frame: network, local input, any rollback (through netgekko.c's hooks) and the wait for input. 1: this
// frame's inputs are latched (port_rmgk_core_fetch_inputs); 0: the session ended or failed.
// Input delay from the worst peer's ping, RMG-K's lobby table (RollbackLobbyDialog.cpp:152-160): <= 50 ms 1,
// <= 100 2, <= 150 3, <= 220 4, else 5; unknown keeps the start value. Never below 1 here (default
// delay 1; delay 0 is for gameplay only). The core steps one frame at a time, losslessly. A new value needs the
// same answer three checks running (about 3 s), so a ping near a boundary doesn't flap. SSB64_NETPLAY_AUTO_DELAY=0
// turns it off.
static int AutoDelayFromPing(float avg_ping_ms) {
    if (avg_ping_ms <= 0.0f) return -1;
    if (avg_ping_ms <= 50.0f) return 1;
    if (avg_ping_ms <= 100.0f) return 2;
    if (avg_ping_ms <= 150.0f) return 3;
    if (avg_ping_ms <= 220.0f) return 4;
    return 5;
}

static int sAutoFrames = 0, sAutoCandidate = -1, sAutoAgree = 0, sAutoApplied = -1;
static std::uint32_t sAutoSession = 0;

static void AutoDelayTick(void) {
    static const bool sOff = [] {
        const char *v = std::getenv("SSB64_NETPLAY_AUTO_DELAY");
        return v != nullptr && v[0] == '0';
    }();
    if (sAutoSession != sSessionStarts) {
        sAutoSession = sSessionStarts;
        sAutoFrames = 0;
        sAutoCandidate = -1;
        sAutoAgree = 0;
        sAutoApplied = -1;
    }
    // Delay 0 is for gameplay only. Out of GO it goes back to 1 at once (the hold also copes with a frame or
    // two at 0, see port_rmgk_core_hold_submit).
    if (!sInGameplay && sCurrentDelay == 0 && sAutoApplied != 1) {
        port_log("SSB64 RMGK core: delay 0 -> 1 (leaving gameplay)\n");
        sAutoApplied = 1;
        rmgk_gekko::set_live_local_delay(1);
    }
    if (sOff || ++sAutoFrames % 60 != 0) return;
    RollbackLagStats stats;
    rmgk_gekko::lag_stats(stats);
    float worst = 0.0f;
    for (const RollbackLagPeer &peer : stats.peers)
        if (peer.connected && peer.avgPingMs > worst) worst = peer.avgPingMs;
    int want = AutoDelayFromPing(worst);
    if (want < 0) return;
    // A step down needs a 15% margin under the boundary, so a ping sitting on one (50 ms, say) doesn't flap 1 <-> 2.
    const int current_delay = sCurrentDelay >= 0 ? sCurrentDelay : stats.delay;
    if (want < current_delay) want = std::max(want, AutoDelayFromPing(worst * 1.15f));
    // Default delay 1, a setting allows 0 (in gameplay only, at a ping where 0 is playable).
    if (want == 1 && worst <= 20.0f && sInGameplay && port_netplay_allow_delay0() != 0) want = 0;
    sAutoAgree = (want == sAutoCandidate) ? sAutoAgree + 1 : 1;
    sAutoCandidate = want;
    const int current = current_delay;
    if (sAutoAgree < 3 || want == sAutoApplied || (sAutoApplied < 0 && want == current)) return;
    port_log("SSB64 RMGK core: auto delay %d -> %d (worst avg ping %.1f ms)\n", current, want, worst);
    sAutoApplied = want;
    rmgk_gekko::set_live_local_delay(want);
}

// netgekko.c, each host frame: the tick about to run is gameplay (GO, rollback on) or not.
void port_rmgk_core_set_gameplay(int gameplay) { sInGameplay = gameplay != 0; }

// This peer's current local delay (GekkoNet frames), -1 before the session has one.
int port_rmgk_core_current_delay(void) { return sCurrentDelay; }

// The next battle of an online session starts: an earlier game's desyncs are not this one's.
void port_rmgk_core_new_game(void) {
    port_log("SSB64 RMGK core: longest silence from a player %d ms\n", sLongestSilenceMs);
    sDesyncs.store(0);
}

// netgekko.c's hold: at delay 0 this frame's own input is added only inside begin_frame, after the hold, so two
// held peers would wait on each other. Add it now instead; GekkoNet keeps local inputs strictly in sequence, so
// begin_frame's add for the same frame is dropped (the input added here stands). Returns 1 when it added one.
int port_rmgk_core_hold_submit(std::uint32_t local_input) {
    if (sCoreSession == nullptr || sLocalHandle < 0 || sCurrentDelay != 0) return 0;
    SrdRmgk_gekko_add_local_input(sCoreSession, sLocalHandle, &local_input);
    return 1;
}

int port_rmgk_core_begin_frame(std::uint32_t local_input) {
    if (!sSessionActive || !sHaveFrameCallbacks || sPeerLeft) return 0;
    AutoDelayTick();
    sLocalInput = local_input;
    const int ran = sFrameCallbacks.begin_frame(sFrameCallbacks.user_data);
    return (ran != 0 && !sPeerLeft) ? 1 : 0;
}

void port_rmgk_core_end_frame(void) {
    if (!sSessionActive || !sHaveFrameCallbacks) return;
    sFrameCallbacks.end_frame(sFrameCallbacks.user_data);
}

// The GekkoNet frame whose inputs the last begin_frame latched (runahead is 0, so the last advance).
int port_rmgk_core_visible_frame(void) {
    return sCoreSession != nullptr ? gekko_current_frame(sCoreSession) - 1 : -1;
}

// netgekko.c's hold outside GO: 1 when every remote input for the frame about to run has arrived. Polls the
// network, which also resends our unacknowledged inputs, so a held frame never starves the peer.
// -1: nothing has arrived for kHoldPeerTimeout (above) while held: a peer that left (an online menu's leave, a crash).
// Inputs flow every frame even when a player is idle, so a live peer always moves the confirmed frame.
// Only time spent asking counts, at most kLongestStep per call: a game that loads a stage for seconds hears nobody, and
// the other player, who may load after it, is not gone.
// `loading`: the first ticks of a battle, where the other player's PC may still read the stage from a slow disk. The match
// ends after 25 s instead of 8; from 8 s on this player may end it, as the 8 s would have, by holding B for a second.
int port_rmgk_core_remote_ready(int loading, int leave_held) {
    using Clock = std::chrono::steady_clock;
    static int sLastConfirmed = -2;
    static std::uint32_t sHoldSession = 0;
    static Clock::time_point sLastAsked;
    static Clock::duration sWaited{}, sLeaveHeld{};
    sMayLeave = false;
    if (sCoreSession == nullptr) return 1;
    // The poll has the core's own limit; it reads what has arrived first, so a PC that has just loaded is not caught by it.
    SrdRmgk_gekko_set_disconnect_timeout(sCoreSession, loading != 0 ? kLoadDropTimeoutMs : sDropTimeoutMs);
    gekko_network_poll(sCoreSession);
    if (sPeerLeft) return -1;
    const int confirmed = gekko_confirmed_frame(sCoreSession);
    const auto now = Clock::now();
    const auto step = std::min<Clock::duration>(now - sLastAsked, kLongestStep);
    sLastAsked = now;
    if (confirmed != sLastConfirmed || sHoldSession != sSessionStarts) {
        sLastConfirmed = confirmed;
        sHoldSession = sSessionStarts;
        sWaited = sLeaveHeld = {};
    } else if ((sWaited += step) > kHoldPeerTimeout) {
        sMayLeave = loading != 0;
        sLeaveHeld = leave_held != 0 ? sLeaveHeld + step : Clock::duration{};
        const bool leaves = sMayLeave && sLeaveHeld > kLeaveHeldFor;
        if (!sMayLeave || leaves || sWaited > kLoadPeerTimeout) {
            sMayLeave = false;
            sPeerLeft = true;
            if (leaves) port_log("SSB64 Netplay: this player ended the wait for the other player\n");
            else
                port_log("SSB64 Netplay: nothing from the other player for %d s while held; treating it as a disconnect\n",
                         (int)(loading != 0 ? kLoadPeerTimeout : kHoldPeerTimeout).count());
            return -1;
        }
    }
    const bool ready = confirmed >= gekko_current_frame(sCoreSession);
    if (!ready) NoteWait(true); // a held tick: the host frames go on by themselves
    return ready ? 1 : 0;
}

// Slowest peer's link, the core's rollback counts, live delay, hitches and input wait, and the desyncs seen.
int port_rmgk_core_stats(int *ping_ms, float *avg_ping_ms, float *jitter_ms, float *frames_ahead, int *rollbacks,
                         int *max_rollback, unsigned *desyncs, int *delay, int *stalls, long long *wait_ms) {
    RollbackLagStats stats;
    rmgk_gekko::lag_stats(stats);
    *desyncs = sDesyncs.load();
    *delay = stats.delay;
    *rollbacks = stats.match.rollbacks; // closed seconds of this match
    *max_rollback = std::max(stats.match.maxRollbackFrames, stats.recent.maxRollbackFrames);
    *stalls = stats.match.hitches; // frames shown 2.5 or more frames late
    *wait_ms = stats.match.waitUs / 1000;
    for (const RollbackLagPeer &peer : stats.peers) {
        if (peer.pingMs >= *ping_ms) {
            *ping_ms = peer.pingMs;
            *avg_ping_ms = peer.avgPingMs;
            *jitter_ms = peer.jitterMs;
            *frames_ahead = peer.framesAhead;
        }
    }
    return stats.valid ? 1 : 0;
}

} // extern "C"

#endif // SRD_RMGK_CORE_LIB
