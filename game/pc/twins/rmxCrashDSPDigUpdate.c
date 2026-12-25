/* SRD twin of pc/callee/rmxCrashDSPDigUpdate.c (T9-9, extracted with make_callee.py).
 * source-sha256-lf: 0aadcbb7b4f09f480a0e4568e65408bbef9188abe39c9c3786261fcaa321316b */
// SRD callee unit (make_callee.py): CrashDSP.dig_update_ (0x80581108), rmxCrashDSPDigUpdate from src/remix/verified/bulk022_crashdsp_p2.c.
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
#include "rmx.h"
#ifdef PORT
#include <ef/efmanager.h>
#include <gm/gmrumble.h>
extern GObj **rmxCrashDigGfxSlot(FTStruct *fp);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_C_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_C_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define RMX_C_U8(p, off) (*(u8 *)((u8 *)(p) + (off)))
#define RMX_C_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
void rmxCrashDSPDigUpdate(GObj *gobj)
{
    FTStruct *fp = RMX_AM(RMX_C_PTR, gobj, 0x84, user_data.p);
    s32 timer;
    Vec3f pos;

#ifdef PORT
    if (*rmxCrashDigGfxSlot(fp) != NULL)
#else
    if (RMX_C_PTR(fp, 0xB1C) != NULL)
#endif
    {
#ifdef PORT
        /* BSR treats either sign of zero as stationary. */
        if (fp->physics.vel_air.x != 0.0F)
#else
        if (RMX_C_S32(fp, 0x48) != 0)
#endif
        {
            timer = RMX_FWM(RMX_C_S32, s32, fp, 0xB18) - RMX_FWM(RMX_C_S32, s32, fp, 0xB20);
            if ((timer & 0xF) == 0)
            {
                Vec3f *p = RMX_AM(RMX_C_PTR, fp, 0x78, coll_data.p_translate);
                union { u32 u; f32 f; } c;

                c.u = 0x430C0000;
                pos.x = RMX_AM(RMX_C_F32, p, 0, x) - (f32)RMX_AM(RMX_C_S32, fp, 0x44, lr) * c.f;
                *(s32 *)&pos.y = RMX_AM(RMX_C_S32, p, 4, y);
                pos.z = 0.0F;
#ifdef PORT
                efManagerDustLightMakeEffect(&pos, RMX_AM(RMX_C_S32, fp, 0x44, lr), 1.0F);
#else
                ((void (*)(Vec3f *, s32, f32))0x800FF048)(&pos, RMX_AM(RMX_C_S32, fp, 0x44, lr), 1.0F);
#endif
                if ((timer & 0x1F) == 0)
                {
#ifdef PORT
                    func_800269C0_275C0(132);
#else
                    ((void (*)(s32))0x800269C0)(132);
#endif
                    RMX_CF(0x80115530, void (*)(s32, s32, s32), gmRumbleSetPlayerRumbleParams)(RMX_AM(RMX_C_U8, fp, 0xD, player), 0, 30);
                }
            }
        }
    }
}
