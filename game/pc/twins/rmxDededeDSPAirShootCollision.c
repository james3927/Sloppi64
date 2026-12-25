/* SRD twin of src/remix/callee/rmxDededeDSPAirShootCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c44b07f4ea99dc48373fce6b10d781ffe5ceffe4aadd8bdab1de0e44decb37a6
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeDSP.air_shoot_collision_ (0x8056E4DC), rmxDededeDSPAirShootCollision from src/remix/verified/dedede_dsp_air_shoot_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeDSPAirToGround srd_pull_rmxDededeDSPAirShootCollision_rmxDededeDSPAirToGround
#endif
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
void rmxDededeDSPAirToGround(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH41_H_ */
void rmxDededeDSPAirToGround(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Switch kinematics to grounded state */
    mpCommonSetFighterGround(fp);

    /* Transition to grounded shoot action (aerial status 253 - 3 = 250) */
    ftMainSetStatus(
        fighter_gobj,
        fp->status_id - 3,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_COLANIM);

    /* Reinstall on-damage handler */
    fp->proc_damage = (void (*)(GObj *))RMX_VS(0x8056DDA8, ftRemixDededeDSPOnHit); /* the pointer stored in fp must be the original dedede_on_hit_subroutine_ (not a member, so the compiled copy lives elsewhere) */
}
void rmxDededeDSPAirShootCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterLanding(fighter_gobj, rmxDededeDSPAirToGround);
}
