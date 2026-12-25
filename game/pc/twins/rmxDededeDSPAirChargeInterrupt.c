/* SRD twin of src/remix/callee/rmxDededeDSPAirChargeInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: aca494530363b247b3b20a4f97e93acb3687dadad9191ee52b3ff5241c3a1b2f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeDSP.air_charge_interrupt_ (0x8056E054), rmxDededeDSPAirChargeInterrupt from src/remix/verified/dedede_dsp_air_charge_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH37_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <it/itmain.h>
#include <it/item.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define DEDEDE_DSP_MINION_RUMMAGE_TIME          12          /* Minimum charge ticks before Dedede can toss minion */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH37_H_ */
void rmxDededeDSPAirChargeInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u32 action_frame_timer = RMX_AM(RMX_FP_U32, fp, 0x001C, status_total_tics);

    if (action_frame_timer >= DEDEDE_DSP_MINION_RUMMAGE_TIME)
    {
        if (!(fp->input.pl.button_hold & B_BUTTON))
        {
            ((void (*)(GObj *))RMX_VS(0x8056E240, srdBsrDededeDSPAirShootInitial))(fighter_gobj);
            return;
        }
    }

    if (fp->input.pl.button_tap & fp->input.button_mask_z)
    {
        /* The external helper at 0x8056DDCC receives the fighter struct pointer (fp) in a0 */
        ((void (*)(FTStruct *))RMX_VS(0x8056DDCC, ftRemixDededeDSPDestroyMinion))(fp);

        ftCommonFallSetStatus(fighter_gobj);
    }
}
