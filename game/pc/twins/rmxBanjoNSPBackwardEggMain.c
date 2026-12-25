/* SRD twin of pc/callee/rmxBanjoNSPBackwardEggMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: aec94ca0431bf7f4f1c3f36a901f5226e00dde82314b91ff06780c466e52cb77
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): BanjoNSP.backward_egg_main_ (0x80578408), rmxBanjoNSPBackwardEggMain from src/remix/verified/bulk005_banjonsp.c.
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
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifdef PORT
#include <ef/efmanager.h>
#include <wp/weapon.h>
#include <wp/wpmain.h>
extern void *srd_home_backward_egg_properties_struct(void);
#else
extern s32 wpMainDecLifeCheckExpire(void *wp);
extern void wpMainApplyGravityClampTVel(void *wp, u32 gravity, u32 tvel);
extern u32 backward_egg_properties_struct[];
#endif
#include "rmx.h"
s32 rmxBanjoNSPBackwardEggMain(GObj *gobj)
{
    void *wp = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    u8 *dobj;
#ifdef PORT
    const f32 *props = srd_home_backward_egg_properties_struct();
#endif

    if (wpMainDecLifeCheckExpire(wp) != 0)
    {
        dobj = (u8 *)RMX_AM(RMX_FP_PTR, gobj, 0x74, obj);
#ifdef PORT
        efManagerDustExpandSmallMakeEffect(&((DObj *)dobj)->translate.vec.f, 1.0F);
#else
        efManagerDustExpandSmallMakeEffect(dobj + 0x1C, 1.0F);
#endif
        return TRUE;
    }

#ifdef PORT
    wpMainApplyGravityClampTVel(wp, props[3], props[1]);
#else
    wpMainApplyGravityClampTVel(wp, backward_egg_properties_struct[3], backward_egg_properties_struct[1]);
#endif

    dobj = (u8 *)RMX_AM(RMX_FP_PTR, gobj, 0x74, obj);
#ifdef PORT
    ((DObj *)dobj)->rotate.vec.f.x = ((DObj *)dobj)->rotate.vec.f.x + props[5];
#else
    *(f32 *)(dobj + 0x30) = *(f32 *)(dobj + 0x30) + *(f32 *)&backward_egg_properties_struct[5];
#endif

    return FALSE;
}
