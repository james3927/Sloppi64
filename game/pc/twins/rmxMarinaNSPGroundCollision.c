/* SRD twin of src/remix/callee/rmxMarinaNSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c499d36f0a13958118097de3f5d8090cfe0ba24965ccb9f28e2199d1be0af748
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): MarinaNSP.ground_collision_ (0x80568F64), rmxMarinaNSPGroundCollision from src/remix/verified/marina_nsp_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMarinaNSPAirPullInitial from src/remix/verified/bulk085_marinansp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarinaNSPAirPullInitial srd_pull_rmxMarinaNSPGroundCollision_rmxMarinaNSPAirPullInitial
#define rmxMarinaNSPGroundToAir srd_pull_rmxMarinaNSPGroundCollision_rmxMarinaNSPGroundToAir
#define rmxMarinaNSPGrabPullSetup srd_pull_rmxMarinaNSPGroundCollision_rmxMarinaNSPGrabPullSetup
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
#define MARINA_ACTION_NSP_AIR               230  /* 0x00E6: Marina / Polygon Marina NSP Air */
#define KIRBY_ACTION_MARINA_NSP_AIR         388  /* 0x0184: Kirby copied Marina NSP Air */
void rmxMarinaNSPAirPullInitial(GObj *fighter_gobj);
void rmxMarinaNSPGroundToAir(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH32_H_ */
void rmxMarinaNSPGroundToAir(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    /* Set aerial kinetic state */
    mpCommonSetFighterAir(fp);

    /* Determine character-specific aerial status ID */
    if ((fp->fkind == nFTKindKirby) || (fp->fkind == FTKIND_JKIRBY))
    {
        status_id = KIRBY_ACTION_MARINA_NSP_AIR;
    }
    else
    {
        status_id = MARINA_ACTION_NSP_AIR;
    }

    /* Transition action preserving animation frame, color animation, and hitboxes */
    ftMainSetStatus(
        fighter_gobj,
        status_id,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_HIT);

    /* Install command grab catch callback for aerial snatch */
    ftYoshiSpecialNSetCatchParams(fp, rmxMarinaNSPAirPullInitial);
}
void rmxMarinaNSPGroundCollision(GObj *fighter_gobj)
{
    /* Common ground collision subroutine with edge slide-off enabled */
    mpCommonProcFighterOnFloor(fighter_gobj, rmxMarinaNSPGroundToAir);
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
