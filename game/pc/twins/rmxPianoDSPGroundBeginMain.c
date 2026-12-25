/* SRD twin of src/remix/callee/rmxPianoDSPGroundBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 81e18d0ab4b80eef16ce5869f72b46083520a34b03131996af073e43395fe959
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PianoDSP.ground_begin_main_ (0x80551F3C), rmxPianoDSPGroundBeginMain from src/remix/verified/piano_mewtwo_anim_end_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
extern void rmxPianoDSPGroundWaitInitial(GObj *fighter_gobj); RMX_XL(rmxPianoDSPGroundWaitInitial, ftRemixPianoDSPGroundWaitInitialSetStatus)
void rmxPianoDSPGroundBeginMain(GObj *fighter_gobj)
{
    ftAnimEndCheckSetStatus(fighter_gobj, rmxPianoDSPGroundWaitInitial);
}
