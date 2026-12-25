/* SRD twin of src/remix/callee/rmxCrashNSPAirPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 0c95f45b804ff663979a092ddfa94f0e37744086790ddad7d604f20b99b52e89
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashNSP.air_physics_ (0x8057FFD4), rmxCrashNSPAirPhysics from src/remix/verified/crash_nsp_air_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH48_H_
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
#include <gm/gmcollision.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define FTKIND_JKIRBY                           48  /* 0x30: Japan Kirby clone */
#define CRASH_NSP_STICK_THRESHOLD               11    /* Analog stick deadband threshold */
#define CRASH_NSP_MIN_SPEED                     2.0F  /* 0x40000000: minimum air speed before complete halt */
#define CRASH_NSP_DEADBAND_DIFF                 2.0F  /* 0x40000000: velocity delta deadband threshold */
#define CRASH_NSP_ACCEL                         2.0F  /* 0x40000000: horizontal acceleration step per frame */
#define CRASH_NSP_A_SPEED_MULTIPLIER            0.5F  /* 0x3F000000: analog stick x-multiplier for target speed */
#define CRASH_NSP_MAX_SPEED                     78.0F /* 0x429C0000: maximum horizontal velocity clamp */
#define CRASH_NSP_GRAVITY_CRASH                 2.625F    /* 0x40280000: Crash falling gravity */
#define CRASH_NSP_GRAVITY_KIRBY                 2.109375F /* 0x40070000: Kirby copied falling gravity */
#define CRASH_NSP_FALL_SPEED                    48.0F     /* 0x42400000: terminal falling velocity clamp */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH48_H_ */
void rmxCrashNSPAirPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 accel = CRASH_NSP_ACCEL;           /* 2.0F / 0x40000000 */
    f32 target_vel = 0.0F;
    f32 current_vel;
    f32 x_diff;
    f32 gravity;
    s32 stick_x;

    stick_x = (s32)fp->input.pl.stick_range.x;

    /* Check if analog stick is inside deadzone */
    if (ABSF(stick_x) < CRASH_NSP_STICK_THRESHOLD)
    {
        /* If below minimum threshold, bring to full stop */
        if (ABSF(fp->physics.vel_air.x) <= CRASH_NSP_MIN_SPEED)
        {
            fp->physics.vel_air.x = 0.0F;
            goto apply_gravity;
        }

        /* Otherwise decelerate towards zero */
        target_vel = 0.0F;
    }
    else
    {
        /* Player aerial steering scaled from stick input */
        target_vel = (f32)stick_x * CRASH_NSP_A_SPEED_MULTIPLIER; /* 0.5F */
    }

    current_vel = fp->physics.vel_air.x;
    x_diff = target_vel - current_vel;

    /* Apply acceleration step if difference exceeds deadband */
    if (ABSF(x_diff) >= CRASH_NSP_DEADBAND_DIFF)
    {
        if (x_diff > 0.0F)
        {
            current_vel += accel;
        }
        else
        {
            current_vel -= accel;
        }
    }

    /* Clamp horizontal velocity magnitude to MAX_SPEED */
    if (current_vel > CRASH_NSP_MAX_SPEED)
    {
        current_vel = CRASH_NSP_MAX_SPEED;
    }
    else if (current_vel < -CRASH_NSP_MAX_SPEED)
    {
        current_vel = -CRASH_NSP_MAX_SPEED;
    }

    /* Store updated horizontal air velocity */
    fp->physics.vel_air.x = current_vel;

apply_gravity:
    /* Select character-specific gravity */
    if (fp->fkind == nFTKindKirby || fp->fkind == FTKIND_JKIRBY)
    {
        gravity = CRASH_NSP_GRAVITY_KIRBY; /* 2.109375F / 0x40070000 */
    }
    else
    {
        gravity = CRASH_NSP_GRAVITY_CRASH; /* 2.625F / 0x40280000 */
    }

    /* Apply downward gravity clamped to terminal velocity */
    ftPhysicsApplyGravityClampTVel(fp, gravity, CRASH_NSP_FALL_SPEED);
}
