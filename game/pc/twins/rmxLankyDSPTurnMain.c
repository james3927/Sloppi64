/* SRD twin of src/remix/callee/rmxLankyDSPTurnMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4c0de1b752b33c808983bde532fdc63941319d58a84b72d72477844afdd1829a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): LankyDSP.turn_main_ (0x8058A270), rmxLankyDSPTurnMain from src/remix/verified/lanky_dsp_turn_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxLankyDSPCancelInitial from src/remix/verified/bulk072_lankydsp.c, rmxLankyDSPEndInitial from src/remix/verified/bulk073_lankydsp.c, rmxLankyDSPJumpsquatInitial from src/remix/verified/bulk071_lankydsp.c, rmxLankyDSPPlatDropInitial from src/remix/verified/bulk072_lankydsp.c, rmxLankyDSPTauntInitial from src/remix/verified/bulk072_lankydsp.c, rmxLankyDSPWaitInitial from src/remix/verified/bulk071_lankydsp.c, rmxLankyDSPMoveInitial from src/remix/verified/b2_94_lankydsp_move_initial.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxLankyDSPCancelInitial srd_pull_rmxLankyDSPTurnMain_rmxLankyDSPCancelInitial
#define rmxLankyDSPEndInitial srd_pull_rmxLankyDSPTurnMain_rmxLankyDSPEndInitial
#define rmxLankyDSPJumpsquatInitial srd_pull_rmxLankyDSPTurnMain_rmxLankyDSPJumpsquatInitial
#define rmxLankyDSPPlatDropInitial srd_pull_rmxLankyDSPTurnMain_rmxLankyDSPPlatDropInitial
#define rmxLankyDSPTauntInitial srd_pull_rmxLankyDSPTurnMain_rmxLankyDSPTauntInitial
#define rmxLankyDSPWaitInitial srd_pull_rmxLankyDSPTurnMain_rmxLankyDSPWaitInitial
#define rmxLankyDSPMoveInitial srd_pull_rmxLankyDSPTurnMain_rmxLankyDSPMoveInitial
#define rmxLankyDSPTurnIntial srd_pull_rmxLankyDSPTurnMain_rmxLankyDSPTurnIntial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH65_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#define LANKY_DSP_STICK_DOWN_THRESHOLD          (-39)   /* Analog stick Y threshold for OrangStand dismount */
void rmxLankyDSPEndInitial(GObj *fighter_gobj);
void rmxLankyDSPCancelInitial(GObj *fighter_gobj, s32 jumpsquat_flag);
void rmxLankyDSPTauntInitial(GObj *fighter_gobj);
void rmxLankyDSPJumpsquatInitial(GObj *fighter_gobj, s32 arg1);
void rmxLankyDSPPlatDropInitial(GObj *fighter_gobj);
void rmxLankyDSPWaitInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH65_H_ */
void rmxLankyDSPTurnMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 jump_type;

    /* 1. Turn completion: if turn flip flag is set, reverse facing direction */
    if (fp->motion_vars.flags.flag1 != 0)
    {
        fp->lr = -fp->lr;
        fp->motion_vars.flags.flag1 = 0;
    }

    /* 2. Dismount check: down stick (< -39) and B button */
    if (fp->input.pl.stick_range.y < LANKY_DSP_STICK_DOWN_THRESHOLD)
    {
        if (fp->input.pl.button_tap & B_BUTTON)
        {
            rmxLankyDSPEndInitial(fighter_gobj);
            return;
        }
    }

    /* 3. Action cancel check: A, B, or shield (Z) button */
    if ((fp->input.pl.button_tap & (B_BUTTON | A_BUTTON)) ||
        (fp->input.button_mask_z & fp->input.pl.button_tap))
    {
        rmxLankyDSPCancelInitial(fighter_gobj, FALSE);
        return;
    }

    /* 4. Taunt check: L button */
    if (fp->input.button_mask_l & fp->input.pl.button_tap)
    {
        rmxLankyDSPTauntInitial(fighter_gobj);
        return;
    }

    /* 5. Jump check */
    jump_type = ftCommonKneeBendGetInputTypeCommon(fp);
    if (jump_type != 0)
    {
        rmxLankyDSPJumpsquatInitial(fighter_gobj, jump_type);
        return;
    }

    /* 6. Platform drop check: passable platform and stick slammed down */
    if (fp->coll_data.floor_flags & MAP_VERTEX_COLL_PASS)
    {
        if (ftCommonPassCheckInputSuccess(fp) != FALSE)
        {
            rmxLankyDSPPlatDropInitial(fighter_gobj);
            return;
        }
    }

    /* 7. Animation completion: transition to handstand wait when turn finishes */
    if (fighter_gobj->anim_frame <= 0.0f)
    {
        rmxLankyDSPWaitInitial(fighter_gobj);
    }
}

