/* SRD twin of src/remix/callee/rmxRoyDSPAirWaitMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7453e6389073f1e901bed1bc47942cd4d7c256264b48f228bbb68f72b6214457
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): RoyDSP.air_wait_main_ (0x80585D38), rmxRoyDSPAirWaitMain from src/remix/verified/roy_dsp_wait_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxRoyDSPAirEndInitial srd_pull_rmxRoyDSPAirWaitMain_rmxRoyDSPAirEndInitial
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
#define ROY_ACTION_DSP_AIR_END                  245 /* 0x00F5: Roy Down Special Air End Normal (DSP_A_End) */
#define ROY_ACTION_DSP_AIR_STRONG_END           246 /* 0x00F6: Roy Down Special Air End Max Charge (DSP_A_Strong_End) */
#define ROY_DSP_MAX_CHARGE_LEVEL                21          /* Maximum charge level threshold (RoySpecial.asm:955) */
void rmxRoyDSPAirEndInitial(GObj *fighter_gobj, s32 action_id);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH51_H_ */
void rmxRoyDSPAirEndInitial(GObj *fighter_gobj, s32 action_id)
{
    ftMainSetStatus(fighter_gobj, action_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
void rmxRoyDSPAirWaitMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check if charge increment flag was pulsed */
    if (fp->motion_vars.flags.flag0 != 0)
    {
        fp->motion_vars.flags.flag0 = 0;
        RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait)++;

        /* If maximum charge level reached, transition to strong air end attack */
        if (RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) == ROY_DSP_MAX_CHARGE_LEVEL)
        {
            rmxRoyDSPAirEndInitial(fighter_gobj, ROY_ACTION_DSP_AIR_STRONG_END);
            return;
        }
    }

    /* If B is no longer held, transition to normal air end attack */
    if (!(fp->input.pl.button_hold & B_BUTTON))
    {
        rmxRoyDSPAirEndInitial(fighter_gobj, ROY_ACTION_DSP_AIR_END);
    }
}
