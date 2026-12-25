/* SRD twin of src/remix/callee/rmxPeppyNSPGroundChargeCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c83728a97c9679c60930f2991de5a822b18c4040b16b07b18bbf8e2fed8d4ac7
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeppyNSP.ground_charge_collision_ (0x805742B0), rmxPeppyNSPGroundChargeCollision from src/remix/verified/bs_023_peppynsp_ground_charge_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxPeppyNSPAirChargeTransition from src/remix/verified/peppy_kirby_nsp_ground_collision.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeppyNSPAirChargeTransition srd_pull_rmxPeppyNSPGroundChargeCollision_rmxPeppyNSPAirChargeTransition
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
void rmxPeppyNSPAirChargeTransition(GObj *fighter_gobj);
void rmxPeppyNSPGroundChargeCollision(GObj *gobj)
{
    mpCommonProcFighterOnEdge(gobj, rmxPeppyNSPAirChargeTransition);
}

// ---- pulled in: rmxPeppyNSPAirChargeTransition from src/remix/verified/peppy_kirby_nsp_ground_collision.c
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <sys/obj.h>
#include "rmx.h"
#define FTKIND_KIRBY                            nFTKindKirby /* Stock Kirby (8) */
#define FTKIND_JKIRBY                           48  /* 0x30: Japan Kirby */
#define PEPPY_ACTION_NSPA_CHARGE                242 /* 0x00F2: Peppy Neutral Special Air Charge */
#define KIRBY_ACTION_PEPPY_NSP_AIR_CHARGE       409 /* 0x0199: Kirby Copied Peppy NSP Air Charge */
void rmxPeppyNSPAirChargeTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 action_id;

    /* 1. Set aerial kinetics */
    mpCommonSetFighterAir(fp);

    /* 2. Clamp horizontal air velocity */
    ftPhysicsClampAirVelXMax(fp);

    /* 3. Determine aerial action ID by character identity */
    if (fp->fkind == FTKIND_KIRBY || fp->fkind == FTKIND_JKIRBY)
    {
        action_id = KIRBY_ACTION_PEPPY_NSP_AIR_CHARGE;
    }
    else
    {
        action_id = PEPPY_ACTION_NSPA_CHARGE;
    }

    /* 4. Transition action preserving color animation and looping sound effects */
    ftMainSetStatus(fighter_gobj, action_id, fighter_gobj->anim_frame, 1.0f, FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_LOOPSFX);

    /* 5. Install character-appropriate on-damage callback */
    if (fp->fkind == FTKIND_KIRBY || fp->fkind == FTKIND_JKIRBY)
    {
        fp->proc_damage = ftKirbyCopySamusSpecialNProcDamage;
    }
    else
    {
        fp->proc_damage = ftSamusSpecialNProcDamage;
    }
}
