/* SRD twin of src/remix/callee/rmxCrashNSPAirMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6fc77bed3791182052cb7ded99484d69129ac1b03f00686d32d3add5f0a2fb76
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashNSP.air_main_ (0x8057FDD8), rmxCrashNSPAirMain from src/remix/verified/bs_029_crashnsp_air_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#ifdef PORT
extern GObj *CrashNSP_spin_detect_item_(GObj *fighter_gobj); RMX_XL(CrashNSP_spin_detect_item_, ftRemixCrashNSPFindSpinItem)
static GObj *rmxCrashNSPSpinDetectItem(GObj *fighter_gobj)
{
    return CrashNSP_spin_detect_item_(fighter_gobj);
}
#else
GObj *rmxCrashNSPSpinDetectItem(GObj *fighter_gobj);
#endif
#ifdef PORT
extern void CrashNSP_item_fling_(GObj *item_gobj); RMX_XL(CrashNSP_item_fling_, ftRemixCrashNSPSetItemFlung)
static void rmxCrashNSPItemFling(GObj *item_gobj)
{
    CrashNSP_item_fling_(item_gobj);
}
#else
void rmxCrashNSPItemFling(GObj *item_gobj);
#endif
void rmxCrashNSPAirMain(GObj *gobj)
{
    GObj *item;
    f32 x;
    f32 ix;
    u32 vel;

    if (*(f32 *)(RMX_AT(gobj, 0x78, anim_frame)) <= 0.0F)
    {
        mpCommonSetFighterWaitOrFall(gobj);
    }
    item = rmxCrashNSPSpinDetectItem(gobj);
    if (item != NULL)
    {
        x = *(f32 *)RMX_AT((*(DObj **)RMX_AT(gobj, 0x74, obj)), 0x1C, translate.vec.f.x);
        ix = *(f32 *)RMX_AT((*(DObj **)RMX_AT(item, 0x74, obj)), 0x1C, translate.vec.f.x);
        vel = (x <= ix) ? 0x43960000 : 0xC3960000;
        *(u32 *)RMX_AT((*(ITStruct **)RMX_AT(item, 0x84, user_data.p)), 0x2C, physics.vel_air.x) = vel;
        rmxCrashNSPItemFling(item);
#ifdef PORT  /* BSR declares the FGM argument u16 and returns an unused voice pointer. */
        func_800269C0_275C0(0x5BD);
#else
        RMX_CF(0x800269C0, void (*)(s32), func_800269C0_275C0)(0x5BD);
#endif
    }
}
