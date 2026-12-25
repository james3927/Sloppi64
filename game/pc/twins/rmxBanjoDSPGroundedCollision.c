/* SRD twin of src/remix/callee/rmxBanjoDSPGroundedCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 968810da7580ac5459b4c80e7a15552e4f21ca7bcbc39065455e800df8c001bc
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoDSP.grounded_collision_ (0x805792FC), rmxBanjoDSPGroundedCollision from src/remix/verified/banjo_dsp_grounded_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxBanjoDSPActionChange srd_pull_rmxBanjoDSPGroundedCollision_rmxBanjoDSPActionChange
#define rmxBanjoDSPStatusCheck srd_pull_rmxBanjoDSPGroundedCollision_rmxBanjoDSPStatusCheck
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH64_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define BANJO_ACTION_DSP_GROUND_AIR             234 /* 0x00EA: Banjo DSP Ground-to-Air Descent */
void rmxBanjoDSPActionChange(GObj *fighter_gobj);
sb32 rmxBanjoDSPStatusCheck(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH64_H_ */
void rmxBanjoDSPActionChange(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 rot_z = fp->joints[nFTPartsJointTopN]->rotate.vec.f.z;

    /* 1. Set air kinetic state */
    mpCommonSetFighterAir(fp);

    /* 2. Transition to airborne slide action (preserve effects: 0x0004) */
    ftMainSetStatus(fighter_gobj, BANJO_ACTION_DSP_GROUND_AIR, 0.0f, 1.0f, FTSTATUS_PRESERVE_EFFECT);

    /* 3. Restore TopN root joint Z rotation */
    fp->joints[nFTPartsJointTopN]->rotate.vec.f.z = rot_z;

    /* 4. Restore hitlag effect callbacks */
    fp->proc_lagstart = ftParamProcPauseEffect;
    fp->proc_lagend = ftParamProcResumeEffect;
}
sb32 rmxBanjoDSPStatusCheck(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Skip if moveset flag is not active (flag1 != 1) */
    if (fp->motion_vars.flags.flag1 != 1)
    {
        return FALSE;
    }

    /* Skip if still on ground (ga != nMPKineticsAir) */
    if (fp->ga != nMPKineticsAir)
    {
        return FALSE;
    }

    /* Transition to airborne slide action */
    rmxBanjoDSPActionChange(fighter_gobj);
    return TRUE;
}
void rmxBanjoDSPGroundedCollision(GObj *fighter_gobj)
{
    /* 1. Stock Falcon Kick grounded map collision */
    ftCaptainSpecialLwDecideMapCollide(fighter_gobj);

    /* 2. Stock Falcon Kick landing check; exit if landed */
    if (ftCaptainSpecialLwBoundCheckGoto(fighter_gobj) == FALSE)
    {
        /* 3. Check for slide-off into aerial state */
        rmxBanjoDSPStatusCheck(fighter_gobj);
    }
}
