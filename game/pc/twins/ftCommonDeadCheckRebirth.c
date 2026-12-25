/* SRD twin of src/remix/hook-parents/ftCommonDeadCheckRebirth.c (written by make_twin.py).
 * source-sha256-lf: f632791716fcc18b13fbec0b47275f4c2094ae31adf650555bfcfe3883211046
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonDeadCheckRebirth -> BSR's ftCommonDeadCheckRebirth through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonDeadCheckRebirth (ft/ftcommon/ftcommondead.c, ovl3 vram 0x8013BF94, rom 0x0B69D4, 188 bytes).
// Folds Remix 2.0.1 hooks:
//   0x8013BFA4 j 0x8050D7F8 Stamina.stamina_fix_6 (24 B) + delay lbu a1, 3(v1) @ 0x8013BFA8
//   0x8013BFB8 j 0x8050D810 Stamina.stamina_fix_7 (76 B) + delay li t7, 0x16 @ 0x8013BFBC
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

extern void ftCommonSleepSetStatus(GObj *fighter_gobj);
extern void sc1PGameSpawnEnemyTeamNext(GObj *fighter_gobj);
extern void ftCommonRebirthDownSetStatus(GObj *fighter_gobj);

void rmxHP_ftCommonDeadCheckRebirth(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u32 rules = gSCManagerBattleState->game_rules;

    if (rules == 5)
    {
        rules = 2;
    }
    if (rules & SCBATTLE_GAMERULE_STOCK)
    {
        if (gSCManagerSceneData.scene_curr == 0x16 && gSCManagerTransferBattleState.game_rules == 5 && fp->stock_count == -2)
        {
            fp->stock_count = -1;
            ftCommonSleepSetStatus(fighter_gobj);
            return;
        }
        if (fp->stock_count == -1)
        {
            ftCommonSleepSetStatus(fighter_gobj);
            return;
        }
    }
    else if (rules & SCBATTLE_GAMERULE_1PGAME)
    {
        if (gSCManagerBattleState->players[fp->player].is_spgame_enemy != FALSE)
        {
            sc1PGameSpawnEnemyTeamNext(fighter_gobj);
            return;
        }
        else if (fp->stock_count == -1)
        {
            ftCommonSleepSetStatus(fighter_gobj);
            return;
        }
    }
    ftCommonRebirthDownSetStatus(fighter_gobj);
}
