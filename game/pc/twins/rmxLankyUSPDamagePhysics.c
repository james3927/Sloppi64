/* SRD twin of pc/callee/rmxLankyUSPDamagePhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 284611bf515758ffe1bb08e684057f2dbaade4f9d3e01ea00a24347699b93697
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyUSP.damage_physics_ (0x80589774), rmxLankyUSPDamagePhysics from src/remix/verified/lanky_usp_damage_physics.c.
#ifndef PORT
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH63_H_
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
#include <sys/utils.h>
#include <PR/os.h>
#include <PR/gu.h>
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define LANKY_USP_TURN_SPEED                    0.10472F /* 0x3DD67770: ~6 degrees per frame (TURN_SPEED) */
#define LANKY_USP_STICK_THRESHOLD               10.0F    /* 0x41200000: minimum stick magnitude for steering */
#define LANKY_RAD_2PI                           6.28319F /* 0x40C90FE4: 2*PI radians */
#define LANKY_RAD_PI                            3.14159F /* 0x40490FD0: PI radians */
extern f32  syUtilsArcTan2(f32 y, f32 x);
extern f32  __cosf(f32 rad);
extern f32  __sinf(f32 rad);
#ifdef PORT
/* sqrtf is declared by math.h. */
#else
extern f32  sqrtf(f32 x);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH63_H_ */
#pragma intrinsic (sqrtf)
#ifdef PORT
#include <math.h>
#endif
#include "rmx.h"
void rmxLankyUSPDamagePhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 stick_x, stick_y;
    f32 stick_mag;

    if (RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.damage.hitstun_tics) == 0)
    {
        ftPhysicsApplyAirVelDriftFastFall(fighter_gobj);
    }
    stick_x = (f32)fp->input.pl.stick_range.x;
    stick_y = (f32)fp->input.pl.stick_range.y;

    stick_mag = sqrtf((stick_y * stick_y) + (stick_x * stick_x));

    if (stick_mag >= LANKY_USP_STICK_THRESHOLD)
    {
        f32 stick_angle = syUtilsArcTan2(stick_y, stick_x);
        f32 knockback_x = fp->physics.vel_damage_air.x;
        f32 knockback_y = fp->physics.vel_damage_air.y;
        f32 knockback_vel = sqrtf((knockback_y * knockback_y) + (knockback_x * knockback_x));
        f32 knockback_angle = syUtilsArcTan2(knockback_y, knockback_x);
        f32 angle_diff = (stick_angle + LANKY_RAD_2PI) - (knockback_angle + LANKY_RAD_2PI);

        if (!(0.0F < angle_diff))
        {
            angle_diff += LANKY_RAD_2PI;
        }

        if (LANKY_USP_TURN_SPEED < angle_diff)
        {
            f32 turn_step = LANKY_USP_TURN_SPEED;

            if (!(angle_diff < LANKY_RAD_PI))
            {
                turn_step = -turn_step;
            }

            knockback_angle += turn_step;

            fp->physics.vel_damage_air.x = knockback_vel * __cosf(knockback_angle);
            fp->physics.vel_damage_air.y = knockback_vel * __sinf(knockback_angle);
        }
    }

    ftCommonDamageFlyRollUpdateModelPitch(fighter_gobj);
}
