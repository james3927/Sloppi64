/* SRD twin of src/remix/callee/rmxCrashDSPWaitMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7ca8f8eeeb79d139e752ff676613f40f584173a559a4bec7675cb0fce67f3f42
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashDSP.wait_main_ (0x80580C84), rmxCrashDSPWaitMain from src/remix/verified/crash_dsp_wait_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define CRASH_DSP_STICK_X_THRESHOLD             11  /* Stick X deadzone threshold for DSPTurn */
extern void rmxCrashDSPDigGraphicUpdate(GObj *fighter_gobj);
extern void rmxCrashDSPDigUpdate(GObj *fighter_gobj);
#ifdef PORT
extern void ftRemixCrashDSPEndInitial(GObj *, sb32);
static void rmxCrashDSPEndInitial(GObj *g, sb32 slide)
{
    ftRemixCrashDSPEndInitial(g, slide);
}
#else
extern void rmxCrashDSPEndInitial(GObj *fighter_gobj, sb32 is_slide_off);
#endif
#ifdef PORT
extern void ftRemixCrashDSPTurnInitial(GObj *);
static void rmxCrashDSPTurnInitial(GObj *g)
{
    ftRemixCrashDSPTurnInitial(g);
}
#else
extern void rmxCrashDSPTurnInitial(GObj *fighter_gobj);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH61_H_ */
void rmxCrashDSPWaitMain(GObj *fighter_gobj)
{
    FTStruct *fp;
    s32 timer;
    s8 stick_x;
    s32 abs_x;

    /* 1. Update dirt pile slope orientation and particles/audio */
    rmxCrashDSPDigGraphicUpdate(fighter_gobj);
    rmxCrashDSPDigUpdate(fighter_gobj);

    fp = ftGetStruct(fighter_gobj);

    /* 2. Decrement underground timer; surface with attack when timer expires */
    timer = RMX_FWM(RMX_FP_S32, s32, fp, 0x0B18) - 1;
    RMX_FWM(RMX_FP_S32, s32, fp, 0x0B18) = timer;
    if (timer == 0)
    {
        rmxCrashDSPEndInitial(fighter_gobj, FALSE);
        return;
    }

    /* 3. Check B button held; surface with attack if button was released */
    if (!(fp->input.pl.button_hold & B_BUTTON))
    {
        rmxCrashDSPEndInitial(fighter_gobj, FALSE);
        return;
    }

    /* 4. Check horizontal stick deflection for turn */
    stick_x = fp->input.pl.stick_range.x;
    abs_x = (stick_x < 0) ? -stick_x : stick_x;

    if (abs_x >= CRASH_DSP_STICK_X_THRESHOLD)
    {
        /* Turn if stick direction opposes current facing direction */
        if (((stick_x < 0) && (fp->lr > 0)) || ((stick_x > 0) && (fp->lr < 0)))
        {
            rmxCrashDSPTurnInitial(fighter_gobj);
        }
    }
}
