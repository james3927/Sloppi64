/* SRD twin of src/remix/callee/rmxMarinaUSPMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: bd9af027ad6a372f0fea07ba8937478d4e3b4438e1876de7139a70cbcd25c901
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarinaUSP.main_ (0x8056923C), rmxMarinaUSPMain from src/remix/verified/marth_marina_usp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSpecialFallLandingFSMMain srd_pull_rmxMarinaUSPMain_rmxSpecialFallLandingFSMMain
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH8_H_
#include <ft/fighter.h>
#include <ft/ftcommon.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include "rmx.h"
#define MARTH_MARINA_USP_LANDING_FSM (0.375f) /* lui t6, 0x3EC0 (0x3EC00000 = 0.375f) */
void rmxSpecialFallLandingFSMMain(GObj *fighter_gobj, f32 landing_fsm);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH8_H_ */
void rmxSpecialFallLandingFSMMain(GObj *fighter_gobj, f32 landing_fsm)
{
    /*
     * Check if animation end has been reached.
     * In MIPS:
     *   lwc1    $f6, 0x0078(a0)     // anim_frame
     *   mtc1    r0, $f4             // 0.0f
     *   c.le.s  $f6, $f4            // anim_frame <= 0.0f
     *   bc1fl   _end
     */
    if (fighter_gobj->anim_frame <= 0.0f)
    {
        /*
         * Transition into Special Fall (0x801438F0):
         * a0 = fighter_gobj
         * a1 = 1.0f (drift)
         * a2 = 0    (unknown = FALSE)
         * a3 = 1    (is_fall_accelerate = TRUE)
         * sp+0x10 = 0 (is_goto_landing = FALSE)
         * sp+0x14 = landing_fsm (0.375f)
         * sp+0x18 = 0 (is_allow_interrupt = FALSE)
         */
        ftCommonFallSpecialSetStatus(
            fighter_gobj,
            1.0F,
            FALSE,
            TRUE,
            FALSE,
            landing_fsm,
            FALSE
        );
    }
}
void rmxMarinaUSPMain(GObj *fighter_gobj)
{
    rmxSpecialFallLandingFSMMain(fighter_gobj, MARTH_MARINA_USP_LANDING_FSM);
}
