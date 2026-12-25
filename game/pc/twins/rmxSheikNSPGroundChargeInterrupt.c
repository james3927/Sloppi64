/* SRD twin of src/remix/callee/rmxSheikNSPGroundChargeInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f1a201b8bb214b4610775466174cd4b153accbfb9864097bbe50c8e94e8f95b6
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikNSP.ground_charge_interrupt_ (0x80565DD8), rmxSheikNSPGroundChargeInterrupt from src/remix/verified/sheik_nsp_ground_charge_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH27_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftcommon.h>
#include <PR/os.h>
#include "rmx.h"
#ifndef PORT
extern void ftCommonEscapeSetStatus(GObj *fighter_gobj, s32 status_id);
#endif
#ifdef PORT
extern void SheikNSP_ground_shoot_initial_(GObj *fighter_gobj); RMX_XL(SheikNSP_ground_shoot_initial_, ftRemixSheikNSPGroundShootSetStatus)
static void rmxSheikNSPGroundShootInitial(GObj *fighter_gobj)
{
    SheikNSP_ground_shoot_initial_(fighter_gobj);
}
#else
void rmxSheikNSPGroundShootInitial(GObj *gobj);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH27_H_ */
void rmxSheikNSPGroundChargeInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 escape_status;

    /* Check for B or A button taps to fire needles immediately */
    if ((fp->input.pl.button_tap & fp->input.button_mask_b) ||
        (fp->input.pl.button_tap & fp->input.button_mask_a))
    {
        rmxSheikNSPGroundShootInitial(fighter_gobj);
        return;
    }

    /* Check stick deflection for ground roll / escape */
    escape_status = ftCommonEscapeGetStatus(fp);
    if (escape_status != -1)
    {
#ifdef PORT
        /* N64 a2 holds the owner. Preserve its nonzero roll window with a
         * deterministic counter shared by the host and the twin (0057). */
        ftCommonEscapeSetStatus(fighter_gobj, escape_status, -1);
#else
        ftCommonEscapeSetStatus(fighter_gobj, escape_status);
#endif
        return;
    }

    /* Check for Z-trigger / shield button tap to cancel charge into wait */
    if (fp->input.pl.button_tap & fp->input.button_mask_z)
    {
        ftCommonWaitSetStatus(fighter_gobj);
    }
}
