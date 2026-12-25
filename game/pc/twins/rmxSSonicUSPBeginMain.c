/* SRD twin of src/remix/callee/rmxSSonicUSPBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 531e70b24b8d3873e10f4ceb44a23e42c0461699a48141efb6f1faf854c427ee
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SSonicUSP.begin_main_ (0x8056157C), rmxSSonicUSPBeginMain from src/remix/verified/piano_mewtwo_anim_end_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
extern void rmxSSonicUSPMoveInitial(GObj *fighter_gobj); RMX_XL(rmxSSonicUSPMoveInitial, ftRemixSSonicUSPMoveSetStatus)
void rmxSSonicUSPBeginMain(GObj *fighter_gobj)
{
    ftAnimEndCheckSetStatus(fighter_gobj, rmxSSonicUSPMoveInitial);
}
