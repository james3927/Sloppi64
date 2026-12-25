/* SRD twin of src/remix/callee/rmxBanjoDSPCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6ef4de0fe3feb8657254394c7eadc5918c115cee0571c6b31f306f9241ca1d57
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoDSP.collision_ (0x80579200), rmxBanjoDSPCollision from src/remix/verified/banjo_dragonking_dsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxBanjoDSPBeginLanding from src/remix/verified/bulk002_banjodsp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxBanjoDSPBeginLanding srd_pull_rmxBanjoDSPCollision_rmxBanjoDSPBeginLanding
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH20_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <gm/gmcollision.h>
#include <it/itmain.h>
#include <PR/os.h>
#define BANJO_ACTION_DSP_AIR_LOOP           235 /* 0x00EB: Down Special Aerial Descent Loop */
#define BANJO_DSP_PHASE_MOVE                2   /* Active descent phase in flag2 */
void rmxBanjoDSPBeginLanding(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH20_H_ */
void rmxBanjoDSPCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->ga == nMPKineticsGround)
    {
        mpCommonSetFighterFallOnEdgeBreak(fighter_gobj);
        return;
    }

    if ((fp->motion_vars.flags.flag2 == BANJO_DSP_PHASE_MOVE) ||
        (fp->status_id == BANJO_ACTION_DSP_AIR_LOOP))
    {
        mpCommonProcFighterCliff(fighter_gobj, rmxBanjoDSPBeginLanding);
    }
    else
    {
        mpCommonProcFighterCliffWaitOrLanding(fighter_gobj);
    }
}

// ---- pulled in: rmxBanjoDSPBeginLanding from src/remix/verified/bulk002_banjodsp.c
#include <ft/fttypes.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <PR/gu.h>
#include "rmx.h"
void rmxBanjoDSPBeginLanding(GObj *fighter_gobj)
{
    mpCommonSetFighterGround(ftGetStruct(fighter_gobj));
    ftMainSetStatus(fighter_gobj, 0xE8, 0.0F, 1.0F, 0);
}
