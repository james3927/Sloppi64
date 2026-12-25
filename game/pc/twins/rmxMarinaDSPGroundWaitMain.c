/* SRD twin of src/remix/callee/rmxMarinaDSPGroundWaitMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: cfe1c10de261dd6c81dc0db7d72607682558814afc47f915ab7c7f9495c3bdf5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): MarinaDSP.ground_wait_main_ (0x805699F4), rmxMarinaDSPGroundWaitMain from src/remix/verified/marina_dsp_wait_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMarinaDSPGroundEndInitial from src/remix/verified/bulk083_marinadsp.c, rmxMarinaDSPGroundPullInitial from src/remix/verified/bulk083_marinadsp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarinaDSPGroundEndInitial srd_pull_rmxMarinaDSPGroundWaitMain_rmxMarinaDSPGroundEndInitial
#define rmxMarinaDSPGroundPullInitial srd_pull_rmxMarinaDSPGroundWaitMain_rmxMarinaDSPGroundPullInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH16_H_
#include <ft/fighter.h>
#include <ft/ftcommon.h>
#include <mp/mpcommon.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftanimend.h>
#include <ft/ftdef.h>
#include <gm/gmdef.h>
typedef struct RmxMarinaDSPStatusVars
{
    s32 min_frame_timer;  /* 0x0B18: minimum frames before action can end */
    s32 b_not_held;       /* 0x0B1C: non-zero once B button is released */
    s32 b_press_buffer;   /* 0x0B20: non-zero if B press was buffered */
} RmxMarinaDSPStatusVars;
extern void ftNessSpecialLw_UpdateReleaseLag(GObj *fighter_gobj);
void rmxMarinaDSPGroundPullInitial(GObj *fighter_gobj);
void rmxMarinaDSPGroundEndInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH16_H_ */
void rmxMarinaDSPGroundWaitMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    RmxMarinaDSPStatusVars *vars = (RmxMarinaDSPStatusVars *)&fp->status_vars;

    /* Check if B button was pressed this frame or is buffered */
    if ((fp->input.pl.button_tap & B_BUTTON) || (vars->b_press_buffer != 0))
    {
        rmxMarinaDSPGroundPullInitial(fighter_gobj);
        return;
    }

    /* Update minimum frame timer and b_not_held flag via engine helper */
    ftNessSpecialLw_UpdateReleaseLag(fighter_gobj);

    /* If minimum duration has elapsed and B is no longer held, transition to DSPG_End */
    if ((vars->min_frame_timer <= 0) && (vars->b_not_held != 0))
    {
        rmxMarinaDSPGroundEndInitial(fighter_gobj);
    }
}

// ---- pulled in: rmxMarinaDSPGroundEndInitial from src/remix/verified/bulk083_marinadsp.c
#include <ft/fttypes.h>
#include <ft/ftparam.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
void rmxMarinaDSPGroundEndInitial(GObj *fighter_gobj)
{
    ftMainSetStatus(fighter_gobj, 0x101, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
}

// ---- pulled in: rmxMarinaDSPGroundPullInitial from src/remix/verified/bulk083_marinadsp.c
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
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
