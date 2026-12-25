/* SRD twin of src/remix/callee/rmxMarinaDSPAirWaitMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 0fb4168b5d1b2a0f0ef6c4e488ecbc336cc1e0698ebac8627ad6786256e1b0e6
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): MarinaDSP.air_wait_main_ (0x80569A60), rmxMarinaDSPAirWaitMain from src/remix/verified/marina_dsp_wait_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMarinaDSPAirEndInitial from src/remix/verified/bulk083_marinadsp.c, rmxMarinaDSPAirPullInitial from src/remix/verified/bulk083_marinadsp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarinaDSPAirEndInitial srd_pull_rmxMarinaDSPAirWaitMain_rmxMarinaDSPAirEndInitial
#define rmxMarinaDSPAirPullInitial srd_pull_rmxMarinaDSPAirWaitMain_rmxMarinaDSPAirPullInitial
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
void rmxMarinaDSPAirPullInitial(GObj *fighter_gobj);
void rmxMarinaDSPAirEndInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH16_H_ */
void rmxMarinaDSPAirWaitMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    RmxMarinaDSPStatusVars *vars = (RmxMarinaDSPStatusVars *)&fp->status_vars;

    /* Check if B button was pressed this frame or is buffered */
    if ((fp->input.pl.button_tap & B_BUTTON) || (vars->b_press_buffer != 0))
    {
        rmxMarinaDSPAirPullInitial(fighter_gobj);
        return;
    }

    /* Update minimum frame timer and b_not_held flag via engine helper */
    ftNessSpecialLw_UpdateReleaseLag(fighter_gobj);

    /* If minimum duration has elapsed and B is no longer held, transition to DSPA_End */
    if ((vars->min_frame_timer <= 0) && (vars->b_not_held != 0))
    {
        rmxMarinaDSPAirEndInitial(fighter_gobj);
    }
}

// ---- pulled in: rmxMarinaDSPAirEndInitial from src/remix/verified/bulk083_marinadsp.c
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
void rmxMarinaDSPAirEndInitial(GObj *fighter_gobj)
{
    ftMainSetStatus(fighter_gobj, 0x108, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
}

// ---- pulled in: rmxMarinaDSPAirPullInitial from src/remix/verified/bulk083_marinadsp.c
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_S16(fp, off) (*(s16 *)((u8 *)(fp) + (off)))
void rmxMarinaDSPAirPullInitial(GObj *fighter_gobj)
{
    s32 action;
    s32 fgm_id;

    if (RMX_AMS(RMX_FP_S32, ftGetStruct(fighter_gobj), 0x0ADC, passive_vars, 0) == 0)
    {
        action = 0x10A;
    }
    else
    {
        action = 0x109;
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
