/* SRD twin of src/remix/hook-parents/ftParamInitPlayerBattleStats.c (written by make_twin.py).
 * source-sha256-lf: 80c0f8f4be1b1933f98600fc83398b8defc21ba363280f166be651df70a17346
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamInitPlayerBattleStats -> BSR's ftParamInitPlayerBattleStats through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
/* ftparam.c with Smashketball.overtime.prevent_match_stats_reset_. */
#include <sc/scene.h>
#include "rmx.h"

extern u32 rmxVsModeFlag;

#define RMX_VS_SMASHKETBALL 4

void rmxHP_ftParamInitPlayerBattleStats(s32 player, GObj *fighter_gobj)
{
    s32 i;

    /* Overtime preserves the scores, but still replaces the fighter and
     * clears the stale queue. Sharing this tail makes IDO unroll the
     * per-opponent reset loop below. */
    if ((rmxVsModeFlag == RMX_VS_SMASHKETBALL) && gSCManagerSceneData.is_suddendeath)
    {
        gSCManagerBattleState->players[player].fighter_gobj = fighter_gobj;
        gSCManagerBattleState->players[player].stale_id = 0;

        for (i = 0; i < ARRAY_COUNT(gSCManagerBattleState->players[player].stale_info); i++)
        {
            gSCManagerBattleState->players[player].stale_info[i].attack_id = 0;
            gSCManagerBattleState->players[player].stale_info[i].motion_count = 0;
        }
        return;
    }

    gSCManagerBattleState->players[player].place = 0;
    gSCManagerBattleState->players[player].falls = gSCManagerBattleState->players[player].score = 0;

    for (i = 0; i < ARRAY_COUNT(gSCManagerBattleState->players); i++)
    {
        gSCManagerBattleState->players[player].total_kos_players[i] = 0;
        gSCManagerBattleState->players[player].total_damage_players[i] = 0;
    }
    gSCManagerBattleState->players[player].unk_pblock_0x28 =
        gSCManagerBattleState->players[player].unk_pblock_0x2C =
        gSCManagerBattleState->players[player].total_selfdestructs = 0;
    gSCManagerBattleState->players[player].total_damage_given = gSCManagerBattleState->players[player].total_damage_all = 0;
    gSCManagerBattleState->players[player].combo_damage_foe = gSCManagerBattleState->players[player].combo_count_foe = 0;

    gSCManagerBattleState->players[player].fighter_gobj = fighter_gobj;
    gSCManagerBattleState->players[player].stale_id = 0;

    for (i = 0; i < ARRAY_COUNT(gSCManagerBattleState->players[player].stale_info); i++)
    {
        gSCManagerBattleState->players[player].stale_info[i].attack_id = 0;
        gSCManagerBattleState->players[player].stale_info[i].motion_count = 0;
    }
}
