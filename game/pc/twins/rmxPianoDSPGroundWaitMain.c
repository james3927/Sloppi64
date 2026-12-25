/* SRD twin of src/remix/callee/rmxPianoDSPGroundWaitMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3fd26fbfbdf98b75cd2224257c4b956731bb37f65c2a67159e3e5a9c6e7361ed
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PianoDSP.ground_wait_main_ (0x80551F8C), rmxPianoDSPGroundWaitMain from src/remix/verified/piano_dsp_wait_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH56_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftness/ftnessfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <gm/gmcollision.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define PIANO_ACTION_DSP_GROUND_END             232 /* 0x00E8: Piano DSP Ground End */
void rmxPianoDSPGroundEndInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH56_H_ */
void rmxPianoDSPGroundEndInitial(GObj *fighter_gobj)
{
    ftMainSetStatus(fighter_gobj, PIANO_ACTION_DSP_GROUND_END, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
extern void ftNessSpecialLw_UpdateReleaseLag(GObj *fighter_gobj);
void rmxPianoDSPGroundWaitMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Update minimum frame timer and B button release state */
    ftNessSpecialLw_UpdateReleaseLag(fighter_gobj);

    /* Check if minimum hold time elapsed and B is no longer held */
    if ((RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) <= 0) && (RMX_FWM(RMX_FP_S32, s32, fp, 0x0B1C) != 0))
    {
        rmxPianoDSPGroundEndInitial(fighter_gobj);
    }
}
