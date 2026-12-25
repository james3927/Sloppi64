/* SRD twin of src/remix/callee/rmxCrashNSPGroundPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d3f7dc08291a49b77c40a7de1f8ed48f747bab2e24644950a245a21c5488050d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashNSP.ground_physics_ (0x8057FEC8), rmxCrashNSPGroundPhysics from src/remix/verified/crash_nsp_ground_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH41_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <mp/mpcommon.h>
#include <it/itmain.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define CRASH_NSP_MIN_SPEED                     2.0F     /* 0x40000000: Neutral stick minimum speed threshold */
#define CRASH_NSP_MAX_SPEED                     78.0F    /* 0x429C0000: Maximum horizontal speed clamp */
#define CRASH_NSP_ACCEL                         2.0F     /* 0x40000000: Base running acceleration */
#define CRASH_NSP_END_ACCEL                     4.5F     /* 0x40900000: Winddown / ending deceleration */
#define CRASH_NSP_FRICTION_ACCEL                1.25F    /* 0x3FA00000: Natural ground friction acceleration */
#define CRASH_NSP_G_SPEED_MULTIPLIER            0.625F   /* 0x3F200000: Stick range horizontal speed multiplier */
#define CRASH_NSP_STICK_THRESHOLD               11       /* Stick range deadzone (|stick_x| >= 11) */
#define CRASH_NSP_DEADBAND_DIFF                 2.0F     /* 0x40000000: Deadband velocity difference */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH41_H_ */
void rmxCrashNSPGroundPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 accel = CRASH_NSP_ACCEL;           /* 2.0F / 0x40000000 */
    f32 target_vel = 0.0F;
    f32 current_vel;
    f32 x_diff;
    s32 stick_x;

    /* Check if spin winddown flag (temp variable 2 at 0x0180) is active */
    if (fp->motion_vars.flags.flag1 != 0)
    {
        target_vel = 0.0F;
        accel = CRASH_NSP_END_ACCEL;       /* 4.5F / 0x40900000 */
    }
    else
    {
        stick_x = (s32)fp->input.pl.stick_range.x;

        /* If stick is within deadzone, apply natural ground friction */
        if (ABSF(stick_x) < CRASH_NSP_STICK_THRESHOLD)
        {
            /* If current speed is below minimum threshold, come to complete halt */
            if (ABSF(fp->physics.vel_air.x) <= CRASH_NSP_MIN_SPEED)
            {
                fp->physics.vel_air.x = 0.0F;
                return;
            }

            accel = CRASH_NSP_FRICTION_ACCEL; /* 1.25F / 0x3FA00000 */
            target_vel = 0.0F;
        }
        else
        {
            /* Player steering: target velocity scaled from analog stick */
            target_vel = (f32)stick_x * CRASH_NSP_G_SPEED_MULTIPLIER; /* 0.625F / 0x3F200000 */
            accel = CRASH_NSP_ACCEL;                                   /* 2.0F */
        }
    }

    current_vel = fp->physics.vel_air.x;
    x_diff = target_vel - current_vel;

    /* Apply acceleration if difference exceeds deadband */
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

    /* Clamp maximum speed */
    if (current_vel > CRASH_NSP_MAX_SPEED)
    {
        current_vel = CRASH_NSP_MAX_SPEED;
    }
    else if (current_vel < -CRASH_NSP_MAX_SPEED)
    {
        current_vel = -CRASH_NSP_MAX_SPEED;
    }

    /* Update aerial velocity coordinate */
    fp->physics.vel_air.x = current_vel;

    /* Update ground velocity relative to facing direction */
    fp->physics.vel_ground.x = current_vel * (f32)fp->lr;
}
