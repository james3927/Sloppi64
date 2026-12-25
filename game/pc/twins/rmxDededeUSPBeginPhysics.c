/* SRD twin of src/remix/callee/rmxDededeUSPBeginPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 19a139916f011bb249886b95db8d8e5eb86db8b323e1367ecc76f3dc8be8eeb0
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): DededeUSP.begin_physics_ (0x8056C63C), rmxDededeUSPBeginPhysics from src/remix/verified/dedede_usp_begin_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDededeUSPApplyVerticalMovement from src/remix/verified/bulk038_dededeusp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeUSPApplyVerticalMovement srd_pull_rmxDededeUSPBeginPhysics_rmxDededeUSPApplyVerticalMovement
#define rmxDededeUSPApplyLateralMovement srd_pull_rmxDededeUSPBeginPhysics_rmxDededeUSPApplyLateralMovement
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH37_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <it/itmain.h>
#include <it/item.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define DEDEDE_USP_BEGIN_SPEED                  0.5F        /* 0x3F000000: Startup lateral movement multiplier */
#define DEDEDE_USP_MOVE_SPEED_X                 0.6875F     /* 0x3F300000: Jump launch horizontal speed multiplier */
#define DEDEDE_USP_MOVE_SPEED_Y                 144.0F      /* 0x43100000: Jump launch vertical speed */
void rmxDededeUSPApplyLateralMovement(FTStruct *fp);
void rmxDededeUSPApplyVerticalMovement(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH37_H_ */
void rmxDededeUSPApplyLateralMovement(FTStruct *fp)
{
    f32 stick_x = (f32)fp->input.pl.stick_range.x;

    /* Persist analog stick X into status variable at offset 0x0B20 */
    *(f32 *)RMX_SX(fp, 0x0B20, status_vars, 8) = stick_x;

    /* Apply initial crouch lateral movement (stick_x * 0.5F) */
    fp->physics.vel_air.x = stick_x * DEDEDE_USP_BEGIN_SPEED;

    /* Clamp vertical speed to zero during crouch */
    fp->physics.vel_air.y = 0.0F;
}
void rmxDededeUSPBeginPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check moveset phase variable 3 (motion_vars.flags.flag2 at offset 0x0184) */
    if (fp->motion_vars.flags.flag2 == 0)
    {
        rmxDededeUSPApplyLateralMovement(fp);
        return;
    }

    if (fp->motion_vars.flags.flag2 == 2)
    {
        rmxDededeUSPApplyVerticalMovement(fighter_gobj);
        return;
    }

    /* Phase 1: Launch transition frame */
    /* Consume all mid-air jumps (jumps_used = max jumps) */
    fp->jumps_used = fp->attr->jumps_max;

    /* Read stick X and set initial launch velocities */
    {
        f32 stick_x = (f32)fp->input.pl.stick_range.x;

        *(f32 *)RMX_SX(fp, 0x0B20, status_vars, 8) = stick_x;
        fp->physics.vel_air.x = stick_x * DEDEDE_USP_MOVE_SPEED_X; /* 0.6875F / 0x3F300000 */
        fp->physics.vel_air.y = DEDEDE_USP_MOVE_SPEED_Y;           /* 144.0F  / 0x43100000 */
    }

    /* Fall through to apply vertical movement */
    rmxDededeUSPApplyVerticalMovement(fighter_gobj);
}

// ---- pulled in: rmxDededeUSPApplyVerticalMovement from src/remix/verified/bulk038_dededeusp.c
#include <ft/ftanimend.h>
#include <it/ittypes.h>
#include <mp/mpdef.h>
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
void rmxDededeUSPApplyVerticalMovement(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 phase = RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1);
    FTAttributes *attr = (FTAttributes *)RMX_AM(RMX_FP_PTR, fp, 0x9C8, attr);
    f32 mult;

    if (phase == 0)
    {
        mult = 2.0F;
    }
    else if (phase == 1)
    {
        mult = 0.19921875F;
    }
    else
    {
        mult = 2.5F;
    }

    ftPhysicsApplyGravityClampTVel(fp, *(f32 *)RMX_AT(attr, 0x58, gravity) * mult, 125.0F);
    ftPhysicsCheckClampAirVelXDecMax(fp, (FTAttributes *)RMX_AM(RMX_FP_PTR, fp, 0x9C8, attr));
}
