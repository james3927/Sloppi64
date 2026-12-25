/* SRD twin of src/remix/callee/rmxDragonKingUSPAirInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 529d2c018a6e3bff1a6fc14a1ca210ec1c13eb6ef1e61ed163430f7589adbdec
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DragonKingUSP.air_initial_ (0x8057D2F4), rmxDragonKingUSPAirInitial from src/remix/verified/turbo_dragonking_usp_air_initial.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDragonKingUSPAirPullInitial from src/remix/verified/w3_8057d3cc_dragonkingusp_air_pull_initial.c, rmxDragonKingUSPThrowSetup from src/remix/verified/w3_8057d4a8_dragonkingusp_throw_setup.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDragonKingUSPAirPullInitial srd_pull_rmxDragonKingUSPAirInitial_rmxDragonKingUSPAirPullInitial
#define rmxDragonKingUSPThrowSetup srd_pull_rmxDragonKingUSPAirInitial_rmxDragonKingUSPThrowSetup
#endif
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
extern void ftCaptainSpecialHiProcStatus(GObj *fighter_gobj);
extern void ftYoshiSpecialNSetCatchParams(FTStruct *fp, void (*proc_catch)(GObj *));
void rmxDragonKingUSPAirPullInitial(GObj *fighter_gobj);
void rmxDragonKingUSPAirInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    RMX_AM(RMX_FP_PTR, fp, 0x0A0C, proc_status) = (void *)ftCaptainSpecialHiProcStatus;
    ftMainSetStatus(fighter_gobj, 0xF1, 0.0F, 1.0F, 0);
    ftYoshiSpecialNSetCatchParams(ftGetStruct(fighter_gobj), rmxDragonKingUSPAirPullInitial);
    ftMainPlayAnimEventsAll(fighter_gobj);
    fp = ftGetStruct(fighter_gobj);
    RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0184, motion_vars.flags.flag2) = 0;
#ifdef PORT
    RMX_BW(u8, fp, 0x18D, RMX_BR(u8, fp, 0x18D) & 7U);
#else
    RMX_BW(u8, fp, 0x18D, (u8)((u32)fp & 7U));
#endif
}

// ---- pulled in: rmxDragonKingUSPAirPullInitial from src/remix/verified/w3_8057d3cc_dragonkingusp_air_pull_initial.c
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
void rmxDragonKingUSPThrowSetup(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftParamSetCaptureImmuneMask(fp, 0x3F);
    RMX_AM(RMX_FP_PTR, fp, 0x840, catch_gobj) = RMX_AM(RMX_FP_PTR, fp, 0x830, search_gobj);
}
