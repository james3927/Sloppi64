/* SRD twin of src/remix/callee/rmxDededeNSPSpatDeceleration.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b75f3345688e941749a12f261cd890e087f76d5de6f8270eafcdf826af430eda
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeNSP.spat_deceleration_ (0x8056CBB0), rmxDededeNSPSpatDeceleration from src/remix/verified/bulk035_dededensp_p0.c.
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
void rmxDededeNSPSpatDeceleration(GObj *gobj)
{
    RMX_CF(0x8014BF04, void (*)(GObj *, f32), ftCommonThrownCommonStarUpdatePhysics)(gobj, 10.0F);
}
