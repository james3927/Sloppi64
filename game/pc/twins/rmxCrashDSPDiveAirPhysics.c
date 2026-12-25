/* SRD twin of src/remix/callee/rmxCrashDSPDiveAirPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 9d40f577385ee2a4669d42a1e7eececa270bdc4cdfd04932fced18be53394356
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashDSP.dive_air_physics_ (0x80580F1C), rmxCrashDSPDiveAirPhysics from src/remix/verified/crash_dragonking_air_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH36_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define CRASH_DSP_DIVE_AIR_FRICTION             1.75F   /* 0x3FE00000: Custom air friction */
#define CRASH_DSP_DIVE_FALL_SPEED               100.0F  /* 0x42C80000: Terminal fall velocity */
#define CRASH_DSP_DIVE_GRAVITY                  0.5F    /* 0x3F000000: Base fall gravity */
#define CRASH_DSP_DIVE_GRAVITY_2                7.0F    /* 0x40E00000: Accelerated fall gravity */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH36_H_ */
static void rmxAirPullDivePhysicsCommon(GObj *fighter_gobj, f32 gravity_base, f32 gravity_fast, f32 fall_speed, f32 air_friction)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    f32 gravity;

    /* 1. Select two-tier gravity based on moveset variable 2 (flag1) */
    if (fp->motion_vars.flags.flag1 != 0)
    {
        gravity = gravity_fast;
    }
    else
    {
        gravity = gravity_base;
    }

    ftPhysicsApplyGravityClampTVel(fp, gravity, fall_speed);

    /* 2. Apply horizontal drift and custom friction */
    if (ftPhysicsCheckClampAirVelXDecMax(fp, attr) == FALSE)
    {
        FTAttributes custom_attr;

        ftPhysicsClampAirVelXStickDefault(fp, attr);

        custom_attr.air_friction = air_friction;
        ftPhysicsApplyAirVelXFriction(fp, &custom_attr);
    }
}
void rmxCrashDSPDiveAirPhysics(GObj *fighter_gobj)
{
    rmxAirPullDivePhysicsCommon(
        fighter_gobj,
        CRASH_DSP_DIVE_GRAVITY,
        CRASH_DSP_DIVE_GRAVITY_2,
        CRASH_DSP_DIVE_FALL_SPEED,
        CRASH_DSP_DIVE_AIR_FRICTION
    );
}
