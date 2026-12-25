/* SRD twin of src/remix/callee/rmxRoyDSPGroundBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: da5a1a3ca248aae1aab8033be35def5349c163dcede28c6a3c714db4f70e194a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): RoyDSP.ground_begin_main_ (0x80585C44), rmxRoyDSPGroundBeginMain from src/remix/verified/goemon_roy_nsp_dsp_begin_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxRoyDSPGroundEndInitial from src/remix/verified/bulk118_roydsp_p1.c, rmxRoyDSPGroundWaitInitial from src/remix/verified/bs_004_roydsp_ground_wait_initial.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxRoyDSPGroundEndInitial srd_pull_rmxRoyDSPGroundBeginMain_rmxRoyDSPGroundEndInitial
#define rmxRoyDSPGroundWaitInitial srd_pull_rmxRoyDSPGroundBeginMain_rmxRoyDSPGroundWaitInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH15_H_
#include <ft/fighter.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftmain.h>
#include <PR/os.h>
#include <math.h>
void rmxRoyDSPGroundEndInitial(GObj *arg0, s32 arg1);
void rmxRoyDSPGroundWaitInitial(GObj *gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH15_H_ */
static void rmxBeginMainHelper(GObj *fighter_gobj, void (*release_fn)(GObj *), void (*wait_fn)(GObj *))
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if ((fp->motion_vars.flags.flag1 != 0) && !(fp->input.pl.button_hold & B_BUTTON))
    {
        release_fn(fighter_gobj);
    }
    else
    {
        ftAnimEndCheckSetStatus(fighter_gobj, wait_fn);
    }
}
#ifdef PORT
static void royReleaseGround(GObj *fighter_gobj)
{
    /* The assembly leaves a1 unset. Use the host's DSPG_End status for the callback. */
    rmxRoyDSPGroundEndInitial(fighter_gobj, 0xF1);
}
#endif
void rmxRoyDSPGroundBeginMain(GObj *fighter_gobj)
{
#ifdef PORT
    rmxBeginMainHelper(fighter_gobj, royReleaseGround, rmxRoyDSPGroundWaitInitial);
#else
    rmxBeginMainHelper(fighter_gobj, rmxRoyDSPGroundEndInitial, rmxRoyDSPGroundWaitInitial);
#endif
}

// ---- pulled in: rmxRoyDSPGroundEndInitial from src/remix/verified/bulk118_roydsp_p1.c
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/gu.h>
#include "rmx.h"
void rmxRoyDSPGroundEndInitial(GObj *arg0, s32 arg1)
{
    ftMainSetStatus(arg0, arg1, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(arg0);
}

// ---- pulled in: rmxRoyDSPGroundWaitInitial from src/remix/verified/bs_004_roydsp_ground_wait_initial.c
void rmxRoyDSPGroundWaitInitial(GObj *gobj)
{
    ftMainSetStatus(gobj, 0xF0, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
}
