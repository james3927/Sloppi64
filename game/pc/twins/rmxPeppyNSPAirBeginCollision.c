/* SRD twin of src/remix/callee/rmxPeppyNSPAirBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: da1176b3c22d7464fc47437c12acb6a1c0a56b519cb27e282b9feeafc7b428b7
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeppyNSP.air_begin_collision_ (0x80573EFC), rmxPeppyNSPAirBeginCollision from src/remix/verified/peppy_nsp_air_begin_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeppyNSPGroundBeginTransition srd_pull_rmxPeppyNSPAirBeginCollision_rmxPeppyNSPGroundBeginTransition
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH45_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <mp/mpcommon.h>
#include <it/itmain.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define FTKIND_KIRBY                            nFTKindKirby /* 0x08: Stock Kirby (8) */
#define FTKIND_JKIRBY                           48  /* 0x30: Japan Kirby */
#define PEPPY_ACTION_NSP_GROUND_BEGIN           225 /* 0x00E1: Peppy Neutral Special Ground Begin */
#define JKIRBY_ACTION_PEPPY_NSP_GROUND_BEGIN    405 /* 0x0195: Kirby Copied Peppy Neutral Special Ground Begin */
void rmxPeppyNSPGroundBeginTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH45_H_ */
void rmxPeppyNSPGroundBeginTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    /* Switch kinetics to grounded state */
    mpCommonSetFighterGround(fp);

    /* Determine grounded action ID based on character kind */
    if ((fp->fkind == FTKIND_KIRBY) || (fp->fkind == FTKIND_JKIRBY))
    {
        status_id = JKIRBY_ACTION_PEPPY_NSP_GROUND_BEGIN; /* 405 / 0x0195 */
    }
    else
    {
        status_id = PEPPY_ACTION_NSP_GROUND_BEGIN;        /* 225 / 0x00E1 */
    }

    /* Change action to grounded blaster charge startup, preserving color animation */
    ftMainSetStatus(
        fighter_gobj,
        status_id,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_COLANIM /* 0x0002 */
    );

    /* Re-install character-appropriate on-damage callback */
    if ((fp->fkind == FTKIND_KIRBY) || (fp->fkind == FTKIND_JKIRBY))
    {
        fp->proc_damage = ftKirbyCopySamusSpecialNProcDamage; /* 0x80156E98 */
    }
    else
    {
        fp->proc_damage = ftSamusSpecialNProcDamage;          /* 0x8015D338 */
    }
}
void rmxPeppyNSPAirBeginCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterLanding(fighter_gobj, rmxPeppyNSPGroundBeginTransition);
}
