/* SRD twin of pc/units/t9/rmxYoungLinkDSPMovingMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: dd11d8dbc424ecdd0fbf692e10a4cf9334064c9343c0a02fbaf6aa701a8fbdff
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): YoungLinkDSP.moving_main_ (0x80542578), rmxYoungLinkDSPMovingMain from src/remix/verified/bulk170_younglinkdsp.c.
// verified-sha256-lf: efda6af7f6ba397738ebddcc8e896cf980c251735070a1232a6f06e7482acf53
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
#define RMX_IT_S32(ip, off) (*(s32 *)((u8 *)(ip) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
extern void itLinkBombExplodeInitVars(GObj *item_gobj);
extern sb32 itMainCheckSetColAnimID(GObj *item_gobj, s32 colanim_id, s32 duration);
extern void itLinkBombExplodeWaitUpdateScale(GObj *item_gobj);
extern LBParticle *efManagerDustLightMakeEffect(Vec3f *pos, s32 lr, f32 f_index);
s32 rmxYoungLinkDSPMovingMain(GObj *volatile gobj)
{
    /* Keep gobj in its home slot (0x20(sp)) and ip at 0x1c(sp) across calls
     * so IDO 7.1 -O2 emits the original 0x20-byte frame with ra at 0x14(sp)
     * and no saved s-registers.
     */
    ITStruct *volatile ip = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    s32 timer;

    timer = RMX_AM(RMX_IT_S32, ip, 0x2C0, lifetime);
    if (timer == 0)
    {
        itLinkBombExplodeInitVars(gobj);
        timer = RMX_AM(RMX_IT_S32, ip, 0x2C0, lifetime);
    }
    /* 96.0F = 0x42C00000 exact; keep signed-int-to-float comparisons. */
    if ((f32)timer == 96.0F)
    {
        itMainCheckSetColAnimID(gobj, 0x4F, 0x60);
        timer = RMX_AM(RMX_IT_S32, ip, 0x2C0, lifetime);
        *(s16 *)(RMX_AT(ip, 0x354, item_vars.linkbomb.scale_id)) = 1;
    }
    if ((f32)timer < 96.0F)
    {
        itLinkBombExplodeWaitUpdateScale(gobj);
        timer = RMX_AM(RMX_IT_S32, ip, 0x2C0, lifetime);
    }

    /* addiu wraps modulo 2^32. */
    RMX_AM(RMX_IT_S32, ip, 0x2C0, lifetime) = (s32)((u32)timer - 1U);
    if ((RMX_AM(RMX_IT_S32, ip, 0x2C0, lifetime) & 7) == 0)
    {
        /* 1.0F = 0x3F800000 exact, passed in a2 after pointer and s32 args. */
        efManagerDustLightMakeEffect(
            (Vec3f *)(RMX_AT((DObj *)RMX_AM(RMX_FP_PTR, gobj, 0x74, obj), 0x1C, translate.vec.f)),
            RMX_AM(RMX_IT_S32, ip, 0x24, lr), 1.0F);
    }
    return 0;
}
