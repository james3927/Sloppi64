/* SRD twin of src/remix/callee/rmxDededeUSPMovePhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c88f52f01f593a91da1412a6008c6c40f34d8dfc5a89ae8c113b8f062d4cdb3f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeUSP.move_physics_ (0x8056C83C), rmxDededeUSPMovePhysics from src/remix/verified/dedede_usp_move_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH37_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <it/itmain.h>
#include <it/item.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define DEDEDE_USP_GRAVITY                      2.0F        /* 0x40000000: Ascent gravity multiplier */
#define DEDEDE_USP_GRAVITY_PEAK                 0.19921875F /* 0x3E4C0000: Near-apex hover gravity multiplier */
#define DEDEDE_USP_GRAVITY_FALLING              2.5F        /* 0x40200000: Descent gravity multiplier */
#define DEDEDE_USP_MAX_FALLING                  125.0F      /* 0x42FA0000: Up Special terminal fall speed clamp */
void rmxDededeUSPApplyVerticalMovement(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH37_H_ */
void rmxDededeUSPApplyVerticalMovement(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 gravity_mult;
    f32 gravity;

    /* Select gravity multiplier based on moveset variable 2 (motion_vars.flags.flag1 at 0x0180) */
    if (fp->motion_vars.flags.flag1 == 0)
    {
        gravity_mult = DEDEDE_USP_GRAVITY;         /* 2.0F / 0x40000000 (rising) */
    }
    else if (fp->motion_vars.flags.flag1 == 1)
    {
        gravity_mult = DEDEDE_USP_GRAVITY_PEAK;    /* 0.19921875F / 0x3E4C0000 (apex hover) */
    }
    else
    {
        gravity_mult = DEDEDE_USP_GRAVITY_FALLING; /* 2.5F / 0x40200000 (falling) */
    }

    gravity = fp->attr->gravity * gravity_mult;

    /* Apply scaled vertical gravity and terminal velocity clamp (125.0F) */
    ftPhysicsApplyGravityClampTVel(fp, gravity, DEDEDE_USP_MAX_FALLING);

    /* Apply horizontal air velocity clamp and deceleration */
    ftPhysicsCheckClampAirVelXDecMax(fp, fp->attr);
}
void rmxDededeUSPMovePhysics(GObj *fighter_gobj)
{
    rmxDededeUSPApplyVerticalMovement(fighter_gobj);
}
