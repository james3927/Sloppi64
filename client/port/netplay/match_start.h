/*
 * match_start.h - how a match starts, as bytes: shared by .slrp version 2 (saved replays) and the live stream ("SLSP"
 * version 3), so a saved replay and a live match are the same thing (docs/specs/live-streaming.md).
 *
 *   .slrp 2:  "SLRP" u32 2 | record | u32 frames | inputs          stream 3:  "SLSP" u32 3 | record | inputs
 *   record:   u32 build id | u8 players | u16 length, CONFIG | u16 length, start state
 *   inputs:   per tick, one u32 per player
 *
 * Everything is little-endian and packed, except inside CONFIG: that is the packet a host sends its peers, byte for
 * byte (big-endian; netplay_gekko.cpp). The start state is written field by field, without SCPlayerData.fighter_gobj,
 * so 32- and 64-bit builds write and read the same bytes.
 */
#ifndef PORT_NETPLAY_MATCH_START_H
#define PORT_NETPLAY_MATCH_START_H

#include <stdint.h>

#define MATCH_STATE_PLAYERS 4
#define MATCH_STATE_BYTES 485

/* SCPlayerData without its pointer. */
typedef struct MatchStatePlayer {
    uint8_t level, handicap, pkind, fkind, team, player, costume, shade, color, is_single_stockicon, tag;
    int8_t stock_count;
    uint8_t is_spgame_enemy, place;
    int32_t falls, score, total_kos_players[MATCH_STATE_PLAYERS], unk_0x28, unk_0x2C, total_selfdestructs,
        total_damage_given, total_damage_all, total_damage_players[MATCH_STATE_PLAYERS], stock_damage_all,
        combo_damage_foe, combo_count_foe;
    uint32_t stale_id;
    uint16_t stale_attack_id[5], stale_motion_count[5];
} MatchStatePlayer;

/* SCBattleState, then what else carries into a battle: the fighter motion/stat counters and the Remix VS globals
 * (0 on a build without Remix). */
typedef struct MatchState {
    uint8_t game_type, gkind, is_team_battle, game_rules, pl_count, cp_count, time_limit, stocks, handicap,
        is_team_attack, is_stage_select, damage_ratio;
    uint32_t item_toggles;
    uint8_t is_reset_players, game_status;
    uint32_t time_remain, time_passed;
    uint8_t item_appearance_rate, is_show_score, is_not_teamshadows;
    MatchStatePlayer players[MATCH_STATE_PLAYERS];
    uint16_t motion_count, stat_update_count;
    uint32_t remix_mode, remix_stamina_rule, remix_item_toggles;
} MatchState;

#ifdef __cplusplus
extern "C" {
#endif
/* Writes MATCH_STATE_BYTES; 0 when `capacity` is too small. */
uint32_t match_state_write(const MatchState *state, uint8_t *out, uint32_t capacity);
/* The bytes can come from another player or a downloaded file. 0 (and *state unspecified) unless `size` is exact and
 * every value the game uses as an index is in range. A stage's, fighter's and costume's range depends on the game's
 * tables: the CONFIG's are checked when it is accepted (netgekko.c), and match_state_fits holds the state to them. */
int32_t match_state_read(MatchState *state, const uint8_t *bytes, uint32_t size);
/* Whether the state starts the battle with this stage and, per slot, these players (4 of each). */
int32_t match_state_fits(const MatchState *state, uint32_t gkind, const uint8_t *pkinds, const uint8_t *fkinds,
                         const uint8_t *costumes, const uint8_t *shades);
#ifdef __cplusplus
}

#include <cstddef>
#include <vector>

namespace netplay {

constexpr uint32_t kReplayVersion = 2; // .slrp
constexpr uint32_t kStreamVersion = 3; // SLSP

struct MatchStart {
    uint32_t build = 0;
    int players = 0;
    std::vector<uint8_t> config, state;
};

/* `magic` is "SLRP" or "SLSP". Empty when the record cannot hold these values. */
std::vector<uint8_t> match_start_write(const char *magic, uint32_t version, const MatchStart &start);
/* Bytes read (the inputs, or the frame count, follow), 0 when it is damaged or not this magic and version. */
size_t match_start_read(const char *magic, uint32_t version, const uint8_t *data, size_t size, MatchStart &out);
/* The battle that is starting (netplay_gekko.cpp). */
bool match_start_capture(MatchStart &out);

} // namespace netplay
#endif
#endif
