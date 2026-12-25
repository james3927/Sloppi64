/* SRD twin of src/remix/hook-parents/ftCommonGuardOnProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: 49a2dbdbab699df690ec9b18b2e2a03305fe0eb4083961832f0613de6473dceb
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonGuardOnProcUpdate -> BSR's ftCommonGuardOnProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonGuardOnProcUpdate
#include <ft/fighter.h>
#include "rmx.h"
/* Host builds keep the N64 shield word at status_vars +8 next to the pointer (zz-srd-guard-effect-n64-word.patch);
 * the N64 headers have no such word, so the store is the plain assignment there. */
#ifndef FTCOMMON_GUARD_SET_EFFECT
#define FTCOMMON_GUARD_SET_EFFECT(fp, gobj) ((fp)->status_vars.common.guard.effect_gobj = (gobj))
#endif

#define RMX_FTKIND_JYOSHI 0x31

void rmxHP_ftCommonGuardOnProcUpdate(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftCommonGuardCheckScheduleRelease(fp);
    ftCommonGuardUpdateShieldVars(fighter_gobj);

    if (fp->shield_health == 0)
    {
        ftCommonShieldBreakFlyCommonSetStatus(fighter_gobj);
    }
    else
    {
        if (fighter_gobj->anim_frame <= 0.0F)
        {
            if (fp->status_vars.common.guard.is_release != FALSE)
            {
                if ((fp->fkind == nFTKindYoshi) || (fp->fkind == RMX_FTKIND_JYOSHI))
                {
                    ftCommonGuardOffSetHitStatusYoshi(fighter_gobj);
                }
                ftCommonGuardOffSetStatus(fighter_gobj);
            }
            else
            {
                if ((fp->fkind == nFTKindYoshi) || (fp->fkind == RMX_FTKIND_JYOSHI))
                {
                    FTCOMMON_GUARD_SET_EFFECT(fp, efManagerYoshiShieldMakeEffect(fighter_gobj));

                    ftParamHideModelPartAll(fighter_gobj);
                    ftCommonGuardSetHitStatusYoshi(fighter_gobj);

                    fp->is_shield = TRUE;

                    ftCommonGuardUpdateJoints(fighter_gobj);
                }
                ftCommonGuardSetStatus(fighter_gobj);
            }
        }
        else ftCommonGuardUpdateJoints(fighter_gobj);
    }
}
