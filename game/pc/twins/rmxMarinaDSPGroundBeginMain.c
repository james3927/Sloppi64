/* SRD twin of src/remix/callee/rmxMarinaDSPGroundBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 971a463600bd856e6df9198df7c421dc1c39aede73bf7413f84cdb6497cffe84
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): MarinaDSP.ground_begin_main_ (0x8056993C), rmxMarinaDSPGroundBeginMain from src/remix/verified/marina_dsp_begin_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMarinaDSPGroundPullInitial from src/remix/verified/bulk083_marinadsp.c, rmxMarinaDSPGroundWaitInitial from src/remix/verified/bulk082_marinadsp.c, rmxMarinaDSPAbsorbSetup from src/remix/verified/bulk084_marinadsp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarinaDSPGroundPullInitial srd_pull_rmxMarinaDSPGroundBeginMain_rmxMarinaDSPGroundPullInitial
#define rmxMarinaDSPGroundWaitInitial srd_pull_rmxMarinaDSPGroundBeginMain_rmxMarinaDSPGroundWaitInitial
#define rmxMarinaDSPAbsorbSetup srd_pull_rmxMarinaDSPGroundBeginMain_rmxMarinaDSPAbsorbSetup
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH18_H_
#include <ft/fighter.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftmain.h>
#include <ft/ftanimend.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftdef.h>
#include <it/item.h>
#include <PR/os.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define MARINA_DSP_MAX_CHARGE 4
typedef struct FTMarinaSpecialLwStatusVars
{
    u8 pad[0x08];           /* 0x0B18 - 0x0B1F */
    s32 b_press_buffer;     /* 0x0B20: input buffer for B button (-1 = init, 0 = false, 1 = true) */
} FTMarinaSpecialLwStatusVars;
void rmxMarinaDSPGroundPullInitial(GObj *fighter_gobj);
void rmxMarinaDSPGroundWaitInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH18_H_ */
static void rmxMarinaDSPUpdateBuffer(FTStruct *fp)
{
    FTMarinaSpecialLwStatusVars *status_vars = (FTMarinaSpecialLwStatusVars *)&fp->status_vars;

    if (status_vars->b_press_buffer < 0)
    {
        status_vars->b_press_buffer = 0;
    }
    else if (fp->input.pl.button_tap & B_BUTTON)
    {
        status_vars->b_press_buffer = 1;
    }
}
static void rmxMarinaDSPBeginMainHelper(GObj *fighter_gobj, void (*pull_fn)(GObj *), void (*wait_fn)(GObj *))
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    rmxMarinaDSPUpdateBuffer(fp);

    if ((fp->motion_vars.flags.flag1 != 0) && (RMX_AM(RMX_FP_S32, fp, 0x0ADC, passive_vars.mario.is_expend_tornado) == MARINA_DSP_MAX_CHARGE))
    {
        pull_fn(fighter_gobj);
    }
    else
    {
        ftAnimEndCheckSetStatus(fighter_gobj, wait_fn);
    }
}
void rmxMarinaDSPGroundBeginMain(GObj *fighter_gobj)
{
    rmxMarinaDSPBeginMainHelper(fighter_gobj, rmxMarinaDSPGroundPullInitial, rmxMarinaDSPGroundWaitInitial);
}

// ---- pulled in: rmxMarinaDSPGroundPullInitial from src/remix/verified/bulk083_marinadsp.c
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/gu.h>
#define RMX_FP_S16(fp, off) (*(s16 *)((u8 *)(fp) + (off)))
void rmxMarinaDSPGroundPullInitial(GObj *fighter_gobj)
{
    s32 action;
    s32 fgm_id;

    if (RMX_AMS(RMX_FP_S32, ftGetStruct(fighter_gobj), 0x0ADC, passive_vars, 0) == 0)
    {
        action = 0x103;
    }
    else
    {
        action = 0x102;
    }

    ftMainSetStatus(fighter_gobj, action, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);

    if ((RMX_AM(RMX_FP_S16, ftGetStruct(fighter_gobj), 0x01BC, input.pl.button_hold) & RMX_AM(RMX_FP_S16, ftGetStruct(fighter_gobj), 0x01BA, input.button_mask_l)) != 0)
    {
        fgm_id = 0x43C;
    }
    else
    {
        fgm_id = 0x420;
    }
#ifdef PORT
    (void)func_800269C0_275C0((u16)fgm_id);
#else
    RMX_CF(0x800269C0, void (*)(s32), func_800269C0_275C0)(fgm_id);
#endif

    RMX_AM(RMX_FP_S32, ftGetStruct(fighter_gobj), 0x017C, motion_vars.flags.flag0) = 0;
}

// ---- pulled in: rmxMarinaDSPGroundWaitInitial from src/remix/verified/bulk082_marinadsp.c
void rmxMarinaDSPAbsorbSetup(GObj *fighter_gobj);
void rmxMarinaDSPGroundWaitInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    ftMainSetStatus(fighter_gobj, 0xFF, 0.0F, 1.0F, 0x804);

    fp = ftGetStruct(fighter_gobj);
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;

    ftMainPlayAnimEventsAll(fighter_gobj);
    rmxMarinaDSPAbsorbSetup(fighter_gobj);
}

// ---- pulled in: rmxMarinaDSPAbsorbSetup from src/remix/verified/bulk084_marinadsp.c
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
extern u8 absorb_struct[]; RMX_XL(absorb_struct, sFTRemixMarinaDSPAbsorbColl)
void rmxMarinaDSPAbsorbSetup(GObj *fighter_gobj)
{
    FTStruct *fp = RMX_AM(RMX_FP_PTR, fighter_gobj, 0x0084, user_data.p);
    volatile s32 frame_pad[8];

    /* Retain the original leaf routine's 0x20 bytes of stack space. */
    (void)frame_pad[0];
    RMX_BS(volatile u8, fp, 0x018C, 0x04, ((volatile FTStruct *)fp)->is_reflect = 1);
    *(void *volatile *)RMX_AT(fp, 0x0850, special_coll) = absorb_struct;
}
