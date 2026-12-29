#include "netplay_telemetry.h"
#include "match_start.h"
#include "port_log.h"
#include "replay_keep.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <vector>
#include <nlohmann/json.hpp>

#ifdef SRD_NETPLAY
#include <gekkonet.h>
#endif
#ifdef _WIN32
#include <io.h>
#include <windows.h>
#endif

namespace netplay::telemetry {
namespace {
using Clock = std::chrono::steady_clock;

// Game-thread state, outside the simulation and its snapshots. The worker gets copies.
struct Session {
    Clock::time_point start;
    int players, slot, rollback;
    bool relayed, recording;
    uint32_t build, firstTick, frames;
    uint64_t pingSum;
    uint32_t pingMax, samples;
    double aheadSum;
    uint32_t speedSamples;       // ticks SampleSpeed saw; shown: the port's own frame counter at the first and last of them
    int firstShown, lastShown;
    Clock::time_point firstAt, lastAt;
    std::string replay, krec;
    nlohmann::json stats;
    bool manual;                 // inputs come from RecordInputs (RMG-K core), not a Gekko recording
    std::vector<uint32_t> ticks; // manual: each tick's inputs, players per tick; a resimulated tick overwrites its own
};
Session game{};

void Put32(uint32_t word) {
    for (int i = 0; i < 4; ++i) game.replay.push_back(static_cast<char>(word >> (8 * i)));
}

bool KrecExportEnabled() {
    const char *flag = std::getenv("SSB64_KREC_EXPORT");
    return flag && std::strcmp(flag, "1") == 0;
}

// RMG-K .krec (KRC1) of the confirmed inputs, so shared krec tools can read Sloppi matches. The layout follows
// RMG-K's recorder: a 400-byte header, then per frame tag 0x12, u16 LE length and
// 4 bytes per player. Our input word is LE {buttons lo, buttons hi, stick x, stick y}; a krec port is
// {stick y, stick x, buttons lo, buttons hi}, with the same N64 button mask. The match starts at battle start,
// not at power-on, so RMG-K's own player cannot replay it.
std::string BuildKrec(const unsigned char *inputs, uint32_t count) {
    std::string out(400, '\0');
    auto text = [&](size_t at, size_t room, const std::string &value) {
        std::memcpy(&out[at], value.data(), std::min(value.size(), room - 1));
    };
    auto put32 = [&](size_t at, uint32_t word) {
        for (int i = 0; i < 4; ++i) out[at + i] = static_cast<char>(word >> (8 * i));
    };
    char app[32];
    std::snprintf(app, sizeof(app), "Sloppi64 %08x", game.build);
    out.replace(0, 4, "KRC1");
    text(4, 127, app);  // byte 131 is RMG-K's flags byte; 0 = no ROM-settings rule
    text(132, 128, "SmashRemix2.0.1 (Sloppi64)");
    put32(260, static_cast<uint32_t>(std::time(nullptr)));
    put32(264, static_cast<uint32_t>(game.slot + 1));
    put32(268, static_cast<uint32_t>(game.players));
    for (int i = 0; i < 4; ++i) text(272 + 32 * i, 32, i < game.players ? "P" + std::to_string(i + 1) : "");
    const uint32_t stride = 4 * game.players;
    out.reserve(out.size() + count * (3 + stride));
    for (uint32_t f = 0; f < count; ++f) {
        out.push_back(0x12);
        out.push_back(static_cast<char>(stride & 0xFF));
        out.push_back(static_cast<char>(stride >> 8));
        for (int q = 0; q < game.players; ++q) {
            const unsigned char *w = inputs + f * stride + 4 * q;
            const char port[4] = {char(w[3]), char(w[2]), char(w[0]), char(w[1])};
            out.append(port, 4);
        }
    }
    return out;
}

// The rest of the replay file after its start: a u32 count of ticks, then each tick's inputs (u32 per player).
// A match that ended before its first tick (a player left or crashed while it loaded) has nothing to watch: no file.
void AddInputs(const unsigned char *inputs, uint32_t count) {
    if (!count) {
        game.replay.clear();
        port_log("SSB64 Sloppi: no replay: the match ended before it began\n");
        return;
    }
    Put32(count);
    game.replay.append(reinterpret_cast<const char *>(inputs), size_t(count) * 4u * size_t(game.players));
    if (KrecExportEnabled()) game.krec = BuildKrec(inputs, count);
}

#ifdef SRD_NETPLAY
uint32_t Read32(const unsigned char *p) {
    return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
}

void FinishReplay(GekkoSession *session) {
    // GekkoNet 14cbd83 GKRP v2, compression and initial state disabled. Its recorder
    // uses the minimum received frame across actors, including on disconnect. Advance
    // events in the game also include predictions and repeated ticks during rollback.
    unsigned int size = 0;
    const auto *p = gekko_stop_recording(session, &size);
    // 9 bytes magic/version/compressed, 21 serialized config bytes, u32 input byte count.
    constexpr uint32_t inputs = 34;
    const uint32_t stride = 4 * game.players;
    if (!p || size < inputs || Read32(p) != 0x474b5250 || Read32(p + 4) != 2 || p[8] ||
        p[9] != game.players || Read32(p + 16) != 4 || Read32(p + 30) > size - inputs ||
        Read32(p + 30) % stride != 0) {
        game.replay.clear();
        port_log("SSB64 Sloppi: unsupported or invalid Gekko recording\n");
        return;
    }
    // Local delay may already have supplied inputs beyond the last played frame.
    AddInputs(p + inputs, std::min(game.frames, Read32(p + 30) / stride));
}
#endif

std::filesystem::path LogPath() {
#ifdef _WIN32
    // Use the actual open game log, including with the launcher's default path.
    const int fd = port_log_get_fd();
    if (fd < 0) return {};
    HANDLE h = reinterpret_cast<HANDLE>(_get_osfhandle(fd));
    std::wstring path(32768, L'\0');
    DWORD length = GetFinalPathNameByHandleW(h, path.data(), (DWORD)path.size(), 0);
    if (length && length < path.size()) return path.substr(0, length);
    return {}; // another window can write the log that the environment names
#else
    const char *pathEnv = std::getenv("SSB64_LOG_PATH");
    return pathEnv ? pathEnv : "";
#endif
}

} // namespace

void Begin(GekkoSession *session, uint32_t build, int players, int slot, int rollback,
           bool relayed, bool record) {
    game = Session{};
    game.start = Clock::now();
    game.build = build;
    game.players = players;
    game.slot = slot;
    game.rollback = rollback;
    game.relayed = relayed;
#ifdef SRD_NETPLAY
    game.recording = record && gekko_start_recording(session, false, true);
#endif
}

// netgekko.c, battle start: the replay file opens with how this battle starts (match_start.h).
extern "C" void port_netplay_telemetry_metadata(uint32_t tick) {
    game.firstTick = tick;
    // The match is timed from here: an online session opens with the character select, and a rematch follows the results.
    // They are no slow frames.
    game.start = Clock::now();
    game.speedSamples = 0;
    game.aheadSum = 0;
    game.firstAt = game.lastAt = game.start;
    game.replay.clear(); // of an earlier match, if this one's session began without Begin
    game.krec.clear();
    if (!game.recording) return;
    MatchStart start;
    std::vector<uint8_t> head;
    if (match_start_capture(start)) head = match_start_write("SLRP", kReplayVersion, start);
    if (head.empty()) port_log("SSB64 Sloppi: no replay for this match: its start could not be saved\n");
    game.replay.assign(head.begin(), head.end());
}

void SamplePing(uint32_t ms) {
    if (!ms) return;
    game.pingSum += ms;
    game.pingMax = std::max(game.pingMax, ms);
    ++game.samples;
}

void SampleSpeed(float ahead, int shown) {
    if (!std::isfinite(ahead)) return;
    game.lastShown = shown;
    game.lastAt = Clock::now();
    if (!game.speedSamples++) game.firstShown = shown, game.firstAt = game.lastAt; // not the loading before it
    game.aheadSum += ahead;
}

void BeginManual(uint32_t build, int players, int slot, int rollback, bool relayed, bool record) {
    Begin(nullptr, build, players, slot, rollback, relayed, false);
    game.manual = true;
    game.recording = record;
}

void RecordInputs(uint32_t tick, const uint32_t *inputs, int players) {
    if (!game.manual || !game.recording || players != game.players || tick < game.firstTick) return;
    const size_t at = size_t(tick - game.firstTick) * size_t(players);
    if (game.ticks.size() < at + size_t(players)) game.ticks.resize(at + size_t(players), 0);
    std::memcpy(game.ticks.data() + at, inputs, sizeof(uint32_t) * size_t(players));
}

void FinishCounts(uint32_t tick, int delay, uint64_t sent, uint64_t dropped, uint32_t rollbacks, float rollback_avg,
                  uint32_t rollback_max, uint32_t stalls) {
    const double seconds = std::chrono::duration<double>(Clock::now() - game.start).count();
    game.frames = tick - game.firstTick;
    game.stats = {
        {"build_id", game.build}, {"player_count", game.players}, {"local_slot", game.slot},
        {"delay", delay}, {"rollback_window", game.rollback}, {"relayed", int(game.relayed)},
        {"frames_played", game.frames}, {"avg_fps", seconds > 0 ? game.frames / seconds : 0.0},
        {"rollbacks", rollbacks}, {"rollback_avg", std::isfinite(rollback_avg) ? rollback_avg : 0.0f},
        {"rollback_max", rollback_max}, {"stalls", stalls}, {"sim_sent", sent}, {"sim_dropped", dropped}
    };
    if (game.samples) {
        game.stats["ping_avg"] = double(game.pingSum) / game.samples;
        game.stats["ping_max"] = game.pingMax;
    }
    const double played = std::chrono::duration<double>(game.lastAt - game.firstAt).count();
    if (played > 0) {
        game.stats["own_fps"] = std::max(0, game.lastShown - game.firstShown) / played;
        game.stats["ahead_avg"] = std::clamp(game.aheadSum / game.speedSamples, -64.0, 64.0);
    }
    if (game.manual && game.recording && game.replay.empty()) game.recording = false; // no start, no replay
    if (game.manual && game.recording) {
        // Every tick here is final: the match ends on confirmed input (netgekko.c holds ticks outside GO).
        const uint32_t count = std::min<uint32_t>(game.frames, uint32_t(game.ticks.size() / size_t(game.players)));
        AddInputs(reinterpret_cast<const unsigned char *>(game.ticks.data()), count);
        game.recording = false;
        game.ticks.clear();
    }
}

void Finish(GekkoSession *session, uint32_t tick, int delay, uint64_t sent, uint64_t dropped) {
#ifdef SRD_NETPLAY
    GekkoRollbackStats rs{};
    gekko_rollback_stats(session, &rs);
    FinishCounts(tick, delay, sent, dropped, rs.total_count, rs.avg_frames, rs.max_frames, rs.total_stalls);
    if (game.recording) {
        const bool started = !game.replay.empty();
        FinishReplay(session);
        if (!started) game.replay.clear();
        game.recording = false;
    }
#endif
}

nlohmann::json Report(const std::string &mode, uint32_t desyncs, uint32_t checkpoint, uint32_t hash) {
    char hex[9];
    std::snprintf(hex, sizeof(hex), "%08x", hash);
    game.stats["mode"] = mode;
    game.stats["desyncs"] = desyncs;
    game.stats["checkpoint_frame"] = checkpoint;
    game.stats["checkpoint_hash"] = hex;
    return game.stats;
}

std::filesystem::path WriteReplay(const std::filesystem::path &folder) {
    const std::string replay = std::move(game.replay), krec = std::move(game.krec);
    game.replay.clear();
    game.krec.clear();
    if (replay.empty() || game.recording) return {}; // still recording: the battle was not this session's, and there are no inputs
    const auto path = keep::Save(folder, replay, std::time(nullptr));
    port_log(path.empty() ? "SSB64 Sloppi: the replay could not be saved on this PC\n" : "SSB64 Sloppi: replay kept on this PC\n");
    if (!path.empty() && !krec.empty()) {
        // Local file only; the upload stays the .slrp.
        auto beside = path;
        beside.replace_extension(".krec");
        std::ofstream k(beside, std::ios::binary);
        k.write(krec.data(), krec.size());
        port_log(k ? "SSB64 Sloppi: krec export written\n" : "SSB64 Sloppi: krec export failed\n");
    }
    return path;
}

int64_t LogSize() {
    port_log_flush();
    std::error_code ec;
    const auto size = std::filesystem::file_size(LogPath(), ec);
    return ec ? -1 : (int64_t)size;
}

std::string LogTail(const sanitize::Private &secrets, int64_t from) {
    constexpr size_t limit = 256 * 1024;
    if (from < 0) return {};
    port_log_flush();
    std::ifstream log(LogPath(), std::ios::binary | std::ios::ate);
    if (!log) return {};
    const std::streamoff end = log.tellg(), size = end - (std::streamoff)from;
    if (size <= 0) return {};
    const size_t n = std::min<size_t>(size, limit + 1);
    log.seekg(end - (std::streamoff)n);
    std::string raw(n, '\0');
    if (!log.read(raw.data(), n)) return {};
    return sanitize::CleanTail(raw, n > limit, limit, secrets);
}
} // namespace netplay::telemetry
