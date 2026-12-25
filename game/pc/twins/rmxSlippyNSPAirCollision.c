/* SRD twin of src/remix/callee/rmxSlippyNSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: abf9f17b9cce0a5ff8c75e058e8b78c0c5300c2685c58be0355f59c2129ecef8
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SlippyNSP.air_collision_ (0x8057607C), rmxSlippyNSPAirCollision from src/remix/verified/slippy_nsp_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSlippyNSPAirToGround srd_pull_rmxSlippyNSPAirCollision_rmxSlippyNSPAirToGround
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH46_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define FTKIND_JKIRBY                           48  /* 0x30: Japan Kirby */
#define SLIPPY_ACTION_NSP_GROUND                225 /* 0x00E1: Slippy Neutral Special Ground */
#define JKIRBY_ACTION_SLIPPY_NSP_GROUND         403 /* 0x0193: Kirby Copied Slippy Neutral Special Ground */
void rmxSlippyNSPAirToGround(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH46_H_ */
void rmxSlippyNSPAirToGround(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    /* Switch kinematics to grounded state */
    mpCommonSetFighterGround(fp);

    /* Select grounded action ID based on character */
    if ((fp->fkind == nFTKindKirby) || (fp->fkind == FTKIND_JKIRBY))
    {
        status_id = JKIRBY_ACTION_SLIPPY_NSP_GROUND; /* 403 / 0x0193 */
    }
    else
    {
        status_id = SLIPPY_ACTION_NSP_GROUND; /* 225 / 0x00E1 */
    }

    /* Transition action: clean state reset (flags = 0) */
    ftMainSetStatus(
        fighter_gobj,
        status_id,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_NONE);
}
void rmxSlippyNSPAirCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterLanding(fighter_gobj, rmxSlippyNSPAirToGround);
}
