/* SRD twin of pc/callee/rmxCrashUSPPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a40ae4afb10273c4464d9a3715ac0e1211c348a7d92f834c025b0034ed78d190
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashUSP.physics_ (0x80580784), rmxCrashUSPPhysics from src/remix/verified/crash_usp_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define CRASH_USP_GRAVITY                       1.5F
#define CRASH_USP_GRAVITY_2                     18.0F
#define CRASH_USP_FALL_SPEED                    120.0F
#define CRASH_USP_AIR_SPEED                     48.0F
#define CRASH_USP_AIR_ACCEL                     0.080078125F
#define CRASH_USP_AIR_SPEED_2                   20.0F
#define CRASH_USP_AIR_ACCEL_2                   0.050048828125F
#define CRASH_USP_AIR_FRICTION                  2.0F
#define CRASH_USP_STICK_MIN_DEADZONE            8
#if defined(PORT) && defined(SRD_OVERRIDE_ftRemixCrashUSPAirControl)
extern void rmxCrashUSPAirControl(FTStruct *fp);
#else
static void rmxCrashUSPAirControl(FTStruct *fp)
{
    f32 accel;
    f32 max_speed;

    if (fp->motion_vars.flags.flag1 != 0)
    {
        accel = CRASH_USP_AIR_ACCEL_2;
        max_speed = CRASH_USP_AIR_SPEED_2;
    }
    else
    {
        accel = CRASH_USP_AIR_ACCEL;
        max_speed = CRASH_USP_AIR_SPEED;
    }

    ftPhysicsClampAirVelXStickRange(fp, CRASH_USP_STICK_MIN_DEADZONE, accel, max_speed);
}
#endif
#if defined(PORT) && defined(SRD_OVERRIDE_ftRemixCrashUSPAirFriction)
extern void rmxCrashUSPAirFriction(FTStruct *fp);
#else
static void rmxCrashUSPAirFriction(FTStruct *fp)
{
    FTAttributes custom_attr;

    custom_attr.air_friction = CRASH_USP_AIR_FRICTION;
    ftPhysicsApplyAirVelXFriction(fp, &custom_attr);
}
#endif
void rmxCrashUSPPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    f32 gravity;

    /* 1. Select two-tier gravity based on moveset variable 2 (flag1) */
    if (fp->motion_vars.flags.flag1 != 0)
    {
        gravity = CRASH_USP_GRAVITY_2;
    }
    else
    {
        gravity = CRASH_USP_GRAVITY;
    }

    ftPhysicsApplyGravityClampTVel(fp, gravity, CRASH_USP_FALL_SPEED);

    /* 2. If flag1 is set, evaluate horizontal deceleration clamp */
    if (fp->motion_vars.flags.flag1 != 0)
    {
        if (ftPhysicsCheckClampAirVelXDecMax(fp, attr) != FALSE)
        {
            return;
        }
    }

    /* 3. Apply horizontal stick drift and custom air friction */
    rmxCrashUSPAirControl(fp);
    rmxCrashUSPAirFriction(fp);
}
