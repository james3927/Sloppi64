/* SRD twin of src/remix/callee/rmxPeachUSPFloatInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 37924883bae2e16fff1362fa7434297ad88eb6e389509dc6564a868e8a999508
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeachUSP.float_interrupt_ (0x80583800), rmxPeachUSPFloatInterrupt from src/remix/verified/peach_usp_float_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeachUSPCloseInitial srd_pull_rmxPeachUSPFloatInterrupt_rmxPeachUSPCloseInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH39_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftdef.h>
#include <ft/ftmain.h>
#include <ft/ftanimend.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <gm/gmcollision.h>
#include <wp/weapon.h>
#include <wp/wpyoshi/wpyoshistar.h>
#include <PR/os.h>
#include "rmx.h"
#define PEACH_ACTION_USP_CLOSE                  231 /* 0x00E7: Peach USP Parasol Close */
#define PEACH_USP_CLOSE_STATUS_FLAGS            FTSTATUS_PRESERVE_MODELPART /* 0x0020: Preserve special model parts (parasol) */
void rmxPeachUSPCloseInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH39_H_ */
void rmxPeachUSPCloseInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    /* Transition action to USPClose with flags = 0x0020 (keep special model parts) */
    ftMainSetStatus(fighter_gobj, PEACH_ACTION_USP_CLOSE, 0.0F, 1.0F, PEACH_USP_CLOSE_STATUS_FLAGS);

    /* Play initial animation events */
    ftMainPlayAnimEventsAll(fighter_gobj);

    /* Set temp variable 2 (motion_vars.flags.flag1) to 1 */
    fp = ftGetStruct(fighter_gobj);
    fp->motion_vars.flags.flag1 = 1;
}
void rmxPeachUSPFloatInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check if control stick Y is deflected downward past -39 threshold */
    if (fp->input.pl.stick_range.y < -39)
    {
        rmxPeachUSPCloseInitial(fighter_gobj);
    }
}
