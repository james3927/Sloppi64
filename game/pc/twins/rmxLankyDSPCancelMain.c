/* SRD twin of src/remix/callee/rmxLankyDSPCancelMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 952983bb70f044b19d34a7d90adc6cb583addfb1662c7f8a9ce197a8514032df
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): LankyDSP.cancel_main_ (0x8058A528), rmxLankyDSPCancelMain from src/remix/verified/lanky_dsp_cancel_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#define RMX_FP_U16(fp, off) (*(u16 *)((u8 *)(fp) + (off)))
#define LANKY_DSP_CANCEL_STICK_Y                80          /* Forced stick_y on jumpsquat cancel interrupt */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH51_H_ */
void rmxLankyDSPCancelMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u16 buffered_inputs;
    u16 button_tap;

    /* Read and update accumulated input button buffer. The N64 halfword at 0x0B20 is status_vars +8 on the host
     * too (BSR's FTRemixLankyDSPCancelVars.buffered_buttons, written by cancel_initial_). turn.button_mask sits at
     * +0x0A on little-endian hosts, over the buffered tap sticks (ship gate cluster D); the LE turn.pad_0x0A is the
     * halfword at +8. */
    buffered_inputs = RMX_AM(RMX_FP_U16, fp, 0x0B20, status_vars.common.turn.pad_0x0A);
    button_tap = fp->input.pl.button_tap | buffered_inputs;
    RMX_AM(RMX_FP_U16, fp, 0x0B20, status_vars.common.turn.pad_0x0A) = button_tap;

    /* Check if current animation frame has reached or passed end */
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        /* Check jumpsquat cancel flag */
        if (RMX_FWM(RMX_FP_S32, s32, fp, 0x0B24) != 0)
        {
            fp->input.pl.stick_range.y = LANKY_DSP_CANCEL_STICK_Y;
        }

        /* Restore tap stick timers */
        *(u16 *)&fp->tap_stick_x = *(u16 *)RMX_SX(fp, 0x0B22, status_vars, 0x0A);

        /* Apply buffered button taps to input struct */
        fp->input.pl.button_tap = button_tap;

        /* Transition to idle or fall based on grounded/airborne kinetics */
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}