// ---- pulled in: rmxLankyDSPCancelInitial from src/remix/verified/bulk072_lankydsp.c
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
void rmxLankyDSPCancelInitial(GObj *fighter_gobj, s32 jumpsquat_flag)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;
    u8 v;

    if (RMX_AM(RMX_FP_S32, fp, 0x14C, ga) != 0)
    {
        status_id = 0xF9;
    }
    else
    {
        status_id = 0xEE;
    }
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);

    fp = ftGetStruct(fighter_gobj);

    /* BSR keeps the cancel button buffer at status_vars +8 (LE turn.pad_0x0A), see rmxLankyDSPCancelMain. */
    *(u16 *)(RMX_AT(fp, 0xB20, status_vars.common.turn.pad_0x0A)) = *(u16 *)(RMX_AT(fp, 0x1BE, input.pl.button_tap));

    v = RMX_IX(fp, 0x268, tap_stick_x, 0);
    RMX_SX(fp, 0xB22, status_vars, 0xA)[0] = v;
    if (v < 7)
    {
        RMX_SX(fp, 0xB22, status_vars, 0xA)[0] = 1;
    }

    v = RMX_IX(fp, 0x269, tap_stick_y, 0);
    RMX_SX(fp, 0xB23, status_vars, 0xB)[0] = v;
    if (v < 6)
    {
        RMX_SX(fp, 0xB23, status_vars, 0xB)[0] = 1;
    }

    if (jumpsquat_flag != 0)
    {
        RMX_SX(fp, 0xB23, status_vars, 0xB)[0] = 1;
    }
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB24) = jumpsquat_flag;
}

// ---- pulled in: rmxLankyDSPEndInitial from src/remix/verified/bulk073_lankydsp.c
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define RMX_LDSP_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
void rmxLankyDSPEndInitial(GObj *fighter_gobj)
{
    GObj *volatile saved_gobj = fighter_gobj;
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;
    union
    {
        u32 u;
        f32 f;
    } boost;
    volatile s32 pad[4];

    /* Keep the saved object in memory and pad the original 0x30 frame. */
    (void)pad[0];
    if (RMX_AM(RMX_FP_S32, fp, 0x014C, ga) == 0)
    {
        status_id = 0xED;
    }
    else
    {
        status_id = 0xF8;
    }
    boost.u = 0x41800000 | (RMX_AM(RMX_FP_U32, fp, 0x0044, lr) & 0x80000000);
    RMX_AM(RMX_LDSP_F32, fp, 0x0048, physics.vel_air.x) = RMX_AM(RMX_LDSP_F32, fp, 0x0048, physics.vel_air.x) + boost.f;
    RMX_AM(RMX_LDSP_F32, fp, 0x004C, physics.vel_air.y) = RMX_AM(RMX_LDSP_F32, fp, 0x004C, physics.vel_air.y) * 0.375F;

    /* The fifth argument is explicitly zero at 0x10(sp). */
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(saved_gobj);

    /* Preserve both otherwise-unused object/struct reloads after the call. */
    (void)*(FTStruct *volatile *)&saved_gobj->user_data.p;
    (void)*(FTStruct *volatile *)&saved_gobj->user_data.p;
}

// ---- pulled in: rmxLankyDSPJumpsquatInitial from src/remix/verified/bulk071_lankydsp.c
#define RMX_FP_F32(fp, off) (*(f32 *)((u8 *)(fp) + (off)))
#define RMX_FP_S8(fp, off) (*(s8 *)((u8 *)(fp) + (off)))
void rmxLankyDSPJumpsquatInitial(GObj *fighter_gobj, s32 arg1)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftMainSetStatus(fighter_gobj, 0xF3, 0.0F, 1.0F, 0);

    RMX_FWM(RMX_FP_F32, f32, fp, 0xB1C) = 0.0F;
    RMX_AM(RMX_FP_F32, fp, 0xB18, status_vars.common.dead.wait) = (f32)RMX_AM(RMX_FP_S8, fp, 0x1C3, input.pl.stick_range.y);
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB24) = 0;
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB20) = arg1;
}

// ---- pulled in: rmxLankyDSPPlatDropInitial from src/remix/verified/bulk072_lankydsp.c
void rmxLankyDSPPlatDropInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterAir(fp);
    ftMainSetStatus(fighter_gobj, 0xF5, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
    ftPhysicsClampAirVelXMax(fp);

    RMX_AM(RMX_FP_S32, fp, 0x144, coll_data.ignore_line_id) = RMX_AM(RMX_FP_S32, fp, 0xEC, coll_data.floor_line_id);
    RMX_IX(fp, 0x269, tap_stick_y, 0) = 0xFE;
    RMX_AM(RMX_FP_S32, fp, 0x4C, physics.vel_air.y) = 0;
}

// ---- pulled in: rmxLankyDSPTauntInitial from src/remix/verified/bulk072_lankydsp.c
void rmxLankyDSPTauntInitial(GObj *fighter_gobj)
{
    ftMainSetStatus(fighter_gobj, 0xF1, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
}

// ---- pulled in: rmxLankyDSPWaitInitial from src/remix/verified/bulk071_lankydsp.c
void rmxLankyDSPMoveInitial(GObj *gobj);
extern void rmxLankyDSPTurnIntial(GObj *fighter_gobj);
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
    fp = *(FTStruct **)RMX_AT(gobj, 0x84, user_data.p);
    vel = (f32)*(s8 *)RMX_AT(fp, 0x1C2, input.pl.stick_range.x) * 0.625F;
    *(f32 *)RMX_AT(fp, 0x48, physics.vel_air.x) = vel;
    *(f32 *)RMX_AT(fp, 0x60, physics.vel_ground.x) = vel * (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr);
}
