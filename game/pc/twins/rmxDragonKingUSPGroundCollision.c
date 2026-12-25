/* SRD twin of src/remix/callee/rmxDragonKingUSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 0a35cfdc675aa4a5100bcf5e70cf6e797997e4a9c74475a2a3434391c7e1825d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): DragonKingUSP.ground_collision_ (0x8057D65C), rmxDragonKingUSPGroundCollision from src/remix/verified/dragonking_usp_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDragonKingUSPAirPullInitial from src/remix/verified/w3_8057d3cc_dragonkingusp_air_pull_initial.c, rmxDragonKingUSPThrowSetup from src/remix/verified/w3_8057d4a8_dragonkingusp_throw_setup.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDragonKingUSPAirPullInitial srd_pull_rmxDragonKingUSPGroundCollision_rmxDragonKingUSPAirPullInitial
#define rmxDragonKingUSPThrowSetup srd_pull_rmxDragonKingUSPGroundCollision_rmxDragonKingUSPThrowSetup
#define rmxDragonKingUSPGroundToAir srd_pull_rmxDragonKingUSPGroundCollision_rmxDragonKingUSPGroundToAir
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH61_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftchar/ftyoshi/ftyoshifunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define DRAGONKING_ACTION_USP_AIR               241 /* 0x00F1: Up Special Air (USPAir) */
void rmxDragonKingUSPAirPullInitial(GObj *fighter_gobj);
void rmxDragonKingUSPGroundToAir(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH61_H_ */
void rmxDragonKingUSPGroundToAir(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Switch fighter kinetics to airborne state */
    mpCommonSetFighterAir(fp);

    /* Install Falcon Dive catch/grab callback to maintain command grab stability */
    fp->proc_status = ftCaptainSpecialHiProcStatus;

    /* Transition action to USPAir, carrying over animation frame and preserving color anim & hitboxes */
    ftMainSetStatus(fighter_gobj, DRAGONKING_ACTION_USP_AIR, fighter_gobj->anim_frame, 1.0f,
                    FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_HIT);

    /* Setup Yoshi-style command grab catch parameters with aerial pull delegate */
    ftYoshiSpecialNSetCatchParams(fp, rmxDragonKingUSPAirPullInitial);
}
sb32 rmxDragonKingUSPGroundCollision(GObj *fighter_gobj)
{
    return mpCommonProcFighterOnFloor(fighter_gobj, rmxDragonKingUSPGroundToAir);
}

// ---- pulled in: rmxDragonKingUSPAirPullInitial from src/remix/verified/w3_8057d3cc_dragonkingusp_air_pull_initial.c
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
void rmxDragonKingUSPThrowSetup(GObj *fighter_gobj);
void rmxDragonKingUSPAirPullInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    ftMainSetStatus(fighter_gobj, 0xF2, 0.0F, 1.0F, 2);
    ftMainPlayAnimEventsAll(fighter_gobj);
    rmxDragonKingUSPThrowSetup(fighter_gobj);
    fp = ftGetStruct(fighter_gobj);
    fp->physics.vel_air.x *= 0.5F;
    fp->physics.vel_air.y = (fp->physics.vel_air.y * 0.125F) + 54.0F;
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;
}

// ---- pulled in: rmxDragonKingUSPThrowSetup from src/remix/verified/w3_8057d4a8_dragonkingusp_throw_setup.c
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
void rmxDragonKingUSPThrowSetup(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftParamSetCaptureImmuneMask(fp, 0x3F);
    RMX_AM(RMX_FP_PTR, fp, 0x840, catch_gobj) = RMX_AM(RMX_FP_PTR, fp, 0x830, search_gobj);
}
