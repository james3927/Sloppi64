/* SRD twin of src/remix/callee/rmxPeppyNSPGroundBeginInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 30b7d9c11a8a8d47b41bf4ea484290d5804bb1a9c0b76ac5455eef4c6f6a154e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeppyNSP.ground_begin_interrupt_ (0x80573DE4), rmxPeppyNSPGroundBeginInterrupt from src/remix/verified/peppy_nsp_begin_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH55_H_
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
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH55_H_ */
void rmxPeppyNSPGroundBeginInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u16 button_tap = fp->input.pl.button_tap;

    /* 1. Check for B or A button taps to buffer an early shot request */
    if ((button_tap & fp->input.button_mask_b) ||
        (button_tap & fp->input.button_mask_a))
    {
        RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) = 1;
    }

    /* 2. Check for Shield / Z button tap to cancel into standing idle */
    if (button_tap & fp->input.button_mask_z)
    {
        ftCommonWaitSetStatus(fighter_gobj);
    }
}
