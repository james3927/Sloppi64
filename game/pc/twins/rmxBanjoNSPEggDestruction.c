/* SRD twin of pc/callee/rmxBanjoNSPEggDestruction.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 739e706d3783b4a0e3d07c347ac2015b6306778ce472af6803602e27d87da6eb
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoNSP.egg_destruction_ (0x80578144), rmxBanjoNSPEggDestruction from src/remix/verified/bulk004_banjonsp_p0.c.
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
#ifdef PORT
#include <ef/efmanager.h>
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_B_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
s32 rmxBanjoNSPEggDestruction(GObj *gobj)
{
#ifdef PORT
    efManagerDustExpandSmallMakeEffect(&DObjGetStruct(gobj)->translate.vec.f, 1.0F);
#else
    RMX_CF(0x800FF648, void (*)(f32 *, f32), efManagerDustExpandSmallMakeEffect)((f32 *)((u8 *)RMX_AM(RMX_B_PTR, gobj, 0x74, obj) + 0x1C), 1.0F);
#endif
    return 1;
}
