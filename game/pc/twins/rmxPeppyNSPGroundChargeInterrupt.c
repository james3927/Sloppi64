/* SRD twin of src/remix/callee/rmxPeppyNSPGroundChargeInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ada27ebca8c88b3094b0377443f4e1382009b2b7a787b5fd34bd986441231c52
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeppyNSP.ground_charge_interrupt_ (0x80574198), rmxPeppyNSPGroundChargeInterrupt from src/remix/verified/peppy_nsp_ground_charge_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH50_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftfox/ftfoxfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#ifndef PORT
extern void ftCommonEscapeSetStatus(GObj *fighter_gobj, s32 escape_status);
#endif
#ifdef PORT
extern void PeppyNSP_ground_shoot_initial_(GObj *fighter_gobj); RMX_XL(PeppyNSP_ground_shoot_initial_, ftRemixPeppyNSPGroundShootInitial)
static void rmxPeppyNSPGroundShootInitial(GObj *fighter_gobj)
{
    PeppyNSP_ground_shoot_initial_(fighter_gobj);
}
#else
void rmxPeppyNSPGroundShootInitial(GObj *arg0);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH50_H_ */
void rmxPeppyNSPGroundChargeInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 escape_status;

    /* Check for B or A button taps to discharge blaster */
    if ((fp->input.pl.button_tap & fp->input.button_mask_b) ||
        (fp->input.pl.button_tap & fp->input.button_mask_a))
    {
        rmxPeppyNSPGroundShootInitial(fighter_gobj);
        return;
    }

    /* Check for ground roll / escape inputs */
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

    /* Check for Z-trigger / shield button tap to cancel charge into idle */
    if (fp->input.pl.button_tap & fp->input.button_mask_z)
    {
        ftCommonWaitSetStatus(fighter_gobj);
    }
}
