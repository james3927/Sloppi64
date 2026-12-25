/* SRD twin of src/remix/callee/rmxWarioDSPCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: aedd51cb04dc3cae3c9e5f12e1cf88a3e9cda5363fd8a6a9b61dbac15528e71f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WarioDSP.collision_ (0x80545A5C), rmxWarioDSPCollision from src/remix/verified/wario_dsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxWarioDSPBeginLanding from src/remix/verified/bulk239_wariodsp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxWarioDSPBeginLanding srd_pull_rmxWarioDSPCollision_rmxWarioDSPBeginLanding
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH23_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftanimend.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#define WARIO_DSP_STATE_MOVE  2
void rmxWarioDSPBeginLanding(GObj* fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH23_H_ */
void rmxWarioDSPCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->ga == nMPKineticsGround)
    {
        mpCommonSetFighterFallOnEdgeBreak(fighter_gobj);
    }
    else
    {
        if (fp->motion_vars.flags.flag2 == WARIO_DSP_STATE_MOVE)
        {
            mpCommonProcFighterCliff(fighter_gobj, rmxWarioDSPBeginLanding);
        }
        else
        {
            mpCommonProcFighterCliffWaitOrLanding(fighter_gobj);
        }
    }
}

// ---- pulled in: rmxWarioDSPBeginLanding from src/remix/verified/bulk239_wariodsp.c
#include <ft/fttypes.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/gu.h>
#include "rmx.h"
void rmxWarioDSPBeginLanding(GObj* fighter_gobj)
{
    FTStruct* fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterGround(fp);
    ftMainSetStatus(fighter_gobj, 0x00E2, 0.0F, 1.0F, 0x00000000);
}
