/* SRD twin of src/remix/callee/rmxDededeDSPAirChargeCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6d9c8904728ea2992723930774cbe14dd057d4c3eea1934db333d1a3442d37ba
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeDSP.air_charge_collision_ (0x8056E0EC), rmxDededeDSPAirChargeCollision from src/remix/verified/dedede_dsp_air_charge_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeDSPGroundChargeTransition srd_pull_rmxDededeDSPAirChargeCollision_rmxDededeDSPGroundChargeTransition
#endif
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
#define DEDEDE_ACTION_DSPG_CHARGE               249 /* 0x00F9: Dedede DSP Ground Charge */
#define DEDEDE_DSP_CHARGE_STATUS_FLAGS          (FTSTATUS_PRESERVE_LOOPSFX | FTSTATUS_PRESERVE_COLANIM) /* 0x0802 */
extern void rmxDededeDSPOnDamage(GObj *fighter_gobj); RMX_XL(rmxDededeDSPOnDamage, ftRemixDededeDSPOnHit)
void rmxDededeDSPGroundChargeTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH40_H_ */
void rmxDededeDSPGroundChargeTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterGround(fp);

    ftMainSetStatus(
        fighter_gobj,
        DEDEDE_ACTION_DSPG_CHARGE,
        fighter_gobj->anim_frame,
        1.0F,
        DEDEDE_DSP_CHARGE_STATUS_FLAGS);

    fp->proc_damage = rmxDededeDSPOnDamage;
}
void rmxDededeDSPAirChargeCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterLanding(fighter_gobj, rmxDededeDSPGroundChargeTransition);
}
