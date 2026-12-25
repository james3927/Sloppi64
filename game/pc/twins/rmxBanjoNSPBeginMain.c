/* SRD twin of src/remix/callee/rmxBanjoNSPBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ba48d8dcdd2fdccfcbc74012eecde0910eb95cfda24cdbda83dc9dc7d6e0546b
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxBanjoNSPAirShootBackwardInitial srd_pull_rmxBanjoNSPBeginMain_rmxBanjoNSPAirShootBackwardInitial
#define rmxBanjoNSPAirShootForwardInitial srd_pull_rmxBanjoNSPBeginMain_rmxBanjoNSPAirShootForwardInitial
#define rmxBanjoNSPGroundShootBackwardInitial srd_pull_rmxBanjoNSPBeginMain_rmxBanjoNSPGroundShootBackwardInitial
#define rmxBanjoNSPGroundShootForwardInitial srd_pull_rmxBanjoNSPBeginMain_rmxBanjoNSPGroundShootForwardInitial
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): BanjoNSP.begin_main_ (0x80577A80), rmxBanjoNSPBeginMain from src/remix/verified/banjo_nsp_begin_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxBanjoNSPAirShootBackwardInitial from src/remix/verified/rc_80577d8c_banjonsp_air_shoot_backward_initial.c, rmxBanjoNSPAirShootForwardInitial from src/remix/verified/rc_80577d14_banjonsp_air_shoot_forward_initial.c, rmxBanjoNSPGroundShootBackwardInitial from src/remix/verified/rc_80577cc4_banjonsp_ground_shoot_backward_initial.c, rmxBanjoNSPGroundShootForwardInitial from src/remix/verified/rc_80577c74_banjonsp_ground_shoot_forward_initial.c.
#include <ft/fighter.h>
#include <ft/ftcommon.h>
#include <ft/ftparam.h>
#include <wp/weapon.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#ifdef PORT  /* the x86 ABI passes the frame float in xmm0; IDO's o32 emits `or a2,zero,zero` only for an integer 0 */
#define BNSP_ZF_T f32
#define BNSP_ZF 0.0F
#else
#define BNSP_ZF_T u32
#define BNSP_ZF 0
#endif
#define BANJO_NSP_STICK_DEADZONE     6
void rmxBanjoNSPAirShootForwardInitial(GObj *fighter_gobj);
void rmxBanjoNSPAirShootBackwardInitial(void *arg0);
void rmxBanjoNSPGroundShootForwardInitial(GObj *fighter_gobj);
void rmxBanjoNSPGroundShootBackwardInitial(GObj *fighter_gobj);
void rmxBanjoNSPBeginMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fighter_gobj->anim_frame <= 0.0F)
    {
        s8 stick_x = fp->input.pl.stick_range.x;
        s32 stick_dir;

        if (stick_x < 0)
        {
            if ((stick_x + BANJO_NSP_STICK_DEADZONE) > 0)
            {
                stick_dir = 0;
            }
            else
            {
                stick_dir = -1;
            }
        }
        else
        {
            if ((stick_x - BANJO_NSP_STICK_DEADZONE) < 0)
            {
                stick_dir = 0;
            }
            else
            {
                stick_dir = 1;
            }
        }

        if (fp->ga != nMPKineticsGround)
        {
            if ((stick_dir == fp->lr) || (stick_dir == 0))
            {
                rmxBanjoNSPAirShootForwardInitial(fighter_gobj);
            }
            else
            {
                rmxBanjoNSPAirShootBackwardInitial(fighter_gobj);
            }
        }
        else
        {
            if ((stick_dir == fp->lr) || (stick_dir == 0))
            {
                rmxBanjoNSPGroundShootForwardInitial(fighter_gobj);
            }
            else
            {
                rmxBanjoNSPGroundShootBackwardInitial(fighter_gobj);
            }
        }
    }
}

// ---- pulled in: rmxBanjoNSPAirShootBackwardInitial from src/remix/verified/rc_80577d8c_banjonsp_air_shoot_backward_initial.c
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/gu.h>
#include "rmx.h"
void rmxBanjoNSPAirShootBackwardInitial(void *arg0) {
    s32 var_a1;
    FTStruct *temp_a2;
    FTStruct *temp_s0;

#define fp temp_s0
    temp_s0 = *(void **)RMX_AT((GObj *)arg0, 0x84, user_data.p);
    if (*(s32 *)RMX_AT(fp, 0x14C, ga) == 0) {
#ifdef PORT
        mpCommonSetFighterAir(temp_s0);
        ftPhysicsClampAirVelXMax(temp_s0);
#else
        RMX_CF(0x800DEEC8, void (*)(void *), mpCommonSetFighterAir)(temp_s0);
        RMX_CF(0x800D8EB8, void (*)(void *), ftPhysicsClampAirVelXMax)(temp_s0);
#endif
    }
#undef fp
#define fp temp_a2
    temp_a2 = *(void **)RMX_AT((GObj *)arg0, 0x84, user_data.p);
    *(s32 *)RMX_AT(fp, 0x17C, motion_vars.flags.flag0) = 0;
    *(s32 *)RMX_AT(fp, 0x180, motion_vars.flags.flag1) = 0;
    if (*(s32 *)RMX_AT(fp, 0x8, fkind) == 0x44) {
        var_a1 = 0xE6;
    } else {
        var_a1 = 0x1A0;
    }
#ifdef PORT
    ftMainSetStatus((GObj *)arg0, var_a1, BNSP_ZF, 1.0F, 2U);
#else
    RMX_CF(0x800E6F24, void (*)(void *, s32, BNSP_ZF_T, f32, s32), ftMainSetStatus)(arg0, var_a1, BNSP_ZF, 1.0F, 2);
#endif
#undef fp
}

