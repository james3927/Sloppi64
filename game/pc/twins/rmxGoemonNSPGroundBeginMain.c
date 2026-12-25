/* SRD twin of src/remix/callee/rmxGoemonNSPGroundBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6a5e8b79f6fb0c51899432727db07006c4d6ea462a79ba3c4d192f38d2527dfb
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): GoemonNSP.ground_begin_main_ (0x805705E4), rmxGoemonNSPGroundBeginMain from src/remix/verified/goemon_roy_nsp_dsp_begin_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxGoemonNSPGroundEndInitial from src/remix/verified/bulk058_goemonnsp_p2.c, rmxGoemonNSPGroundWaitInitial from src/remix/verified/bulk058_goemonnsp_p1.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxGoemonNSPGroundEndInitial srd_pull_rmxGoemonNSPGroundBeginMain_rmxGoemonNSPGroundEndInitial
#define rmxGoemonNSPGroundWaitInitial srd_pull_rmxGoemonNSPGroundBeginMain_rmxGoemonNSPGroundWaitInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH15_H_
#include <ft/fighter.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftmain.h>
#include <PR/os.h>
#include <math.h>
void rmxGoemonNSPGroundEndInitial(GObj *gobj);
void rmxGoemonNSPGroundWaitInitial(GObj *gobj);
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
void rmxGoemonNSPGroundBeginMain(GObj *fighter_gobj)
{
    rmxBeginMainHelper(fighter_gobj, rmxGoemonNSPGroundEndInitial, rmxGoemonNSPGroundWaitInitial);
}

// ---- pulled in: rmxGoemonNSPGroundEndInitial from src/remix/verified/bulk058_goemonnsp_p2.c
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
void rmxGoemonNSPGroundEndInitial(GObj *gobj)
{
    FTStruct *fp;
    s32 status_id;

    fp = ftGetStruct(gobj);
    
    if (fp->fkind == 8) {
        status_id = 0x18f;
    } else if (fp->fkind == 0x30) {
        status_id = 0x18f;
    } else {
        status_id = 0xeb;
    }

    ftMainSetStatus(gobj, status_id, 0.0f, 1.0f, 0);
    ftMainPlayAnimEventsAll(gobj);
}

// ---- pulled in: rmxGoemonNSPGroundWaitInitial from src/remix/verified/bulk058_goemonnsp_p1.c
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
void rmxGoemonNSPGroundWaitInitial(GObj *gobj)
{
    s32 id = RMX_AM(RMX_FP_S32, ftGetStruct(gobj), 8, fkind);
    s32 status = 0xE6;

    if ((id == 8) || (id == 0x30))
    {
        status = 0x18A;
    }
    ftMainSetStatus(gobj, status, 0.0F, 1.0F, 0x800);
    ftMainPlayAnimEventsAll(gobj);
}
