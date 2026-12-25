/* SRD twin of src/remix/callee/rmxCrashDSPDivePhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c0b3e602762c71572e3795af2515d5b64b8940de5e5d1aac712d176b9f890dd7
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashDSP.dive_physics_ (0x80580EF0), rmxCrashDSPDivePhysics from src/remix/verified/crash_dsp_dive_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#undef rmxCrashDSPDiveAirPhysics
#define rmxCrashDSPDiveAirPhysics srd_pull_rmxCrashDSPDivePhysics_rmxCrashDSPDiveAirPhysics
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH59_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define CRASH_DIVE_AIR_FRICTION                 1.75F       /* 0x3FE00000: Custom aerial friction */
#define CRASH_DIVE_FALL_SPEED                   100.0F      /* 0x42C80000: Terminal fall speed */
#define CRASH_DIVE_GRAVITY                      0.5F        /* 0x3F000000: Initial dive gravity */
#define CRASH_DIVE_GRAVITY_2                    7.0F        /* 0x40E00000: Accelerated dive gravity */
void rmxCrashDSPDiveAirPhysics(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH59_H_ */
void rmxCrashDSPDiveAirPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    FTAttributes temp_attr;
    f32 gravity;

    /* If temp variable 2 (fp->motion_vars.flags.flag1) is set, apply accelerated dive gravity */
    if (fp->motion_vars.flags.flag1 != 0)
    {
        gravity = CRASH_DIVE_GRAVITY_2; /* 7.0F */
    }
    else
    {
        gravity = CRASH_DIVE_GRAVITY;   /* 0.5F */
    }

    /* Apply gravity clamped to maximum dive fall speed 100.0F */
    ftPhysicsApplyGravityClampTVel(fp, gravity, CRASH_DIVE_FALL_SPEED);

    /* Check horizontal deceleration clamp and apply drift steering */
    if (ftPhysicsCheckClampAirVelXDecMax(fp, attr) == FALSE)
    {
        ftPhysicsClampAirVelXStickDefault(fp, attr);

        /* Apply custom dive air friction (1.75F at offset 0x0054 of FTAttributes) */
        temp_attr.air_friction = CRASH_DIVE_AIR_FRICTION;
        ftPhysicsApplyAirVelXFriction(fp, &temp_attr);
    }
}
void rmxCrashDSPDivePhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Executes only when airborne; grounded state terminates physics early */
    if (fp->ga != nMPKineticsGround)
    {
        rmxCrashDSPDiveAirPhysics(fighter_gobj);
    }
}
