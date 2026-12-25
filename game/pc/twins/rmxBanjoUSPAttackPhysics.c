/* SRD twin of src/remix/callee/rmxBanjoUSPAttackPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 59ff5b0ea24c22d6c7f1fe83bfaeda3f3c025aed05c9b4178a7a835d50b34b73
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoUSP.attack_physics_ (0x80578B78), rmxBanjoUSPAttackPhysics from src/remix/verified/banjo_usp_attack_physics.c.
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
#define BANJO_USP_ATTACK_PHASE_BEGIN            0   /* BEGIN: initial pause, freeze velocities */
#define BANJO_USP_ATTACK_PHASE_REAR_BACK        1   /* REAR_BACK: rear back before dash */
#define BANJO_USP_ATTACK_PHASE_BEGIN_MOVE       2   /* BEGIN_MOVE: initialize forward dash impulse */
#define BANJO_USP_ATTACK_PHASE_MOVE             3   /* MOVE: forward flight phase, negate gravity */
#define BANJO_USP_X_SPEED_BACK                  (-20.0F) /* 0xC1A00000: rear back horizontal impulse */
#define BANJO_USP_Y_SPEED_ATTACK                0.0F     /* 0x00000000: initial vertical attack impulse */
#define BANJO_USP_X_SPEED_ATTACK                80.0F    /* 0x42A00000: forward flight launch impulse */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH48_H_ */
/* The physics dispatcher calls through v0. Both gravity paths preserve it,
 * so the bnez after either call always skips the optional friction block.
 * Check the reference instructions in test_banjo_words.py. */
#ifdef PORT
#define BANJO_GRAVITY(fn) ((fn)(fp, attr), 1)
#else
#define BANJO_GRAVITY(fn) ((sb32 (*)(FTStruct*, FTAttributes*))(fn))(fp, attr)
#endif
void rmxBanjoUSPAttackPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    sb32 ret;

    if (fp->is_fastfall)
    {
        ret = BANJO_GRAVITY(ftPhysicsApplyFastFall);
    }
    else
    {
        ret = BANJO_GRAVITY(ftPhysicsApplyGravityDefault);
    }

    if (ret == 0)
    {
        ftPhysicsCheckClampAirVelXDecMax(fp, attr);
        ftPhysicsApplyAirVelXFriction(fp, attr);
    }

    if (fp->motion_vars.flags.flag2 == BANJO_USP_ATTACK_PHASE_BEGIN)
    {
        fp->physics.vel_air.x = 0.0F;
        fp->physics.vel_air.y = 0.0F;
    }

    if (fp->motion_vars.flags.flag2 == BANJO_USP_ATTACK_PHASE_REAR_BACK)
    {
        fp->physics.vel_air.x = BANJO_USP_X_SPEED_BACK * (f32)fp->lr;
        fp->physics.vel_air.y = 0.0F;
        fp->physics.vel_air.y += attr->gravity;
        return;
    }

    if (fp->motion_vars.flags.flag2 == BANJO_USP_ATTACK_PHASE_BEGIN_MOVE)
    {
        fp->physics.vel_air.x = BANJO_USP_X_SPEED_ATTACK * (f32)fp->lr;
        fp->physics.vel_air.y = BANJO_USP_Y_SPEED_ATTACK;
        fp->motion_vars.flags.flag2 = BANJO_USP_ATTACK_PHASE_MOVE;
    }

    if (fp->motion_vars.flags.flag2 == BANJO_USP_ATTACK_PHASE_MOVE)
    {
        fp->physics.vel_air.y += attr->gravity;
    }
}
