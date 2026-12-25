/* SRD twin of pc/callee/rmxBanjoNSPForwardEggMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 89f6f8296b76de4bf18a832f1e45aba4e6333350bdf1bf2108769b13db1c8fe6
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): BanjoNSP.forward_egg_main_ (0x80578380), rmxBanjoNSPForwardEggMain from src/remix/verified/bulk004_banjonsp_p2.c.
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
#include <wp/weapon.h>
#include <wp/wpmain.h>
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_B_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define RMX_B_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
s32 rmxBanjoNSPForwardEggMain(GObj *gobj)
{
    void *ws = RMX_AM(RMX_B_PTR, gobj, 0x84, user_data.p);
    u8 *props = (u8 *)RMX_RA(0x805784D0);
#ifdef PORT
    DObj *joint;
#else
    void *joint;
#endif

#ifdef PORT
    if (wpMainDecLifeCheckExpire(ws) != 0)
#else
    if (RMX_CF(0x80167FE8, s32 (*)(void *), wpMainDecLifeCheckExpire)(ws) != 0)
#endif
    {
#ifdef PORT
        efManagerDustExpandSmallMakeEffect(&DObjGetStruct(gobj)->translate.vec.f, 1.0F);
#else
        RMX_CF(0x800FF648, void (*)(f32 *, f32), efManagerDustExpandSmallMakeEffect)((f32 *)((u8 *)RMX_AM(RMX_B_PTR, gobj, 0x74, obj) + 0x1C), 1.0F);
#endif
        return 1;
    }
#ifdef PORT
    wpMainApplyGravityClampTVel(ws, RMX_B_F32(props, 0x0C), RMX_B_F32(props, 0x04));
#else
    RMX_CF(0x80168088, void (*)(void *, f32, f32), wpMainApplyGravityClampTVel)(ws, RMX_B_F32(props, 0x0C), RMX_B_F32(props, 0x04));
#endif
    joint = RMX_AM(RMX_B_PTR, gobj, 0x74, obj);
    RMX_AM(RMX_B_F32, joint, 0x30, rotate.vec.f.x) = RMX_AM(RMX_B_F32, joint, 0x30, rotate.vec.f.x) + RMX_B_F32(props, 0x14);
    return 0;
}
