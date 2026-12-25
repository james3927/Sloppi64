/* SRD twin of src/remix/callee/rmxPianoDSPAirWaitMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 1f30428983144cbf1eadef2cb5bdbfa856e22a835e170b36f68f3d27d511abf1
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PianoDSP.air_wait_main_ (0x80551FD4), rmxPianoDSPAirWaitMain from src/remix/verified/piano_dsp_wait_main.c.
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
#define PIANO_ACTION_DSP_AIR_END                236 /* 0x00EC: Piano DSP Air End */
void rmxPianoDSPAirEndInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH56_H_ */
void rmxPianoDSPAirEndInitial(GObj *fighter_gobj)
{
    ftMainSetStatus(fighter_gobj, PIANO_ACTION_DSP_AIR_END, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
extern void ftNessSpecialLw_UpdateReleaseLag(GObj *fighter_gobj);
void rmxPianoDSPAirWaitMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Update minimum frame timer and B button release state */
    ftNessSpecialLw_UpdateReleaseLag(fighter_gobj);

    /* Check if minimum hold time elapsed and B is no longer held */
    if ((RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) <= 0) && (RMX_FWM(RMX_FP_S32, s32, fp, 0x0B1C) != 0))
    {
        rmxPianoDSPAirEndInitial(fighter_gobj);
    }
}
