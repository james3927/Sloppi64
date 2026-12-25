/* SRD twin of pc/callee/rmxCrashDSPEndInitial.c (T9-9, extracted with make_callee.py).
 * source-sha256-lf: 405e6161122410dd28b23317c70b95d442f4fb6a2c4cf8844039607df1b3cc9a */
// SRD callee unit (make_callee.py): CrashDSP.end_initial_ (0x80580AD4), rmxCrashDSPEndInitial from src/remix/verified/bulk021_crashdsp_p2.c.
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
#define rmxCrashDSPEndInitial ftRemixCrashDSPEndInitial
#include <sys/objanim.h>
extern Vec3f *rmxCrashDigEndPos(FTStruct *fp);
extern GObj **rmxCrashDigGfxSlot(FTStruct *fp);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifdef PORT
extern void *srd_home_track_dig_end(void);
#else
extern u8 track_dig_end[];
#endif
extern void rmxPokemonAnnouncerDigAnnouncement(GObj *gobj);
#define RMX_C_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_C_U8(p, off) (*(u8 *)((u8 *)(p) + (off)))
#define RMX_C_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
#ifdef PORT
#define RMX_C_ANIM gcAddDObjAnimJoint
#undef track_dig_end
#define track_dig_end ((AObjEvent32 *)srd_home_track_dig_end())
#else
#define RMX_C_ANIM ((void (*)(void *, void *, f32))0x8000BD1C)
#endif
void rmxCrashDSPEndInitial(GObj *gobj, s32 slide_off)
{
    FTStruct *fp;
    GObj *gfx;
    s32 yvel;

    rmxPokemonAnnouncerDigAnnouncement(gobj);
    ftMainSetStatus(gobj, 0xE8, 0.0F, 1.0F, 7);
    ftMainPlayAnimEventsAll(gobj);
    fp = ftGetStruct(gobj);
#ifdef PORT
    gfx = *rmxCrashDigGfxSlot(fp);
#else
    gfx = RMX_C_PTR(fp, 0x0B1C);
#endif
    if (gfx != NULL)
    {
        DObj *top = RMX_AM(RMX_C_PTR, fp, 0x08E8, joints[0]);
        DObj *gj = RMX_AM(RMX_C_PTR, gfx, 0x74, obj);
        XObj *render = RMX_AM(RMX_C_PTR, gj, 0x58, xobjs[0]);

        RMX_AM(RMX_C_S32, gj, 0x34, rotate.vec.f.y) = RMX_AM(RMX_C_S32, top, 0x34, rotate.vec.f.y);
#ifdef PORT
        *rmxCrashDigEndPos(fp) = top->translate.vec.f;
#else
        RMX_C_S32(gfx, 0x4C) = RMX_C_S32(top, 0x1C);
        RMX_C_S32(gfx, 0x50) = RMX_C_S32(top, 0x20);
        RMX_C_S32(gfx, 0x54) = RMX_C_S32(top, 0x24);
#endif
        RMX_AM(RMX_C_U8, render, 0x05, unk05) = 2;
        RMX_C_ANIM(RMX_AM(RMX_C_PTR, gj, 0x10, child), track_dig_end, 0.0F);
    }
    fp = ftGetStruct(gobj);
    yvel = (slide_off == 0) ? 0x42700000 : 0x42200000;
    RMX_AM(RMX_C_S32, fp, 0x004C, physics.vel_air.y) = yvel; /* delay slot of the call in the asm: stored before the callee runs */
    mpCommonSetFighterAir(fp);
}
