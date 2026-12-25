/* SRD twin of src/remix/callee/rmxPeppyNSPKirbyGroundBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 1d8b1b3534f1c87e37bce4c2ebf2b86d17c7cf1e08bfa4caf1d8cfc35da36321
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeppyNSP.kirby_ground_begin_collision_ (0x80573ED8), rmxPeppyNSPKirbyGroundBeginCollision from src/remix/verified/peppy_kirby_nsp_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeppyNSPAirBeginTransition srd_pull_rmxPeppyNSPKirbyGroundBeginCollision_rmxPeppyNSPAirBeginTransition
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH53_H_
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
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define FTKIND_KIRBY                            nFTKindKirby /* Stock Kirby (8) */
#define FTKIND_JKIRBY                           48  /* 0x30: Japan Kirby */
#define PEPPY_ACTION_NSPA_BEGIN                 238 /* 0x00EE: Peppy Neutral Special Air Begin */
#define KIRBY_ACTION_PEPPY_NSP_AIR_BEGIN        408 /* 0x0198: Kirby Copied Peppy NSP Air Begin */
void rmxPeppyNSPAirBeginTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH53_H_ */
void rmxPeppyNSPAirBeginTransition(GObj *fighter_gobj)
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
        action_id = KIRBY_ACTION_PEPPY_NSP_AIR_BEGIN;
    }
    else
    {
        action_id = PEPPY_ACTION_NSPA_BEGIN;
    }

    /* 4. Transition action preserving color animation */
    ftMainSetStatus(fighter_gobj, action_id, fighter_gobj->anim_frame, 1.0f, FTSTATUS_PRESERVE_COLANIM);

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
void rmxPeppyNSPKirbyGroundBeginCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnFloor(fighter_gobj, rmxPeppyNSPAirBeginTransition);
}
