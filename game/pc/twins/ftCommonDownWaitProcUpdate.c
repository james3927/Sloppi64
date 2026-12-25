/* SRD twin of src/remix/hook-parents/ftCommonDownWaitProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: 4f0f6b6ade7d76d40602b2b0d601abffc44a3d4db91badb0e2d43f96169d1478
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonDownWaitProcUpdate -> BSR's ftCommonDownWaitProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
/* Hook parent: ftCommonDownWaitProcUpdate (ovl3, ftcommondownwaitbounce.c). */
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

#define RMX_FKIND_SANDBAG 0x3C
#define RMX_VS_MODE_STAMINA 5

extern s32 rmxStaminaTotalHP;

void rmxHP_ftCommonDownWaitProcUpdate(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 stand_wait = fp->status_vars.common.downwait.stand_wait;

    /* Sandbag.sandbag_getup_ tests the word at +0x54, so -0.0F still counts as motion. */
    if ((fp->fkind == RMX_FKIND_SANDBAG) && (*(u32 *)&fp->physics.vel_damage_air.x == 0))
    {
        stand_wait = 1;
    }
    stand_wait--;
    fp->status_vars.common.downwait.stand_wait = stand_wait;

    if (stand_wait == 0)
    {
        /* Stamina.stamina_down_wait_down reads the same fp from the caller's a2. */
        if ((gSCManagerSceneData.scene_curr == nSCKindVSBattle) &&
            (gSCManagerTransferBattleState.game_rules == RMX_VS_MODE_STAMINA) &&
            (rmxStaminaTotalHP < fp->percent_damage))
        {
            return;
        }
        ftCommonDownStandSetStatus(fighter_gobj);
    }
}
