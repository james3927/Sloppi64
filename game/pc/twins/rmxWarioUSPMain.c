/* SRD twin of src/remix/callee/rmxWarioUSPMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 0901539fd3151caaf13e116d8edf18ec258c6f9c5b111c614e0ac04433690a1e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WarioUSP.main_ (0x8054547C), rmxWarioUSPMain from src/remix/verified/bulk153_wariousp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxWarioUSPMain(GObj *gobj)
{
    if (gobj->anim_frame <= 0.0F)
    {
        ftCommonFallSpecialSetStatus(gobj, 1.0F, FALSE, TRUE, FALSE, 0.25F, FALSE);
    }
}
