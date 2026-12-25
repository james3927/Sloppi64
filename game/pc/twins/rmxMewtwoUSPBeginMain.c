/* SRD twin of src/remix/callee/rmxMewtwoUSPBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b04975cda167f76571e96e7bef59a3808681a059f8d98809e3b2f533d3b8a157
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MewtwoUSP.begin_main_ (0x8055A50C), rmxMewtwoUSPBeginMain from src/remix/verified/piano_mewtwo_anim_end_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
extern void rmxMewtwoUSPMoveInitial(GObj *fighter_gobj); RMX_XL(rmxMewtwoUSPMoveInitial, ftRemixMewtwoUSPMoveSetStatus)
void rmxMewtwoUSPBeginMain(GObj *fighter_gobj)
{
    ftAnimEndCheckSetStatus(fighter_gobj, rmxMewtwoUSPMoveInitial);
}
