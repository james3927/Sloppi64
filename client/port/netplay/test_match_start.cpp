/* test_match_start.cpp - the match start record's bytes (match_start.h). Prints a record as hex, for comparing a 32-bit
 * build and a 64-bit build. */
#include "match_start.h"

#include <cstdio>
#include <cstring>

static int failures = 0;
#define CHECK(x) do { if (!(x)) { ++failures; std::fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #x); } } while (0)

/* Every byte different from its neighbours, and every index in range. */
static MatchState Sample() {
    MatchState s{};
    uint8_t *b[] = { &s.game_type, &s.gkind, &s.is_team_battle, &s.game_rules, &s.pl_count, &s.cp_count, &s.time_limit,
                     &s.stocks, &s.handicap, &s.is_team_attack, &s.is_stage_select, &s.damage_ratio };
    for (int i = 0; i < 12; ++i) *b[i] = uint8_t(i + 1);
    s.item_toggles = 0x01020304u;
    s.is_reset_players = 13; s.game_status = 14;
    s.time_remain = 0xA1A2A3A4u; s.time_passed = 0xB1B2B3B4u;
    s.item_appearance_rate = 5; s.is_show_score = 1; s.is_not_teamshadows = 0;
    for (int p = 0; p < 4; ++p) {
        MatchStatePlayer &q = s.players[p];
        q.level = uint8_t(3 + p); q.handicap = 9; q.pkind = uint8_t(p == 3 ? 2 : 0); q.fkind = uint8_t(20 + p);
        q.team = uint8_t(p); q.player = uint8_t(p); q.costume = uint8_t(30 + p); q.shade = 1; q.color = uint8_t(p);
        q.is_single_stockicon = 1; q.tag = uint8_t(p); q.stock_count = int8_t(-1 - p); q.place = uint8_t(p);
        q.falls = -2 - p; q.score = 1000 + p; q.unk_0x28 = 0x11223344; q.unk_0x2C = -7; q.total_selfdestructs = 5;
        q.total_damage_given = 100000 + p; q.total_damage_all = 6; q.stock_damage_all = 7; q.combo_damage_foe = 8;
        q.combo_count_foe = 9; q.stale_id = uint32_t(p + 1);
        for (int i = 0; i < 4; ++i) { q.total_kos_players[i] = 40 + i; q.total_damage_players[i] = -50 - i; }
        for (int i = 0; i < 5; ++i) { q.stale_attack_id[i] = uint16_t(0x1000 + i); q.stale_motion_count[i] = uint16_t(0xF000 + i); }
    }
    s.motion_count = 0xFFFE; s.stat_update_count = 0x0102;
    s.remix_mode = 5; s.remix_stamina_rule = 1; s.remix_item_toggles = 0x80000001u;
    return s;
}

