/* SRD twin of src/remix/callee/rmxRoyDSPGroundWaitMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f0a31fb64d66df4799e9f3886c97d82c351e16738021f48491a24941e75b5eed
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): RoyDSP.ground_wait_main_ (0x80585CE4), rmxRoyDSPGroundWaitMain from src/remix/verified/roy_dsp_wait_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxRoyDSPGroundEndInitial srd_pull_rmxRoyDSPGroundWaitMain_rmxRoyDSPGroundEndInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH51_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define ROY_ACTION_DSP_GROUND_END               241 /* 0x00F1: Roy Down Special Ground End Normal (DSP_G_End) */
#define ROY_ACTION_DSP_GROUND_STRONG_END        242 /* 0x00F2: Roy Down Special Ground End Max Charge (DSP_G_Strong_End) */
#define ROY_DSP_MAX_CHARGE_LEVEL                21          /* Maximum charge level threshold (RoySpecial.asm:955) */
void rmxRoyDSPGroundEndInitial(GObj *fighter_gobj, s32 action_id);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH51_H_ */
void rmxRoyDSPGroundEndInitial(GObj *fighter_gobj, s32 action_id)
{
    ftMainSetStatus(fighter_gobj, action_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
void rmxRoyDSPGroundWaitMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check if charge increment flag was pulsed */
    if (fp->motion_vars.flags.flag0 != 0)
    {
        fp->motion_vars.flags.flag0 = 0;
        RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait)++;

        /* If maximum charge level reached, transition to strong end attack */
        if (RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) == ROY_DSP_MAX_CHARGE_LEVEL)
        {
            rmxRoyDSPGroundEndInitial(fighter_gobj, ROY_ACTION_DSP_GROUND_STRONG_END);
            return;
        }
    }

    /* If B is no longer held, transition to normal end attack */
    if (!(fp->input.pl.button_hold & B_BUTTON))
    {
        rmxRoyDSPGroundEndInitial(fighter_gobj, ROY_ACTION_DSP_GROUND_END);
    }
}
