/* SRD twin of src/remix/callee/rmxCrashDSPBeginInitialFromDive.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c05375fe02b1a189727bad2b71b331e286dfc9bdfda498a8e579197fc891065e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashDSP.begin_initial_from_dive_ (0x80580BA8), rmxCrashDSPBeginInitialFromDive from src/remix/verified/bulk022_crashdsp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_C_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_C_U8(p, off) (*(u8 *)((u8 *)(p) + (off)))
#define RMX_C_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
#ifdef PORT
extern GObj *ftRemixCrashDSPCreateDigGfx(GObj *);
extern GObj **srdBsrCrashDigGfxSlot(FTStruct *fp);
#endif
void rmxCrashDSPBeginInitialFromDive(GObj *gobj)
{
    FTStruct *fp;
    GObj *gfx;
    volatile s32 pad;

    (void)pad;
    RMX_CF(0x800DEE98, void (*)(FTStruct *), mpCommonSetFighterGround)(ftGetStruct(gobj));
    ftMainSetStatus(gobj, 0xE5, 20.0F, 1.0F, 7);
    ftMainPlayAnimEventsAll(gobj);
    gfx = ((GObj *(*)(GObj *))RMX_VS(0x8058101C, ftRemixCrashDSPCreateDigGfx))(gobj);
    if (gfx != NULL)
    {
        DObj *j;

        fp = ftGetStruct(gobj);
#ifdef PORT
        /* Keep the move timer intact. The host moved this pointer beyond it. */
        RMX_CRASH_SET_DIG_GFX(fp, gfx);
#else
        RMX_AM(RMX_C_PTR, fp, 0x0B1C, status_vars.common.twister.tornado_gobj) = gfx;
#endif
        RMX_BS(u8, fp, 0x18F, 0x10, fp->is_effect_attach = 1); /* setup_dig_gfx_ */
        j = RMX_AM(RMX_C_PTR, gfx, 0x74, obj);
        RMX_AM(RMX_C_U8, ((XObj *)RMX_AM(RMX_C_PTR, j, 0x5C, xobjs[1])), 0x04, kind) = 0x1C;
        j = RMX_AM(RMX_C_PTR, ((DObj *)RMX_AM(RMX_C_PTR, gfx, 0x74, obj)), 0x10, child);
#ifdef PORT
        j->anim_wait = 3.0F;
#else
        RMX_AM(RMX_C_S32, j, 0x74, anim_wait) = 0x40400000;
#endif
#ifdef PORT
        func_800269C0_275C0(45);
#else
        RMX_CF(0x800269C0, void (*)(s32), func_800269C0_275C0)(45);
#endif
#ifdef PORT
        func_800269C0_275C0(220);
#else
        RMX_CF(0x800269C0, void (*)(s32), func_800269C0_275C0)(220);
#endif
    }
    fp = ftGetStruct(gobj);
    RMX_AM(RMX_C_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_C_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_C_S32, fp, 0x184, motion_vars.flags.flag2) = 0;
}
