/* SRD twin of pc/callee/rmxGoemonNSPEffectProjectileMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6063c2e24019e66256ce4d4967d3f1adb3e85fbc9ce7bdd672c95942a7e25026
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.effect_projectile_main_ (0x80571028), rmxGoemonNSPEffectProjectileMain from src/remix/verified/bulk061_goemonnsp.c.
#ifndef PORT
#include "rmx_n64.h"
#endif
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
#include <wp/weapon.h>
#ifdef PORT
#include <ft/ftremix/goemon/ftremixgoemonryo.h>
#define RYO_VARS(wp) ((FTRemixGoemonRyoVars *)&((WPStruct *)(wp))->weapon_vars)
#else
#define RYO_VARS(wp) (wp)
#endif
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
s32 rmxGoemonNSPEffectProjectileMain(GObj *gobj)
{
    void *sp = RMX_AM(RMX_FP_PTR, (GObj *)gobj, 0x84, user_data.p);
    void *ryo;
    void *dst;

    if (RMX_AM(RMX_FP_S32, RYO_VARS(sp), 0x1B4, charge_flag) != 0)
    {
        return 1;
    }
    ryo = RMX_AM(RMX_FP_PTR, (GObj *)RMX_AM(RMX_FP_PTR, RYO_VARS(sp), 0x1B8, linked_gobj), 0x74, obj);
    if (ryo == NULL)
    {
        return 1;
    }
    dst = RMX_AM(RMX_FP_PTR, (GObj *)gobj, 0x74, obj);
    RMX_AM(RMX_FP_S32, (DObj *)dst, 0x1C, translate.vec.f.x) = RMX_AM(RMX_FP_S32, (DObj *)ryo, 0x1C, translate.vec.f.x);
    RMX_AM(RMX_FP_S32, (DObj *)dst, 0x20, translate.vec.f.y) = RMX_AM(RMX_FP_S32, (DObj *)ryo, 0x20, translate.vec.f.y);
    RMX_AM(RMX_FP_S32, (DObj *)dst, 0x24, translate.vec.f.z) = RMX_AM(RMX_FP_S32, (DObj *)ryo, 0x24, translate.vec.f.z);
    return 0;
}
