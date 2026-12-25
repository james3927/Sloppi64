/* test_replay.h - a replay as the game writes it (match_start.h, netplay_telemetry.cpp), for the tests of the upload code. */
#pragma once
#include "match_start.h"

#include <string>

/* The settings packet: numbers and switches only (netplay_gekko.cpp, match_start_capture). Two switches, three Remix toggles. */
inline std::vector<uint8_t> TestReplayConfig(uint32_t build, int players) {
    std::vector<uint8_t> c{'P', 'N', 'R', 'S', 2, 3};
    for (int i = 3; i >= 0; --i) c.push_back(uint8_t(build >> (8 * i)));
    c.insert(c.end(), {0, 0, 0, 84}); // delay, rollback, length of the metadata
    c.insert(c.end(), 84, 7);
    c.insert(c.end(), size_t(players), 1); // tap jump
    c.insert(c.end(), {2, 1, 0, 0, 3});    // shared settings, number of toggles
    c.insert(c.end(), 3 * 2 + 8, 5);
    return c;
}

inline netplay::MatchStart TestReplayStart(int players) {
    MatchState state{};
    for (auto &p : state.players) p.level = p.handicap = 1;
    netplay::MatchStart start;
    start.build = 0x01020304;
    start.players = players;
    start.config = TestReplayConfig(start.build, players);
    start.state.resize(MATCH_STATE_BYTES);
    match_state_write(&state, start.state.data(), MATCH_STATE_BYTES);
    return start;
}

/* `inputs` holds 4 bytes per player for each tick. */
inline std::string TestReplay(const netplay::MatchStart &start, const std::string &inputs, uint32_t version = netplay::kReplayVersion) {
    const auto head = netplay::match_start_write("SLRP", version, start);
    std::string out(head.begin(), head.end());
    const size_t frames = inputs.size() / (4 * size_t(start.players));
    for (int i = 0; i < 4; ++i) out += char(uint8_t(frames >> (8 * i)));
    return out + inputs;
}
