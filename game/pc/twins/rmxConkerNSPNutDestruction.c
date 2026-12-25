/* SRD twin of pc/callee/rmxConkerNSPNutDestruction.c (callee twin, written by make_callee.py).
 * source-sha256-lf: dd7427fa37d6cc3367706960f6cf04ac032a331037e1854c15a1579d12d61548
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerNSP.nut_destruction_ (0x80556F10), rmxConkerNSPNutDestruction from src/remix/verified/turbo_conker_nsp_nut_destruction.c.
#ifndef PORT
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
sb32 rmxConkerNSPNutDestruction(GObj *item_gobj)
{
    efManagerDustExpandSmallMakeEffect((Vec3f *)RMX_AT(((DObj *)item_gobj->obj), 0x1C, translate.vec.f), 1.0F);
    return TRUE;
}
