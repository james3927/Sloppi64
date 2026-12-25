/* SRD twin of src/remix/hook-parents/ftCommonGuardUpdateShieldVars.c (written by make_twin.py).
 * source-sha256-lf: e086f302fe049f700d3ac7d7d19fb5e71a41afb972a7d71e0e53c53b40e4e63b
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonGuardUpdateShieldVars -> BSR's ftCommonGuardUpdateShieldVars through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonGuardUpdateShieldVars (0x80148304). Vanilla body from ref/ssb-decomp-re with YoshiShared.yoshi_shield_fix_4 folded in.
#define RMX_IS_YOSHI(k) (((k) == nFTKindYoshi) || ((k) == 0x31))   // 0x31: the Remix Yoshi
#include <ft/fighter.h>
#include <it/item.h>
#include <ef/effect.h>
#include <gm/gmcollision.h>
#include <ft/ftcommondata.h>
#include "rmx.h"

extern Vec3f rmxEggEffectOffset;   // 0x801886C0

void rmxHP_ftCommonGuardUpdateShieldVars(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->is_shield)
    {
        if (fp->status_vars.common.guard.shield_decay_wait != 0)
        {
            fp->status_vars.common.guard.shield_decay_wait--;

            if (fp->status_vars.common.guard.shield_decay_wait == 0)
            {
                fp->shield_health--;

                if (fp->shield_health != 0)
                {
                    fp->status_vars.common.guard.shield_decay_wait = FTCOMMON_GUARD_DECAY_INT;

                    goto lag_decrement;
                }
                else goto lag_end;
            }
        }
    lag_decrement:
        if (fp->status_vars.common.guard.release_lag != 0)
        {
            fp->status_vars.common.guard.release_lag--;
        }
        if ((fp->status_vars.common.guard.release_lag == 0) && (fp->status_vars.common.guard.is_release != FALSE))
        {
        lag_end:
            if (RMX_IS_YOSHI(fp->fkind))
            {
                ftParamResetModelPartAll(fighter_gobj);
                ftCommonGuardOffSetHitStatusYoshi(fighter_gobj);

                if (fp->is_effect_attach)
                {
                    // 0x801886C0
                    Vec3f egg_effect_offset = rmxEggEffectOffset;   // the overlay's own initialiser

                    gmCollisionGetFighterPartsWorldPosition(fp->joints[nFTPartsJointYRotN], &egg_effect_offset);
                    efManagerEggBreakMakeEffect(&egg_effect_offset);
                }
            }
            ftParamProcStopEffect(fighter_gobj);

            fp->is_shield = FALSE;
        }
    }
}