// ---- pulled in: rmxBanjoNSPAirShootForwardInitial from src/remix/verified/rc_80577d14_banjonsp_air_shoot_forward_initial.c
void rmxBanjoNSPAirShootForwardInitial(GObj *fighter_gobj) {
    FTStruct *fp;
    s32 status_id;

    fp = *(void **)RMX_AT(fighter_gobj, 0x84, user_data.p);
    if (*(s32 *)RMX_AT(fp, 0x14C, ga) == 0) {
#ifdef PORT
        mpCommonSetFighterAir(fp);
        ftPhysicsClampAirVelXMax(fp);
#else
        RMX_CF(0x800DEEC8, void (*)(void *), mpCommonSetFighterAir)(fp);
        RMX_CF(0x800D8EB8, void (*)(void *), ftPhysicsClampAirVelXMax)(fp);
#endif
    }

    fp = *(void **)RMX_AT(fighter_gobj, 0x84, user_data.p);
    *(s32 *)RMX_AT(fp, 0x17C, motion_vars.flags.flag0) = 0;
    *(s32 *)RMX_AT(fp, 0x180, motion_vars.flags.flag1) = 0;

    if (*(s32 *)RMX_AT(fp, 0x8, fkind) == 0x44) {
        status_id = 0xE5;
    } else {
        status_id = 0x19F;
    }

    RMX_CF(0x800E6F24, void (*)(GObj *, s32, BNSP_ZF_T, f32, u32), ftMainSetStatus)(fighter_gobj, status_id, BNSP_ZF, 1.0F, 2);
}

// ---- pulled in: rmxBanjoNSPGroundShootBackwardInitial from src/remix/verified/rc_80577cc4_banjonsp_ground_shoot_backward_initial.c
void rmxBanjoNSPGroundShootBackwardInitial(GObj *fighter_gobj) {
#ifdef PORT
    FTStruct * volatile sp24;
#else
    volatile u32 sp24;
#endif
    FTStruct *fp;
    s32 status_id;

    fp = *(void **)RMX_AT(fighter_gobj, 0x84, user_data.p);
    *(s32 *)RMX_AT(fp, 0x17C, motion_vars.flags.flag0) = 0;
    *(s32 *)RMX_AT(fp, 0x180, motion_vars.flags.flag1) = 0;
    if (*(s32 *)RMX_AT(fp, 0x8, fkind) == 0x44) {
        status_id = 0xE3;
    } else {
        status_id = 0x19D;
    }
#ifdef PORT
    sp24 = fp;
#else
    sp24 = (u32)fp;
#endif
    RMX_CF(0x800E6F24, void (*)(GObj *, s32, f32, f32, u32), ftMainSetStatus)(
        fighter_gobj,
        status_id,
        *(f32 *)RMX_AT(fighter_gobj, 0x78, anim_frame),
        1.0F,
        2
    );
}

// ---- pulled in: rmxBanjoNSPGroundShootForwardInitial from src/remix/verified/rc_80577c74_banjonsp_ground_shoot_forward_initial.c
void rmxBanjoNSPGroundShootForwardInitial(GObj *fighter_gobj) {
    FTStruct * volatile sp24;
    FTStruct *fp;
    s32 status_id;

    fp = *(void **)RMX_AT(fighter_gobj, 0x84, user_data.p);
    *(s32 *)RMX_AT(fp, 0x17C, motion_vars.flags.flag0) = 0;
    *(s32 *)RMX_AT(fp, 0x180, motion_vars.flags.flag1) = 0;
    if (*(s32 *)RMX_AT(fp, 0x8, fkind) == 0x44) {
        status_id = 0xE2;
    } else {
        status_id = 0x19C;
    }
    sp24 = fp;
    RMX_CF(0x800E6F24, void (*)(GObj *, s32, f32, f32, u32), ftMainSetStatus)(
        fighter_gobj,
        status_id,
        *(f32 *)RMX_AT(fighter_gobj, 0x78, anim_frame),
        1.0F,
        2U
    );
}
