/* SRD twin of src/remix/hook-parents/ftCommonEscapeProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: 7f5faf3a6f3863d2fe1f5ea9ca9ef92ed32017db7165dde53f7f1662a3e058e0
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonEscapeProcUpdate -> BSR's ftCommonEscapeProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonEscapeProcUpdate (0x801491d0). Vanilla body from ref/ssb-decomp-re with YoshiShared.yoshi_shield_fix_7 folded in.
#define RMX_IS_YOSHI(k) (((k) == nFTKindYoshi) || ((k) == 0x31))   // 0x31: the Remix Yoshi
#include <ft/fighter.h>
#include <it/item.h>
#include <ef/effect.h>
#include <gm/gmcollision.h>
#include <ft/ftcommondata.h>
#include "rmx.h"

void rmxHP_ftCommonEscapeProcUpdate(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag1 != 0)
    {
        fp->motion_vars.flags.flag1 = 0;
        fp->lr = -fp->lr;
    }
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        fp->physics.vel_air.x = fp->physics.vel_air.y = fp->physics.vel_air.z = 0.0F;
        fp->physics.vel_ground.x = fp->physics.vel_ground.y = fp->physics.vel_ground.z = 0.0F;

        if (!RMX_IS_YOSHI(fp->fkind) && (fp->fkind != nFTKindNYoshi) || (ftCommonGuardCheckInterruptEscape(fighter_gobj) == FALSE))
        {
            ftCommonWaitSetStatus(fighter_gobj);
        }
    }
}
