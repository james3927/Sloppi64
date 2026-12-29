#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <nlohmann/json_fwd.hpp>

#include "netplay_sanitize.h"

struct GekkoSession;

namespace netplay::telemetry {

void Begin(GekkoSession *session, uint32_t build, int players, int slot, int rollback,
           bool relayed, bool record);
void SamplePing(uint32_t ms);
// About once a second in a battle: how many frames this PC is ahead of the others (negative: behind), and the frames its own game has shown so far.
// Both players' ticks advance together, so only these two tell which of the PCs is the slow one.
void SampleSpeed(float ahead, int shown);
// delay: the input delay in force at the end; it follows the ping.
void Finish(GekkoSession *session, uint32_t tick, int delay, uint64_t sent, uint64_t dropped);
// The same report from counts, for a match the legacy session did not run (RMG-K core: no Gekko recording, so no
// replay file). Begin it with session = nullptr and record = false.
// RMG-K core matches: Begin without a Gekko recording; RecordInputs keeps each tick's inputs (a resimulated tick
// overwrites its own), and FinishCounts writes them as the replay when `record` was set.
void BeginManual(uint32_t build, int players, int slot, int rollback, bool relayed, bool record);
void RecordInputs(uint32_t tick, const uint32_t *inputs, int players);
void FinishCounts(uint32_t tick, int delay, uint64_t sent, uint64_t dropped, uint32_t rollbacks, float rollback_avg,
                  uint32_t rollback_max, uint32_t stalls);
nlohmann::json Report(const std::string &mode, uint32_t desyncs, uint32_t checkpoint, uint32_t hash);
// Keeps the match that ended as a file in this folder on the PC (replay_keep.h), once. Empty if there is none. Whether it may also be uploaded is
// not decided here: only sloppi_client.cpp can send it, and only the match's own permission lets it.
std::filesystem::path WriteReplay(const std::filesystem::path &folder);
// How long the game's log is now, or -1 if nobody can say.
int64_t LogSize();
// The end of the game's log, already cleaned (netplay_sanitize.h), and nothing from before `from`, a LogSize of earlier. "" if nobody can say what
// that is.
std::string LogTail(const sanitize::Private &secrets, int64_t from);

} // namespace netplay::telemetry
