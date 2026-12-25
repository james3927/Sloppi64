/* SRD twin of src/remix/callee/rmxCrashNSPAirInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ce04576dcee8b9cb092da543695c4560b5d1f42cf81db4a685a2bc1c13334ec6
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashNSP.air_initial_ (0x8057FA00), rmxCrashNSPAirInitial from src/remix/verified/bulk024_crashnsp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_FP_F32(fp, off) (*(f32 *)((u8 *)(fp) + (off)))
#define RMX_FP_U8(fp, off) (*(u8 *)((u8 *)(fp) + (off)))
void rmxCrashNSPAirInitial(GObj *gobj)
{
    FTStruct *fp;
#ifdef PORT
    GObj *spin_gobj;
#else
    volatile s32 pad;
#endif
    s32 action_id = 0x1AF;

#ifndef PORT
    (void)pad;
#endif
    if (ftGetStruct(gobj)->fkind == 0x48)
    {
        action_id = 0xE0;
    }
    ftMainSetStatus(gobj, action_id, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
#ifdef PORT
    if ((spin_gobj = ((GObj *(*)(GObj *))RMX_VS(0x8058036C, ftRemixCrashNSPCreateSpinGFX))(gobj)) != NULL)
#else
    if (((GObj *(*)(GObj *))RMX_VS(0x8058036C, ftRemixCrashNSPCreateSpinGFX))(gobj) != NULL)
#endif
    {
#ifdef PORT
        /* CrashNSP.setup_spin_gfx_ receives the effect in v0. The host takes it as argument two. */
        ((void (*)(FTStruct *, GObj *))RMX_VS(0x8057FAA0, ftRemixCrashNSPSetupSpinGFX))(ftGetStruct(gobj), spin_gobj);
#else
        ((void (*)(FTStruct *))RMX_VS(0x8057FAA0, ftRemixCrashNSPSetupSpinGFX))(ftGetStruct(gobj));
#endif
    }
    fp = ftGetStruct(gobj);
    fp->proc_shield = (void (*)(GObj *))RMX_VS(0x8057FB20, ftRemixCrashNSPShieldHit);
    RMX_AM(RMX_FP_F32, fp, 0x48, physics.vel_air.x) = RMX_AM(RMX_FP_F32, fp, 0x48, physics.vel_air.x) * 1.25F;
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;
    RMX_BC(u8, fp, 0x18D, ~7, (fp->is_absorb = 0, fp->absorb_lr = 0, fp->is_goto_attack100 = 0, fp->is_fastfall = 0));
}
