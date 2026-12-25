/* SRD twin of pc/callee/rmxCrashDSPDigGfxMain.c (T9-9, extracted with make_callee.py).
 * source-sha256-lf: 92f9c4928eb1782b7e4482efd4bd32343b390d6d0a05369f30155656431c45dd */
// SRD callee unit (make_callee.py): CrashDSP.dig_gfx_main_ (0x805811C4), rmxCrashDSPDigGfxMain from src/remix/verified/bulk023_crashdsp.c.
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
#include <ft/ftremix/ftremixhooks.h>
extern Vec3f *rmxCrashDigEndPos(FTStruct *fp);
#endif
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
extern void gcPlayAnimAll(GObj *gobj);
extern void gcEjectGObj(GObj *gobj);
#ifndef PORT
extern u32 Size_multiplier_table[];
#endif
void rmxCrashDSPDigGfxMain(GObj *gobj)
{
    Vec3f pos;
    EFStruct *ep = gobj->user_data.p;
    GObj *player_gobj;
    FTStruct *player_fp;
    DObj *joint;
#ifdef PORT
    f32 scale;
#else
    u32 scale;
#endif

#ifdef PORT
    if (ep->is_pause_effect)
#else
    if ((RMX_FP_U32(ep, 0x10) >> 31) != 0)
#endif
    {
        return;
    }
    gcPlayAnimAll(gobj);

    ep = gobj->user_data.p;
    player_gobj = (GObj *)RMX_AM(RMX_FP_PTR, ep, 0x04, fighter_gobj);
    player_fp = player_gobj->user_data.p;
#ifdef PORT
    scale = ftRemixSizeGetMultiplier(player_fp->player);
#else
    scale = Size_multiplier_table[*(u8 *)((u8 *)player_fp + 0x0D)];
#endif
    joint = *(DObj **)RMX_AT(player_gobj, 0x74, obj);
#ifdef PORT
    joint->scale.vec.f.x = scale;
    joint->scale.vec.f.y = scale;
    joint->scale.vec.f.z = scale;
#else
    RMX_FP_U32(joint, 0x40) = scale;
    RMX_FP_U32(joint, 0x44) = scale;
    RMX_FP_U32(joint, 0x48) = scale;
#endif

    if (*(f32 *)RMX_AT(gobj, 0x78, anim_frame) <= 0.0F)
    {
#ifdef PORT
        pos = *rmxCrashDigEndPos(player_fp);
        pos.y += -80.0F;
#else
        *(u32 *)&pos.x = *(u32 *)((u8 *)gobj + 0x4C);
        pos.y = *(f32 *)((u8 *)gobj + 0x50) + -80.0F;
#endif
        *(u32 *)&pos.z = 0;

        efManagerDustHeavyDoubleMakeEffect(&pos, 1, 1.0F);
        efManagerSetPrevStructAlloc(gobj->user_data.p);
        gcEjectGObj(gobj);
    }
}
