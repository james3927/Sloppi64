/* SRD twin of src/remix/callee/rmxSheikNSPAirBeginInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6a46172460925ee8de9ec21150245c84598da66697133e3e30e156d58a29cac5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikNSP.air_begin_interrupt_ (0x80565A64), rmxSheikNSPAirBeginInterrupt from src/remix/verified/sheik_nsp_begin_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH19_H_
#include <ft/fighter.h>
#include <ft/ftcommon.h>
#include <ft/ftparam.h>
#include <wp/weapon.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32*)((u8*)(fp) + (off)))
extern void ftCommonFallSetStatus(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH19_H_ */
static void rmxSheikNSPBeginInterruptCommon(GObj *fighter_gobj, void (*cancel_fn)(GObj *))
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if ((fp->input.pl.button_tap & fp->input.button_mask_b) ||
        (fp->input.pl.button_tap & fp->input.button_mask_a))
    {
        RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) = 1;
    }

    if (fp->input.pl.button_tap & fp->input.button_mask_z)
    {
        cancel_fn(fighter_gobj);
    }
}
void rmxSheikNSPAirBeginInterrupt(GObj *fighter_gobj)
{
    rmxSheikNSPBeginInterruptCommon(fighter_gobj, ftCommonFallSetStatus);
}
