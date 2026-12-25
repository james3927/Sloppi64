/* SRD twin of src/remix/callee/rmxBanjoUSPBeginPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 5c3da6c1ddbc7e4e399a0bebadef77666d0b83ff65412dee12b4aadc0cb74d90
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoUSP.begin_physics_ (0x80578A8C), rmxBanjoUSPBeginPhysics from src/remix/verified/banjo_usp_begin_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH40_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define BANJO_USP_BEGIN_START                   0   /* Moveset temp variable 3 value 0: freeze velocities */
#define BANJO_USP_BEGIN_LAUNCH                  1   /* Moveset temp variable 3 value 1: apply initial impulse */
#define BANJO_USP_BEGIN_MOVING                  2   /* Moveset temp variable 3 value 2: active ascent phase */
#define BANJO_USP_LAUNCH_Y_SPEED_GROUND         101.0F /* 0x42CA0000: Initial Y impulse when grounded (Y_SPEED) */
#define BANJO_USP_LAUNCH_Y_SPEED_AIR            90.0F  /* 0x42B40000: Initial Y impulse when airborne (Y_SPEED_AIR) */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH40_H_ */
typedef s32 (*RMXPhysicsFunc)(FTStruct *fp, FTAttributes *attr);
/* The physics dispatcher calls through v0. Both gravity paths preserve it,
 * so the bnez after either call always skips the optional friction block.
 * Check the reference instructions in test_banjo_words.py. */
#ifdef PORT
#define BANJO_GRAVITY(fn) ((fn)(fp, attr), 1)
#else
#define BANJO_GRAVITY(fn) ((RMXPhysicsFunc)(fn))(fp, attr)
#endif
void rmxBanjoUSPBeginPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    s32 skip_friction;

    if (fp->is_fastfall)
    {
        skip_friction = BANJO_GRAVITY(ftPhysicsApplyFastFall);
    }
    else
    {
        skip_friction = BANJO_GRAVITY(ftPhysicsApplyGravityDefault);
    }

    if (skip_friction == 0)
    {
        ftPhysicsApplyAirVelXFriction(fp, attr);
    }

    if (fp->motion_vars.flags.flag2 == BANJO_USP_BEGIN_START)
    {
        fp->physics.vel_air.x = 0.0F;
        fp->physics.vel_air.y = 0.0F;
    }

    if (fp->motion_vars.flags.flag2 == BANJO_USP_BEGIN_LAUNCH)
    {
        if (RMX_FWMA(RMX_FP_S32, s32, fp, 0x0B2C, srdBsrBanjoUSPIsGrounded, 4) != 0)
        {
            fp->physics.vel_air.y = BANJO_USP_LAUNCH_Y_SPEED_GROUND;
        }
        else
        {
            fp->physics.vel_air.y = BANJO_USP_LAUNCH_Y_SPEED_AIR;
        }

        fp->motion_vars.flags.flag2 = BANJO_USP_BEGIN_MOVING;
        fp->jumps_used = attr->jumps_max;
    }

    ftPhysicsClampAirVelXStickDefault(fp, attr);
}
