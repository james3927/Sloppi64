/* SRD twin of src/remix/callee/rmxMarinaNSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 8ab0003879cabd72faf7a1343e72bd870e5a95bd34c4e944babded14047696d8
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): MarinaNSP.air_collision_ (0x80568F88), rmxMarinaNSPAirCollision from src/remix/verified/marina_nsp_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMarinaNSPAirPullInitial from src/remix/verified/bulk085_marinansp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarinaNSPAirPullInitial srd_pull_rmxMarinaNSPAirCollision_rmxMarinaNSPAirPullInitial
#define rmxMarinaNSPAirToGround srd_pull_rmxMarinaNSPAirCollision_rmxMarinaNSPAirToGround
#define rmxMarinaNSPGrabPullSetup srd_pull_rmxMarinaNSPAirCollision_rmxMarinaNSPGrabPullSetup
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH32_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftchar/ftyoshi/ftyoshifunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#define FTKIND_JKIRBY                       48   /* 0x30: Japan Kirby */
#define MARINA_ACTION_NSP_GROUND            225  /* 0x00E1: Marina / Polygon Marina NSP Ground */
#define KIRBY_ACTION_MARINA_NSP_GROUND      383  /* 0x017F: Kirby copied Marina NSP Ground */
void rmxMarinaNSPAirPullInitial(GObj *fighter_gobj);
void rmxMarinaNSPAirToGround(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH32_H_ */
void rmxMarinaNSPAirToGround(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    /* Set grounded kinetic state */
    mpCommonSetFighterGround(fp);

    /* Determine character-specific grounded status ID */
    if ((fp->fkind == nFTKindKirby) || (fp->fkind == FTKIND_JKIRBY))
    {
        status_id = KIRBY_ACTION_MARINA_NSP_GROUND;
    }
    else
    {
        status_id = MARINA_ACTION_NSP_GROUND;
    }

    /* Transition action preserving animation frame, color animation, and hitboxes */
    ftMainSetStatus(
        fighter_gobj,
        status_id,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_HIT);

    /* Re-install command grab catch callback */
    ftYoshiSpecialNSetCatchParams(fp, rmxMarinaNSPAirPullInitial);
}
void rmxMarinaNSPAirCollision(GObj *fighter_gobj)
{
    /* Common aerial collision subroutine (transition on landing, no ledge grab) */
    mpCommonProcFighterLanding(fighter_gobj, rmxMarinaNSPAirToGround);
}

// ---- pulled in: rmxMarinaNSPAirPullInitial from src/remix/verified/bulk085_marinansp.c
#include <ft/fttypes.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
extern void rmxMarinaNSPGrabPullSetup(GObj *fighter_gobj);
#define RMX_FP_F32(fp, off) (*(f32 *)((u8 *)(fp) + (off)))
void rmxMarinaNSPAirPullInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 char_id = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);
    s32 action_id;
    f32 vel_x;

    if (char_id == 8)
    {
        action_id = 0x185;
    }
    else if (char_id == 0x30)
    {
        action_id = 0x185;
    }
    else
    {
        action_id = 0xE7;
    }
    
    ftMainSetStatus(fighter_gobj, action_id, 0.0F, 1.0F, 2);
    ftMainPlayAnimEventsAll(fighter_gobj);
    rmxMarinaNSPGrabPullSetup(fighter_gobj);
    
    fp = ftGetStruct(fighter_gobj);
    vel_x = RMX_AM(RMX_FP_F32, fp, 0x048, physics.vel_air.x) * 0.5F;
    
    RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0184, motion_vars.flags.flag2) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x004C, physics.vel_air.y) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) = 0;
    RMX_AM(RMX_FP_F32, fp, 0x048, physics.vel_air.x) = vel_x;
}
void rmxMarinaNSPGrabPullSetup(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftParamSetCaptureImmuneMask(fp, 0x3F);
    *(GObj **)RMX_AT(fp, 0x0840, catch_gobj) = *(GObj **)RMX_AT(fp, 0x0830, search_gobj);
}
