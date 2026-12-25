/* SRD twin of src/remix/callee/rmxLankyDSPJumpsquatMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 1c03e65a82c92d7892d38d021e5a7ef8d8af5ae3d8d80c76c3161ae92bb604f2
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): LankyDSP.jumpsquat_main_ (0x8058A38C), rmxLankyDSPJumpsquatMain from src/remix/verified/lanky_dsp_jumpsquat_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxLankyDSPJumpInitial from src/remix/verified/bulk073_lankydsp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxLankyDSPJumpInitial srd_pull_rmxLankyDSPJumpsquatMain_rmxLankyDSPJumpInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH63_H_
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
#include <sys/utils.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_F32(fp, off) (*(f32 *)((u8 *)(fp) + (off)))
void rmxLankyDSPJumpInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH63_H_ */
void rmxLankyDSPJumpsquatMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Increment jumpsquat frame timer (executed unconditionally in delay slot) */
    RMX_FWM(RMX_FP_F32, f32, fp, 0x0B1C) += 1.0F;

    /* 2. Check for button jump short hop input within the universal short hop window */
    if (RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20) == FTCOMMON_KNEEBEND_INPUT_TYPE_BUTTON)
    {
        if (RMX_FWM(RMX_FP_F32, f32, fp, 0x0B1C) <= FTCOMMON_KNEEBEND_SHORTHOP_FRAMES)
        {
            /* Check if any C-button was released (matching ftDonkeyThrowFKneeBendProcUpdate) */
            if ((fp->input.pl.button_release & (R_CBUTTONS | L_CBUTTONS | D_CBUTTONS | U_CBUTTONS)) != 0)
            {
                /* Jump button released early: flag short hop */
                RMX_FWM(RMX_FP_S32, s32, fp, 0x0B24) = 1;
            }
        }
    }

    /* 3. Check if jumpsquat animation duration has been reached */
    if (fp->attr->kneebend_anim_length <= RMX_FWM(RMX_FP_F32, f32, fp, 0x0B1C))
    {
        /* Launch OrangStand Jump (DSPJump, Action 244 / 0x00F4) */
        rmxLankyDSPJumpInitial(fighter_gobj);
    }
}

// ---- pulled in: rmxLankyDSPJumpInitial from src/remix/verified/bulk073_lankydsp.c
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#define RMX_LDSP_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
void rmxLankyDSPJumpInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = RMX_AM(RMX_FP_PTR, fp, 0x09C8, attr);
    s32 vel_x;
    s32 vel_y;

    mpCommonSetFighterAir(fp);

    /* The jump to 0x8014DB30 enters ftDonkeyThrowFJumpSetStatus after
     * its prologue. Translate that continuation here, sharing its locals
     * and saved fp instead of calling an interior address as a C function. */
    ftMainSetStatus(fighter_gobj, 0xF4, 0.0F, 1.0F, 0);

    switch (RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20))
    {
    case 2:
        /* ftCommonJumpGetJumpForceButton is not bound by this manifest. */
        RMX_CF(0x8013F6A0, void (*)(s32, s32 *, s32 *, sb32), ftCommonJumpGetJumpForceButton)(
            *(s8 *)(RMX_AT(fp, 0x01C2, input.pl.stick_range.x)), &vel_x, &vel_y,
            RMX_FWM(RMX_FP_S32, s32, fp, 0x0B24));
        break;

    case 1:
    default:
        vel_x = *(s8 *)(RMX_AT(fp, 0x01C2, input.pl.stick_range.x));
        vel_y = (s32)RMX_AM(RMX_LDSP_F32, fp, 0x0B18, status_vars.common.dead.wait);
        break;
    }
    RMX_AM(RMX_LDSP_F32, fp, 0x004C, physics.vel_air.y) =
        ((f32)vel_y * RMX_AM(RMX_LDSP_F32, attr, 0x003C, jump_height_mul)) +
        RMX_AM(RMX_LDSP_F32, attr, 0x0040, jump_height_base);
    RMX_IX(fp, 0x0269, tap_stick_y, 0) = 0xFE;
    RMX_AM(RMX_LDSP_F32, fp, 0x0048, physics.vel_air.x) =
        (f32)vel_x * RMX_AM(RMX_LDSP_F32, attr, 0x0038, jump_vel_x);
}
