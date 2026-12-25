/* SRD twin of src/remix/callee/rmxConkerUSPMainAir.c (callee twin, written by make_callee.py).
 * source-sha256-lf: bf73849caef2521c964d422645158b2aea12e9494aa716eb7efa83b97ffd8dc1
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerUSP.main_air (0x805564D8), rmxConkerUSPMainAir from src/remix/verified/conker_usp_main_air.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH17_H_
#include <ft/fighter.h>
#include <ft/ftcommon.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include "rmx.h"
#define CONKER_ACTION_USP_DESCENT_LOOP     230  /* 0x00E6: Up Special Descent Loop */
#define CONKER_USP_LANDING_FSM             0.35F /* 0x3EB33333 */
extern void ftCommonFallSpecialSetStatus(GObj *fighter_gobj, f32 drift, sb32 unknown, sb32 is_fall_accelerate,
                                        sb32 is_goto_landing, f32 landing_lag, sb32 is_allow_interrupt);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH17_H_ */
void rmxConkerUSPMainAir(GObj *fighter_gobj)
{
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        FTStruct *fp = ftGetStruct(fighter_gobj);

        if (fp->input.pl.button_hold & B_BUTTON)
        {
            ftMainSetStatus(fighter_gobj, CONKER_ACTION_USP_DESCENT_LOOP, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
            ftMainPlayAnimEventsAll(fighter_gobj);
        }
        else
        {
            ftCommonFallSpecialSetStatus(fighter_gobj, 1.0F, FALSE, TRUE, FALSE, CONKER_USP_LANDING_FSM, FALSE);
        }
    }
}
