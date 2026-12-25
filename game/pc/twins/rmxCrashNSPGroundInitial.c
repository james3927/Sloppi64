/* SRD twin of src/remix/callee/rmxCrashNSPGroundInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7c64784cefb7d36e7636790dc92f94ff317f530b4b57f2c9ffc2f743f617e559
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashNSP.ground_initial_ (0x8057F970), rmxCrashNSPGroundInitial from src/remix/verified/bulk024_crashnsp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_FP_F32(fp, off) (*(f32 *)((u8 *)(fp) + (off)))
#ifdef PORT
#include <ef/effect.h>
#include <ft/ftremix/ftremixhooks.h>
#endif
#include "rmx.h"
void rmxCrashNSPGroundInitial(GObj *gobj)
{
    FTStruct *fp;
#ifdef PORT
    GObj *spin_gobj;
#else
    volatile s32 pad;
#endif
    s32 action_id = 0x1AE;

#ifndef PORT
    (void)pad;
#endif
    if (ftGetStruct(gobj)->fkind == 0x48)
    {
        action_id = 0xDF;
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
    RMX_AM(RMX_FP_F32, fp, 0x48, physics.vel_air.x) = RMX_AM(RMX_FP_F32, fp, 0x48, physics.vel_air.x) * 1.5F;
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;
}