int main() {
    const MatchState in = Sample();
    uint8_t bytes[MATCH_STATE_BYTES + 1];
    CHECK(match_state_write(&in, bytes, MATCH_STATE_BYTES - 1) == 0);
    CHECK(match_state_write(&in, bytes, sizeof(bytes)) == MATCH_STATE_BYTES);

    MatchState back;
    uint8_t again[MATCH_STATE_BYTES];
    CHECK(match_state_read(&back, bytes, MATCH_STATE_BYTES) == 1);
    CHECK(match_state_write(&back, again, sizeof(again)) == MATCH_STATE_BYTES && std::memcmp(bytes, again, sizeof(again)) == 0);
    CHECK(back.players[1].stock_count == -2 && back.players[2].falls == -4 && back.remix_mode == 5 && back.time_remain == 0xA1A2A3A4u);
    CHECK(match_state_read(&back, bytes, MATCH_STATE_BYTES - 1) == 0 && match_state_read(&back, bytes, MATCH_STATE_BYTES + 1) == 0);
    CHECK(match_state_read(&back, nullptr, 0) == 0);

    /* values the game indexes tables with */
    auto refused = [&](void (*change)(MatchStatePlayer &), int player) {
        MatchState bad = in;
        change(bad.players[player]);
        uint8_t b[MATCH_STATE_BYTES];
        match_state_write(&bad, b, sizeof(b));
        return match_state_read(&back, b, sizeof(b)) == 0;
    };
    CHECK(refused([](MatchStatePlayer &p) { p.handicap = 0; }, 0));
    CHECK(refused([](MatchStatePlayer &p) { p.handicap = 10; }, 1));
    CHECK(refused([](MatchStatePlayer &p) { p.stale_id = 5; }, 0));
    CHECK(refused([](MatchStatePlayer &p) { p.color = 5; }, 0));
    CHECK(refused([](MatchStatePlayer &p) { p.team = 4; }, 2));
    CHECK(refused([](MatchStatePlayer &p) { p.shade = 4; }, 0));
    CHECK(refused([](MatchStatePlayer &p) { p.shade = 255; }, 1));
    CHECK(refused([](MatchStatePlayer &p) { p.level = 0; }, 0));
    CHECK(refused([](MatchStatePlayer &p) { p.level = 10; }, 2));
    CHECK(!refused([](MatchStatePlayer &p) { p.shade = 3; p.level = 9; }, 0));
    CHECK(!refused([](MatchStatePlayer &p) { p.handicap = 0; p.shade = 9; p.level = 0; }, 3)); /* an empty slot is not used */
    for (int rule = 0; rule < 3; ++rule) {
        MatchState bad = in;
        if (rule == 0) bad.item_appearance_rate = 6;
        if (rule == 1) bad.remix_mode = 6;
        if (rule == 2) bad.time_limit = 101;
        uint8_t b[MATCH_STATE_BYTES];
        match_state_write(&bad, b, sizeof(b));
        CHECK(match_state_read(&back, b, sizeof(b)) == 0);
    }

    /* the state against its CONFIG */
    const uint8_t pkinds[] = { 0, 0, 0, 2 }, fkinds[] = { 20, 21, 22, 99 }, costumes[] = { 30, 31, 32, 99 }, shades[] = { 1, 1, 1, 9 };
    auto fits = [&](void (*change)(MatchState &)) {
        MatchState s = in;
        change(s);
        return match_state_fits(&s, 2, pkinds, fkinds, costumes, shades) != 0;
    };
    CHECK(fits([](MatchState &) {}));
    CHECK(!fits([](MatchState &s) { s.players[0].costume = 200; }));
    CHECK(!fits([](MatchState &s) { s.players[2].shade = 2; }));
    CHECK(!fits([](MatchState &s) { s.players[1].fkind = 20; }));
    CHECK(!fits([](MatchState &s) { s.players[3].pkind = 0; }));
    CHECK(!fits([](MatchState &s) { s.gkind = 3; }));

    netplay::MatchStart start, got;
    start.build = 0xDEADBEEFu;
    start.players = 3;
    start.config.assign(300, 0xC5);
    start.state.assign(bytes, bytes + MATCH_STATE_BYTES);
    const auto rec = netplay::match_start_write("SLSP", netplay::kStreamVersion, start);
    CHECK(rec.size() == 17 + 300 + MATCH_STATE_BYTES);
    auto longer = rec;
    longer.push_back(1); /* the inputs follow */
    CHECK(netplay::match_start_read("SLSP", 3, longer.data(), longer.size(), got) == rec.size());
    CHECK(got.build == start.build && got.players == 3 && got.config == start.config && got.state == start.state);
    for (size_t n = 0; n < rec.size(); ++n) CHECK(netplay::match_start_read("SLSP", 3, rec.data(), n, got) == 0);
    CHECK(netplay::match_start_read("SLSP", 2, rec.data(), rec.size(), got) == 0);
    CHECK(netplay::match_start_read("SLSP", 4, rec.data(), rec.size(), got) == 0);
    CHECK(netplay::match_start_read("SLRP", 3, rec.data(), rec.size(), got) == 0);
    const uint8_t old[] = { 'S', 'L', 'S', 'P', 2, 2, 0, 1, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9 }; /* stream version 2 */
    CHECK(netplay::match_start_read("SLSP", 3, old, sizeof(old), got) == 0);
    start.players = 5;
    CHECK(netplay::match_start_write("SLSP", 3, start).empty());
    start.players = 2;
    start.config.assign(0x10000, 0);
    CHECK(netplay::match_start_write("SLSP", 3, start).empty());

    for (uint8_t b : rec) std::printf("%02x", b);
    std::printf("\n");
    std::fprintf(stderr, "%d failures, %d-bit\n", failures, int(sizeof(void *) * 8));
    return failures != 0;
}
