/* SRD twin of pc/callee/rmxCrashDSPBeginInitial.c (T9-9, extracted with make_callee.py).
 * source-sha256-lf: d067b91e0cd04f3a038efe705286ae7b976a07a4ba445a6ba32e9c7c01d8cc64 */
// SRD callee unit (make_callee.py): CrashDSP.begin_initial_ (0x805808EC), rmxCrashDSPBeginInitial from src/remix/verified/bulk021_crashdsp_p0.c.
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
extern GObj *rmxCrashDSPSetupDigGfx(FTStruct *fp);
extern GObj **rmxCrashDigGfxSlot(FTStruct *fp);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
extern GObj *rmxCrashDSPCreateDigGfx(GObj *gobj);
extern void rmxPokemonAnnouncerBurrowAnnouncement(GObj *gobj);
#define RMX_C_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_C_U8(p, off) (*(u8 *)((u8 *)(p) + (off)))
#define RMX_C_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
void rmxCrashDSPBeginInitial(GObj *gobj)
{
    GObj *gfx;
    FTStruct *fp;

    ftMainSetStatus(gobj, 0xE5, 0.0F, 1.0F, 7);
    ftMainPlayAnimEventsAll(gobj);
    gfx = rmxCrashDSPCreateDigGfx(gobj);
    if (gfx != NULL)
    {
#ifndef PORT
        void *j;
        void *rt;
#endif

        rmxPokemonAnnouncerBurrowAnnouncement(gobj);
        fp = ftGetStruct(gobj);
#ifdef PORT
        RMX_CRASH_SET_DIG_GFX(fp, gfx);
#else
        RMX_C_PTR(fp, 0x0B1C) = gfx;
#endif
#ifdef PORT
#ifdef SRD_OVERRIDE_ftRemixCrashDSPSetupDigGfx
        /* This donor inlines the setup. Run exactly one copy. */
        rmxCrashDSPSetupDigGfx(fp);
#else
        fp->is_effect_attach = TRUE;
        DObjGetStruct(gfx)->xobjs[1]->kind = 0x1C;
#endif
#else
        RMX_C_U8(fp, 0x018F) = RMX_C_U8(fp, 0x018F) | 0x10; /* setup_dig_gfx_ */
        j = RMX_C_PTR(gfx, 0x74);
        rt = RMX_C_PTR(j, 0x5C);
        RMX_C_U8(rt, 0x04) = 0x1C;
#endif
    }
    fp = ftGetStruct(gobj);
    RMX_AM(RMX_C_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_C_S32, fp, 0x0180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_C_S32, fp, 0x0184, motion_vars.flags.flag2) = 0;
}
