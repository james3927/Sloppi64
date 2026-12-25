/* SRD twin of src/remix/callee/rmxMewtwoUSPAirBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4f31ca780bd71e4633d25a7764d204c60780369717f1b054179ba238a317cf32
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MewtwoUSP.air_begin_collision_ (0x8055A55C), rmxMewtwoUSPAirBeginCollision from src/remix/verified/mewtwo_ssonic_usp_air_begin_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMewtwoUSPGroundBeginTransition srd_pull_rmxMewtwoUSPAirBeginCollision_rmxMewtwoUSPGroundBeginTransition
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH29_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftanimend.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <mp/mpcommon.h>
#include <gm/gmdef.h>
#include <PR/os.h>
#include "rmx.h"
#define MEWTWO_ACTION_USP_GROUND_BEGIN      234  /* 0x00EA: Mewtwo USP Ground Begin */
void rmxMewtwoUSPGroundBeginTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH29_H_ */
void rmxMewtwoUSPGroundBeginTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Set grounded physics state */
    mpCommonSetFighterGround(fp);

    /* Transition to grounded USP startup */
    ftMainSetStatus(
        fighter_gobj,
        MEWTWO_ACTION_USP_GROUND_BEGIN,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_NONE);
}
void rmxMewtwoUSPAirBeginCollision(GObj *fighter_gobj)
{
    /* Common aerial collision with cliff detection */
    mpCommonProcFighterCliff(fighter_gobj, rmxMewtwoUSPGroundBeginTransition);
}
