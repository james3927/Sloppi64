/* SRD twin of src/remix/callee/rmxCrashDSPBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b45439f1a3351e9bc6a8f528736816f71f05c38af03cd608726425ed97a3cccc
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashDSP.begin_main_ (0x80580C3C), rmxCrashDSPBeginMain from src/remix/verified/crash_dsp_begin_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH65_H_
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
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define CRASH_DSP_MAX_TIME                      180     /* Maximum underground duration timer (180 frames) */
extern void rmxCrashDSPDigGraphicUpdate(GObj *fighter_gobj);
extern void rmxCrashDSPWaitInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH65_H_ */
void rmxCrashDSPBeginMain(GObj *fighter_gobj)
{
    FTStruct *fp;

    /* 1. Update dirt pile slope graphic */
    rmxCrashDSPDigGraphicUpdate(fighter_gobj);

    /* 2. Check animation completion */
    if (fighter_gobj->anim_frame <= 0.0f)
    {
        fp = ftGetStruct(fighter_gobj);
        rmxCrashDSPWaitInitial(fighter_gobj);
        RMX_FWM(RMX_FP_S32, s32, fp, 0x0B18) = CRASH_DSP_MAX_TIME;
    }
}
