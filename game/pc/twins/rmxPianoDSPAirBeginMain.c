/* SRD twin of src/remix/callee/rmxPianoDSPAirBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6164cf541a7e9c7002c0c7cc0a545abfb04469724472ed550526d012f2378b42
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PianoDSP.air_begin_main_ (0x80551F64), rmxPianoDSPAirBeginMain from src/remix/verified/piano_mewtwo_anim_end_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
extern void rmxPianoDSPAirWaitInitial(GObj *fighter_gobj); RMX_XL(rmxPianoDSPAirWaitInitial, ftRemixPianoDSPAirWaitInitialSetStatus)
void rmxPianoDSPAirBeginMain(GObj *fighter_gobj)
{
    ftAnimEndCheckSetStatus(fighter_gobj, rmxPianoDSPAirWaitInitial);
}
