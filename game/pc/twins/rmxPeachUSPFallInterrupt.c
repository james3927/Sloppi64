/* SRD twin of src/remix/callee/rmxPeachUSPFallInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 1c491865f32a37a57d2b1d0566a219618cf403678c143198f28663cec93474a0
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeachUSP.fall_interrupt_ (0x80583830), rmxPeachUSPFallInterrupt from src/remix/verified/peach_usp_fall_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeachUSPOpenInitial srd_pull_rmxPeachUSPFallInterrupt_rmxPeachUSPOpenInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH44_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftmario/ftmariofunctions.h>
#include <ft/ftchar/ftdonkey/ftdonkeyfunctions.h>
#include <it/itmanager.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define PEACH_ACTION_USP_OPEN                   229 /* 0x00E5: Peach USP Open */
#define PEACH_USP_STICK_Y_OPEN_THRESHOLD        40  /* Upward stick deflection required to re-open parasol */
void rmxPeachUSPOpenInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH44_H_ */
void rmxPeachUSPOpenInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    /* Transition action to USPOpen with flags = 0x0020 (keep special model parts) */
    ftMainSetStatus(fighter_gobj, PEACH_ACTION_USP_OPEN, 0.0F, 1.0F, FTSTATUS_PRESERVE_MODELPART);

    /* Play initial animation events */
    ftMainPlayAnimEventsAll(fighter_gobj);

    fp = ftGetStruct(fighter_gobj);

    /* Set temp variable 2 (motion_vars.flags.flag1) to 1 */
    fp->motion_vars.flags.flag1 = 1;

    /* Disable fast fall flag */
    fp->is_fastfall = FALSE;

    /* Reset vertical velocity */
    fp->physics.vel_air.y = 0.0F;
}
void rmxPeachUSPFallInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check if control stick Y is deflected upward past +40 threshold */
    if (fp->input.pl.stick_range.y >= PEACH_USP_STICK_Y_OPEN_THRESHOLD)
    {
        rmxPeachUSPOpenInitial(fighter_gobj);
    }
}
