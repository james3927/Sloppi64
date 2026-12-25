/* SRD twin of src/remix/hook-parents/ftCommonGuardOnSetStatus.c (written by make_twin.py).
 * source-sha256-lf: de7653fa63e0f790c76b7189c332c44a0017d7af14286a9e0911f7d839d4172a
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonGuardOnSetStatus -> BSR's ftCommonGuardOnSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonGuardOnSetStatus (0x80148bfc). Vanilla body from ref/ssb-decomp-re with YoshiShared.yoshi_shield_fix_1 folded in.
#define RMX_IS_YOSHI(k) (((k) == nFTKindYoshi) || ((k) == 0x31))   // 0x31: the Remix Yoshi
#include <ft/fighter.h>
#include <it/item.h>
#include <ef/effect.h>
#include <gm/gmcollision.h>
#include <ft/ftcommondata.h>
#include "rmx.h"
/* Host builds keep the N64 shield word at status_vars +8 next to the pointer (zz-srd-guard-effect-n64-word.patch);
 * the N64 headers have no such word, so the store is the plain assignment there. */
#ifndef FTCOMMON_GUARD_SET_EFFECT
#define FTCOMMON_GUARD_SET_EFFECT(fp, gobj) ((fp)->status_vars.common.guard.effect_gobj = (gobj))
#endif

void rmxHP_ftCommonGuardOnSetStatus(GObj *fighter_gobj, s32 slide_tics)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftMainSetStatus(fighter_gobj, nFTCommonStatusGuardOn, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);

    if (fp->shield_health != 0)
    {
        if (RMX_IS_YOSHI(fp->fkind))
        {
            ftCommonGuardOnSetHitStatusYoshi(fighter_gobj);
        }
        else
        {
            FTCOMMON_GUARD_SET_EFFECT(fp, efManagerShieldMakeEffect(fighter_gobj));
            fp->is_shield = TRUE;
        }
    }
    ftCommonGuardUpdateJoints(fighter_gobj);

    fp->status_vars.common.guard.release_lag = FTCOMMON_GUARD_RELEASE_LAG;
    fp->status_vars.common.guard.shield_decay_wait = FTCOMMON_GUARD_DECAY_INT;
    fp->status_vars.common.guard.is_release = FALSE;
    fp->status_vars.common.guard.slide_tics = slide_tics;
    fp->status_vars.common.guard.is_setoff = FALSE;

    func_800269C0_275C0(nSYAudioFGMGuardOn);
}
