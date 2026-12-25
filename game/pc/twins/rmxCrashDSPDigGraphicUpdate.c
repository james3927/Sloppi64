/* SRD twin of pc/callee/rmxCrashDSPDigGraphicUpdate.c (T9-9, extracted with make_callee.py).
 * source-sha256-lf: 3bed19678d1917125776678013a5fa9c2f7ecd5448ad43c665953fb4778b100a */
// SRD callee unit (make_callee.py): CrashDSP.dig_graphic_update_ (0x805810A4), rmxCrashDSPDigGraphicUpdate from src/remix/verified/bulk022_crashdsp_p2.c.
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
extern GObj **rmxCrashDigGfxSlot(FTStruct *fp);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_C_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define RMX_C_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
void rmxCrashDSPDigGraphicUpdate(GObj *gobj)
{
    f32 slope = RMX_CF(0x80161478, f32 (*)(FTStruct *), ftKirbySpecialLwGetGroundAxisYaw)(RMX_AM(RMX_C_PTR, gobj, 0x84, user_data.p));
    FTStruct *fp = RMX_AM(RMX_C_PTR, gobj, 0x84, user_data.p);
#ifdef PORT
    GObj *gfx = *rmxCrashDigGfxSlot(fp);
#else
    GObj *gfx = RMX_C_PTR(fp, 0xB1C);
#endif

    if (gfx != NULL)
    {
        DObj *root = RMX_AM(RMX_C_PTR, gfx, 0x74, obj);
        MObj *img;
        f32 vx;
        f32 k;

        RMX_AM(RMX_C_F32, root, 0x38, rotate.vec.f.z) = slope;
        img = RMX_AM(RMX_C_PTR, ((DObj *)RMX_AM(RMX_C_PTR, root, 0x10, child)), 0x80, mobj);
        vx = RMX_AM(RMX_C_F32, fp, 0x48, physics.vel_air.x);
        if (vx < 0.0F)
        {
            vx = -vx;
        }
        {
            union { u32 u; f32 f; } c;

            c.u = 0x3B400000;
            k = c.f;
        }
        RMX_AM(RMX_C_F32, img, 0x20, sub.trav) = RMX_AM(RMX_C_F32, img, 0x20, sub.trav) - vx * k;
    }
}
