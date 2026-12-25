/* SRD twin of src/remix/callee/rmxGoemonDSPPullMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ab03e8e1363115314f519f7a0637c28507d3e0730daa60790c9d1f359ef3177e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): GoemonDSP.pull_main_ (0x80571D74), rmxGoemonDSPPullMain from src/remix/verified/goemon_dsp_pull_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxGoemonDSPAttackInitial from src/remix/verified/bulk056_goemondsp_p1.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxGoemonDSPAttackInitial srd_pull_rmxGoemonDSPPullMain_rmxGoemonDSPAttackInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH18_H_
#include <ft/fighter.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftmain.h>
#include <ft/ftanimend.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftdef.h>
#include <it/item.h>
#include <PR/os.h>
extern void ftCommonThrownProcPhysics(GObj *fighter_gobj);
extern void ftCommonThrownReleaseThrownUpdateStats(GObj *fighter_gobj, s32 lr, s32 script_id, sb32 is_proc_status);
extern void ftParamSetCaptureImmuneMask(FTStruct *fp, u8 capture_immune_mask);
extern void ftCommonCaptureShoulderedSetStatus(GObj *fighter_gobj);
extern void ftDonkeyThrowFWaitSetStatus(GObj *fighter_gobj);
void rmxGoemonDSPAttackInitial(GObj *gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH18_H_ */
void rmxGoemonDSPPullMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag1 != 0)
    {
        fp->motion_vars.flags.flag1 = 0;
        fp->lr = -fp->lr;
        fp->physics.vel_ground.x = -fp->physics.vel_ground.x;
    }

    if (fp->motion_vars.flags.flag2 != 0)
    {
        ftCommonThrownProcPhysics(fp->catch_gobj);
        ftCommonThrownReleaseThrownUpdateStats(
            fp->catch_gobj,
            (fp->motion_vars.flags.flag2 == 1) ? -fp->lr : fp->lr,
            (fp->status_id == nFTCommonStatusThrowB) ? 1 : 0,
            TRUE);

        fp->motion_vars.flags.flag2 = 0;
        fp->catch_gobj = NULL;

        ftParamSetCaptureImmuneMask(fp, FTCATCHKIND_MASK_NONE);
    }

    if (fighter_gobj->anim_frame <= 0.0F)
    {
        if ((fp->fkind == nFTKindDonkey) || (fp->fkind == nFTKindNDonkey) || (fp->fkind == nFTKindGDonkey))
        {
            if (fp->status_id == nFTCommonStatusThrowF)
            {
                ftCommonCaptureShoulderedSetStatus(fp->catch_gobj);
                ftDonkeyThrowFWaitSetStatus(fighter_gobj);
                return;
            }
        }
        rmxGoemonDSPAttackInitial(fighter_gobj);
    }
}

// ---- pulled in: rmxGoemonDSPAttackInitial from src/remix/verified/bulk056_goemondsp_p1.c
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
void rmxGoemonDSPAttackInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    f32 x;

    RMX_AM(RMX_FP_S32, fp, 0x14C, ga) = 1;
    if (*RMX_AT(fp, 0x148, jumps_used) == 0)
    {
        *RMX_AT(fp, 0x148, jumps_used) = 1;
    }
    ftMainSetStatus(gobj, 0xF7, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    fp = ftGetStruct(gobj);
    x = 64.0F * (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr);
    RMX_AM(RMX_FP_S32, fp, 0x4C, physics.vel_air.y) = 0x42100000;
    *(f32 *)(RMX_AT(fp, 0x48, physics.vel_air.x)) = x;
}
