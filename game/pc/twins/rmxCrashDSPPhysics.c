/* SRD twin of src/remix/callee/rmxCrashDSPPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d7a72e529718d17dd580fbe221e69157f221268d24f418b600d259241cd0bc49
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashDSP.physics_ (0x80580DE0), rmxCrashDSPPhysics from src/remix/verified/crash_dsp_physics.c.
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
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define CRASH_DSP_MIN_SPEED                     2.0F
#define CRASH_DSP_MAX_SPEED                     40.0F
#define CRASH_DSP_ACCELERATION                  8.0F
#define CRASH_DSP_G_SPEED_MULTIPLIER            0.5F
void rmxCrashDSPPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 accel = CRASH_DSP_ACCELERATION; /* 8.0F */
    f32 target_vel;
    f32 curr_vel;
    f32 x_diff;
    s32 stick_x = fp->input.pl.stick_range.x;
    s32 abs_stick_x = (stick_x < 0) ? -stick_x : stick_x;

    if (abs_stick_x < 11)
    {
        /* Neutral stick (|stick_x| < 11) */
        curr_vel = fp->physics.vel_air.x;

        if (ABSF(curr_vel) <= CRASH_DSP_MIN_SPEED)
        {
            /* Below minimum speed (2.0F): stop movement and reset move timer offset */
            RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20) = -1;
            fp->physics.vel_air.x = 0.0F;
            return;
        }

        /* Above minimum speed: decelerate towards 0.0F */
        target_vel = 0.0F;
    }
    else
    {
        /* Active stick tilt: target velocity = stick_x * 0.5F */
        target_vel = (f32)stick_x * CRASH_DSP_G_SPEED_MULTIPLIER;
    }

    /* Update move timer offset if newly moving */
    if (RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20) < 0)
    {
        RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20) = RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) & 0x1F;
    }

    curr_vel = fp->physics.vel_air.x;
    x_diff = target_vel - curr_vel;

    /* |diff| < 2.0F leaves the velocity as it is: the source says `mov.s f2, f4` (f2 = target, f4 = velocity), a copy into the
     * dead register, so there is no snap to the target (draft claimed a snap) */
    if (ABSF(x_diff) >= 2.0F)
    {
        if (x_diff >= 0.0F)
        {
            curr_vel += accel;
        }
        else
        {
            curr_vel -= accel;
        }
    }

    /* Clamp to maximum speed preserving sign */
    if (ABSF(curr_vel) > CRASH_DSP_MAX_SPEED)
    {
        curr_vel = (curr_vel < 0.0F) ? -CRASH_DSP_MAX_SPEED : CRASH_DSP_MAX_SPEED;
    }

    /* Store updated horizontal air speed and facing-oriented ground speed */
    fp->physics.vel_air.x = curr_vel;
    fp->physics.vel_ground.x = curr_vel * (f32)fp->lr;
}
