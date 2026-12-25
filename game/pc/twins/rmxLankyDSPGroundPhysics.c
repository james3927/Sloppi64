/* SRD twin of src/remix/callee/rmxLankyDSPGroundPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 590c85d1d5280df4f7e194541de123bbdde994fcc01d93c325f0d89f1985e2a1
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyDSP.ground_physics_ (0x8058A588), rmxLankyDSPGroundPhysics from src/remix/verified/lanky_dsp_ground_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH35_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftdef.h>
#include <ft/ftmain.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define LANKY_DSP_MIN_SPEED                     8.0F   /* 0x41000000: Minimum speed threshold */
#define LANKY_DSP_MAX_SPEED                     54.0F  /* 0x42580000: Maximum speed clamp */
#define LANKY_DSP_ACCELERATION                  10.0F  /* 0x41200000: Handstand base acceleration */
#define LANKY_DSP_DECEL_ACCELERATION            4.0F   /* 0x40800000: Neutral stick deceleration */
#define LANKY_DSP_G_SPEED_MULTIPLIER            0.8125F /* 0x3F500000: Ground speed multiplier */
#define LANKY_DSP_STICK_SCALE                   0.01123046875F /* 0x3C380000: Quadratic stick factor */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH35_H_ */
void rmxLankyDSPGroundPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 accel = LANKY_DSP_ACCELERATION; /* 10.0F */
    f32 target_vel;
    f32 curr_vel;
    f32 x_diff;
    s32 stick_x = fp->input.pl.stick_range.x;
    s32 abs_stick_x = (stick_x < 0) ? -stick_x : stick_x;

    if (abs_stick_x < 11)
    {
        /* Neutral stick: apply deceleration with rate 4.0F */
        accel = LANKY_DSP_DECEL_ACCELERATION; /* 4.0F */
        curr_vel = fp->physics.vel_air.x;

        if (ABSF(curr_vel) <= LANKY_DSP_MIN_SPEED)
        {
            /* Below minimum speed: stop handstand movement */
            RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20) = -1;
            fp->physics.vel_air.x = 0.0F;
            return;
        }

        /* Still above minimum speed: decelerate toward 0.0F */
        target_vel = 0.0F;
    }
    else
    {
        /* Deflected stick: compute quadratic curve */
        f32 fstick = (f32)stick_x;
        f32 stick_curve = fstick * ABSF(fstick) * LANKY_DSP_STICK_SCALE;
        f32 base_speed = (stick_x < 0) ? -LANKY_DSP_MIN_SPEED : LANKY_DSP_MIN_SPEED;

        target_vel = (stick_curve + base_speed) * LANKY_DSP_G_SPEED_MULTIPLIER;
    }

    curr_vel = fp->physics.vel_air.x;
    x_diff = target_vel - curr_vel;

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
    if (ABSF(curr_vel) > LANKY_DSP_MAX_SPEED)
    {
        curr_vel = (curr_vel < 0.0F) ? -LANKY_DSP_MAX_SPEED : LANKY_DSP_MAX_SPEED;
    }

    /* Store updated horizontal air speed and facing-oriented ground speed */
    fp->physics.vel_air.x = curr_vel;
    fp->physics.vel_ground.x = curr_vel * (f32)fp->lr;
}
