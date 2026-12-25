/* SRD twin of src/remix/hook-parents/ftCommonDownBounceProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: 0840c26986c1991373eaad682eea2b824d68645bfdbb59bff846c34eb810bc1b
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonDownBounceProcUpdate -> BSR's ftCommonDownBounceProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
/* Hook parent: ftCommonDownBounceProcUpdate (ovl3, ftcommondownwaitbounce.c). */
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

#define RMX_VS_MODE_STAMINA 5

extern s32 rmxStaminaTotalHP;

void rmxHP_ftCommonDownBounceProcUpdate(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->status_vars.common.downbounce.attack_buffer != 0)
    {
        fp->status_vars.common.downbounce.attack_buffer--;
    }
    if (fp->input.pl.button_tap & (fp->input.button_mask_a | fp->input.button_mask_b))
    {
        fp->status_vars.common.downbounce.attack_buffer = FTCOMMON_DOWNBOUNCE_ATTACK_BUFFER;
    }
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        /* Stamina.stamina_down_bounce_input uses a2 (fp) and jumps straight to DownWait on KO. */
        if (((gSCManagerSceneData.scene_curr == nSCKindVSBattle) &&
             (gSCManagerTransferBattleState.game_rules == RMX_VS_MODE_STAMINA) &&
             (rmxStaminaTotalHP < fp->percent_damage)) ||
            ((ftCommonDownAttackCheckInterruptDownBounce(fighter_gobj) == FALSE) &&
             (ftCommonDownForwardOrBackCheckInterruptCommon(fighter_gobj) == FALSE)))
        {
            ftCommonDownWaitSetStatus(fighter_gobj);
        }
    }
}
