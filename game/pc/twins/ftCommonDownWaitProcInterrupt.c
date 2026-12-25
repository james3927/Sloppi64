/* SRD twin of src/remix/hook-parents/ftCommonDownWaitProcInterrupt.c (written by make_twin.py).
 * source-sha256-lf: e6770870db593abd1efe83f602048ecfc195d7b6c7df5d9963abb779230dcfd2
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonDownWaitProcInterrupt -> BSR's ftCommonDownWaitProcInterrupt through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
/* Hook parent: ftCommonDownWaitProcInterrupt (ovl3, ftcommondownwaitbounce.c). */
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

#define RMX_VS_MODE_STAMINA 5

extern s32 rmxStaminaTotalHP;

/* ftMainProcUpdateInterrupt leaves fp in a2 on entry to proc_interrupt. */
void rmxHP_ftCommonDownWaitProcInterrupt(GObj *fighter_gobj, FTStruct *unused, FTStruct *fp)
{
    /* Stamina.stamina_down_wait_input skips all three input checks. */
    if ((gSCManagerSceneData.scene_curr == nSCKindVSBattle) &&
        (gSCManagerTransferBattleState.game_rules == RMX_VS_MODE_STAMINA) &&
        (rmxStaminaTotalHP < fp->percent_damage))
    {
        return;
    }
    if ((ftCommonDownAttackCheckInterruptDownWait(fighter_gobj) == FALSE) &&
        (ftCommonDownForwardOrBackCheckInterruptCommon(fighter_gobj) == FALSE))
    {
        ftCommonDownStandCheckInterruptCommon(fighter_gobj);
    }
}
