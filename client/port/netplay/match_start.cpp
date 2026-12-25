/* match_start.cpp - see match_start.h. No game, network or file code, so test_match_start.cpp can run it alone. */
#include "match_start.h"

#include <cstring>

namespace {

struct Out {
    uint8_t *p;
    void put(uint32_t v, int bytes) { for (int i = 0; i < bytes; ++i) *p++ = uint8_t(v >> (8 * i)); }
    void f(const uint8_t &v) { put(v, 1); }
    void f(const int8_t &v) { put(uint8_t(v), 1); }
    void f(const uint16_t &v) { put(v, 2); }
    void f(const uint32_t &v) { put(v, 4); }
    void f(const int32_t &v) { put(uint32_t(v), 4); }
};

struct In {
    const uint8_t *p;
    uint32_t get(int bytes) { uint32_t v = 0; for (int i = 0; i < bytes; ++i) v |= uint32_t(*p++) << (8 * i); return v; }
    void f(uint8_t &v) { v = uint8_t(get(1)); }
    void f(int8_t &v) { v = int8_t(get(1)); }
    void f(uint16_t &v) { v = uint16_t(get(2)); }
    void f(uint32_t &v) { v = get(4); }
    void f(int32_t &v) { v = int32_t(get(4)); }
};

/* The one list of fields: the writer and the reader both walk it. */
template <class IO, class State> void Walk(IO &io, State &s) {
    io.f(s.game_type); io.f(s.gkind); io.f(s.is_team_battle); io.f(s.game_rules); io.f(s.pl_count); io.f(s.cp_count);
    io.f(s.time_limit); io.f(s.stocks); io.f(s.handicap); io.f(s.is_team_attack); io.f(s.is_stage_select);
    io.f(s.damage_ratio); io.f(s.item_toggles); io.f(s.is_reset_players); io.f(s.game_status); io.f(s.time_remain);
    io.f(s.time_passed); io.f(s.item_appearance_rate); io.f(s.is_show_score); io.f(s.is_not_teamshadows);
    for (auto &p : s.players) {
        io.f(p.level); io.f(p.handicap); io.f(p.pkind); io.f(p.fkind); io.f(p.team); io.f(p.player); io.f(p.costume);
        io.f(p.shade); io.f(p.color); io.f(p.is_single_stockicon); io.f(p.tag); io.f(p.stock_count);
        io.f(p.is_spgame_enemy); io.f(p.place); io.f(p.falls); io.f(p.score);
        for (auto &v : p.total_kos_players) io.f(v);
        io.f(p.unk_0x28); io.f(p.unk_0x2C); io.f(p.total_selfdestructs); io.f(p.total_damage_given);
        io.f(p.total_damage_all);
        for (auto &v : p.total_damage_players) io.f(v);
        io.f(p.stock_damage_all); io.f(p.combo_damage_foe); io.f(p.combo_count_foe); io.f(p.stale_id);
        for (int i = 0; i < 5; ++i) { io.f(p.stale_attack_id[i]); io.f(p.stale_motion_count[i]); }
    }
    io.f(s.motion_count); io.f(s.stat_update_count); io.f(s.remix_mode); io.f(s.remix_stamina_rule);
    io.f(s.remix_item_toggles);
}

constexpr uint8_t kPlayerKindNone = 2; // nFTPlayerKindNot

} // namespace

extern "C" uint32_t match_state_write(const MatchState *state, uint8_t *out, uint32_t capacity) {
    if (capacity < MATCH_STATE_BYTES) return 0;
    Out io{ out };
    Walk(io, *state);
    return uint32_t(io.p - out);
}

extern "C" int32_t match_state_read(MatchState *state, const uint8_t *bytes, uint32_t size) {
    if (bytes == nullptr || size != MATCH_STATE_BYTES) return 0;
    In io{ bytes };
    Walk(io, *state);
    /* nSCBattleItemSwitch, MNREMIX_VSMODE, and two digits of minutes or 100 = no limit */
    if (state->item_appearance_rate > 5 || state->remix_mode > 5 || state->time_limit > 100) return 0;
    for (const auto &p : state->players) {
        if (p.pkind == kPlayerKindNone) continue;
        /* handicap indexes the knockback table from 1, shade (0 = none) three fog colours; level divides and picks CPU
         * attacks; color and tag index 4 players + CPU (+ heart). */
        if (p.level < 1 || p.level > 9 || p.handicap < 1 || p.handicap > 9 || p.shade > 3 || p.team > 3 || p.player > 3 ||
            p.color > 4 || p.tag > 5 || p.stale_id > 4)
            return 0;
    }
    return 1;
}

extern "C" int32_t match_state_fits(const MatchState *state, uint32_t gkind, const uint8_t *pkinds, const uint8_t *fkinds,
                                    const uint8_t *costumes, const uint8_t *shades) {
    if (state->gkind != gkind) return 0;
    for (int i = 0; i < MATCH_STATE_PLAYERS; ++i) {
        const auto &p = state->players[i];
        if (p.pkind != pkinds[i]) return 0;
        if (p.pkind == kPlayerKindNone) continue;
        if (p.fkind != fkinds[i] || p.costume != costumes[i] || p.shade != shades[i]) return 0;
    }
    return 1;
}

namespace netplay {

std::vector<uint8_t> match_start_write(const char *magic, uint32_t version, const MatchStart &start) {
    if (start.players < 1 || start.players > MATCH_STATE_PLAYERS || start.config.empty() || start.state.empty() ||
        start.config.size() > 0xFFFF || start.state.size() > 0xFFFF) return {};
    std::vector<uint8_t> out(17 + start.config.size() + start.state.size());
    std::memcpy(out.data(), magic, 4);
    Out io{ out.data() + 4 };
    io.put(version, 4);
    io.put(start.build, 4);
    io.put(uint32_t(start.players), 1);
    io.put(uint32_t(start.config.size()), 2);
    std::memcpy(io.p, start.config.data(), start.config.size());
    io.p += start.config.size();
    io.put(uint32_t(start.state.size()), 2);
    std::memcpy(io.p, start.state.data(), start.state.size());
    return out;
}

size_t match_start_read(const char *magic, uint32_t version, const uint8_t *data, size_t size, MatchStart &out) {
    if (data == nullptr || size < 17 || std::memcmp(data, magic, 4) != 0) return 0;
    In io{ data + 4 };
    if (io.get(4) != version) return 0;
    out.build = io.get(4);
    out.players = int(io.get(1));
    const size_t config = io.get(2);
    if (out.players < 1 || out.players > MATCH_STATE_PLAYERS || config == 0 || size < 17 + config) return 0;
    out.config.assign(io.p, io.p + config);
    io.p += config;
    const size_t state = io.get(2);
    if (state == 0 || size < 17 + config + state) return 0;
    out.state.assign(io.p, io.p + state);
    return 17 + config + state;
}

} // namespace netplay
