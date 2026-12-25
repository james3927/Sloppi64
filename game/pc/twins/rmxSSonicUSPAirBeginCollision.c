/* SRD twin of src/remix/callee/rmxSSonicUSPAirBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4f2f3ff827ef01a857985c2a5aeeab87b256f1d73d9fd8353c907117f234d36e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SSonicUSP.air_begin_collision_ (0x805615CC), rmxSSonicUSPAirBeginCollision from src/remix/verified/mewtwo_ssonic_usp_air_begin_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#define SSONIC_ACTION_USP_GROUND_BEGIN      256  /* 0x0100: Super Sonic USP Ground Begin */
void rmxSSonicUSPGroundBeginTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH29_H_ */
void rmxSSonicUSPGroundBeginTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Set grounded physics state */
    mpCommonSetFighterGround(fp);

    /* Transition to grounded USP startup */
    ftMainSetStatus(
        fighter_gobj,
        SSONIC_ACTION_USP_GROUND_BEGIN,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_NONE);
}
void rmxSSonicUSPAirBeginCollision(GObj *fighter_gobj)
{
    /* Common aerial collision with cliff detection */
    mpCommonProcFighterCliff(fighter_gobj, rmxSSonicUSPGroundBeginTransition);
}
