/* SRD twin of src/remix/callee/rmxDededeUSPMoveCancel.c (callee twin, written by make_callee.py).
 * source-sha256-lf: aa110d5b134a74b412891bd26077c533bbb149dd15dd297bb771186488555c09
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeUSP.move_cancel_ (0x8056C7E4), rmxDededeUSPMoveCancel from src/remix/verified/dedede_usp_move_cancel.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH43_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define DEDEDE_ACTION_USP_CANCEL                233 /* 0x00E9: Dedede USP Cancel / Special Fall Transition */
#define DEDEDE_USP_CANCEL_STICK_Y_THRESHOLD     (-39)
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH43_H_ */
void rmxDededeUSPMoveCancel(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Cancel is only permitted once Dedede reaches apex or is falling */
    if (fp->physics.vel_air.y <= 0.0F)
    {
        /* Check if B button tapped or analog stick flicked downward past -39 */
        if ((fp->input.pl.button_tap & B_BUTTON) ||
            (fp->input.pl.stick_range.y < DEDEDE_USP_CANCEL_STICK_Y_THRESHOLD))
        {
            ftMainSetStatus(fighter_gobj, DEDEDE_ACTION_USP_CANCEL, 0.0F, 1.0F, 0);
        }
    }
}
