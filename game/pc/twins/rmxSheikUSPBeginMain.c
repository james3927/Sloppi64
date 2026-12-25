/* SRD twin of src/remix/callee/rmxSheikUSPBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4a5235c61085481a6aa1ee349253473fdb471429c7809dc19996a9a5032f2756
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikUSP.begin_main_ (0x805650B8), rmxSheikUSPBeginMain from src/remix/verified/sheik_banjo_anim_end_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH15_H_
#include <ft/fighter.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftmain.h>
#include <PR/os.h>
#include <math.h>
#include "rmx.h"
extern void rmxSheikUSPMoveInitial(GObj *fighter_gobj); RMX_XL(rmxSheikUSPMoveInitial, ftRemixSheikUSPMoveSetStatus)
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH15_H_ */
void rmxSheikUSPBeginMain(GObj *fighter_gobj)
{
    ftAnimEndCheckSetStatus(fighter_gobj, rmxSheikUSPMoveInitial);
}
