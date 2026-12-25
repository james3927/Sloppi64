/* SRD twin of src/remix/callee/rmxLankyDSPBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b720c440c9e19a9b304fdbd489ea2db7855c8f2ef62e642593d57f38a52992a7
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): LankyDSP.begin_main_ (0x80589F38), rmxLankyDSPBeginMain from src/remix/verified/marina_lanky_anim_end_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxLankyDSPWaitInitial from src/remix/verified/bulk071_lankydsp.c, rmxLankyDSPMoveInitial from src/remix/verified/b2_94_lankydsp_move_initial.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxLankyDSPWaitInitial srd_pull_rmxLankyDSPBeginMain_rmxLankyDSPWaitInitial
#define rmxLankyDSPMoveInitial srd_pull_rmxLankyDSPBeginMain_rmxLankyDSPMoveInitial
#define rmxLankyDSPTurnIntial srd_pull_rmxLankyDSPBeginMain_rmxLankyDSPTurnIntial
#endif
#include <ft/fighter.h>
void rmxLankyDSPWaitInitial(GObj *fighter_gobj);
void rmxLankyDSPBeginMain(GObj *fighter_gobj)
{
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        rmxLankyDSPWaitInitial(fighter_gobj);
    }
}

// ---- pulled in: rmxLankyDSPWaitInitial from src/remix/verified/bulk071_lankydsp.c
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
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
void rmxLankyDSPMoveInitial(GObj *gobj);
extern void rmxLankyDSPTurnIntial(GObj *fighter_gobj);
#define RMX_FP_S8(fp, off) (*(s8 *)((u8 *)(fp) + (off)))
void rmxLankyDSPWaitInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status = 0xF7;

    if (RMX_AM(RMX_FP_S32, fp, 0x14C, ga) == 0)
    {
        s32 stick_x = RMX_AM(RMX_FP_S8, fp, 0x1C2, input.pl.stick_range.x);

        if (stick_x < 0)
        {
            stick_x = -stick_x;
        }
        status = 0xEC;

        if (stick_x >= 11)
        {
            u32 stick_sign = (u32)(s32)RMX_AM(RMX_FP_S8, fp, 0x1C2, input.pl.stick_range.x) & 0x80000000;
            u32 dir_sign = RMX_AM(RMX_FP_U32, fp, 0x44, lr) & 0x80000000;

            if (stick_sign == dir_sign)
            {
                rmxLankyDSPMoveInitial(fighter_gobj);
            }
            else
            {
                rmxLankyDSPTurnIntial(fighter_gobj);
            }
            return;
        }
    }
    ftMainSetStatus(fighter_gobj, status, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
void rmxLankyDSPTurnIntial(GObj *fighter_gobj)
{
    ftMainSetStatus(fighter_gobj, 0xEF, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
}

// ---- pulled in: rmxLankyDSPMoveInitial from src/remix/verified/b2_94_lankydsp_move_initial.c
void rmxLankyDSPMoveInitial(GObj *gobj)
{
    FTStruct *fp;
    f32 vel;

    ftMainSetStatus(gobj, 0xF0, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    fp = ftGetStruct(gobj);
    vel = (f32)*(s8 *)RMX_AT(fp, 0x1C2, input.pl.stick_range.x) * 0.625F;
    *(f32 *)RMX_AT(fp, 0x48, physics.vel_air.x) = vel;
    *(f32 *)RMX_AT(fp, 0x60, physics.vel_ground.x) = vel * (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr);
}
