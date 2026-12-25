/* SRD twin of src/remix/callee/rmxSheikNSPNeedleDestruction.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 0c610858c9397197c3e3c5c544009a480bbc8e44ec3c9bc933fc91e65ff7f588
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): SheikNSP.needle_destruction_ (0x80566498), rmxSheikNSPNeedleDestruction from src/remix/verified/bulk124_sheiknsp.c.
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
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
s32 rmxSheikNSPNeedleDestruction(GObj *weapon_gobj)
{
    f32 *pos = (f32 *)RMX_AT(DObjGetStruct(weapon_gobj), 0x1C, translate.vec.f);

    RMX_CF(0x800FF648, void (*)(f32 *, f32), efManagerDustExpandSmallMakeEffect)(pos, 1.0F);

    return 1;
}
