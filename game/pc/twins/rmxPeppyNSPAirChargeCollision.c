/* SRD twin of src/remix/callee/rmxPeppyNSPAirChargeCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 64bdb8cafa5228409d7f41e937b8c9481da6106fefd34ef9364dbf8826577f27
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeppyNSP.air_charge_collision_ (0x805742F8), rmxPeppyNSPAirChargeCollision from src/remix/verified/peppy_nsp_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeppyNSPGroundChargeTransition srd_pull_rmxPeppyNSPAirChargeCollision_rmxPeppyNSPGroundChargeTransition
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH22_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include "rmx.h"
#define FTKIND_KIRBY       nFTKindKirby /* vanilla nFTKindKirby (8) */
#define FTKIND_JKIRBY      48   /* 0x30: Japan Kirby */
#define PEPPY_ACTION_NSP_GROUND_CHARGE      226  /* 0x00E2: NSP Ground Charge */
#define KIRBY_ACTION_PEPPY_NSP_GROUND_CHARGE 406 /* 0x0196: Kirby copied Peppy NSP Ground Charge */
extern void ftKirbyCopySamusSpecialNProcDamage(GObj *fighter_gobj);
extern void ftSamusSpecialNProcDamage(GObj *fighter_gobj);
void rmxPeppyNSPGroundChargeTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH22_H_ */
void rmxPeppyNSPGroundChargeTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    mpCommonSetFighterGround(fp);

    if (fp->fkind == FTKIND_KIRBY || fp->fkind == FTKIND_JKIRBY)
    {
        status_id = KIRBY_ACTION_PEPPY_NSP_GROUND_CHARGE;
    }
    else
    {
        status_id = PEPPY_ACTION_NSP_GROUND_CHARGE;
    }

    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F,
                    FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_LOOPSFX);

    if (fp->fkind == FTKIND_KIRBY || fp->fkind == FTKIND_JKIRBY)
    {
        fp->proc_damage = ftKirbyCopySamusSpecialNProcDamage;
    }
    else
    {
        fp->proc_damage = ftSamusSpecialNProcDamage;
    }
}
sb32 rmxPeppyNSPAirChargeCollision(GObj *fighter_gobj)
{
    return mpCommonProcFighterLanding(fighter_gobj, rmxPeppyNSPGroundChargeTransition);
}
