/* SRD twin of pc/callee/rmxCrashDSPTurnMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 5522fec5681137722ba0338b6e448be495dcb24ede0240a58e84a312c9ffc363
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashDSP.turn_main_ (0x80580D18), rmxCrashDSPTurnMain from src/remix/verified/crash_dsp_turn_main.c.
#ifndef PORT
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH64_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
extern void rmxCrashDSPDigGraphicUpdate(GObj *fighter_gobj);
extern void rmxCrashDSPDigUpdate(GObj *fighter_gobj);
#ifdef PORT
#define rmxCrashDSPEndInitial ftRemixCrashDSPEndInitial
#endif
extern void rmxCrashDSPEndInitial(GObj *fighter_gobj, sb32 is_slide_off);
extern void rmxCrashDSPWaitInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH64_H_ */
void rmxCrashDSPTurnMain(GObj *fighter_gobj)
{
    FTStruct *fp;
    s32 timer;

    /* 1. Update dirt pile slope orientation and particles/audio */
    rmxCrashDSPDigGraphicUpdate(fighter_gobj);
    rmxCrashDSPDigUpdate(fighter_gobj);

    fp = ftGetStruct(fighter_gobj);

    /* 2. Mid-turn facing reversal signaled by animation script */
    if (fp->motion_vars.flags.flag1 != 0)
    {
        fp->lr = -fp->lr;
        fp->motion_vars.flags.flag1 = 0;
    }

    /* 3. Decrement underground timer; surface with attack when timer expires */
    timer = RMX_FWM(RMX_FP_S32, s32, fp, 0x0B18) - 1;
    RMX_FWM(RMX_FP_S32, s32, fp, 0x0B18) = timer;
    if (timer == 0)
    {
        rmxCrashDSPEndInitial(fighter_gobj, FALSE);
        return;
    }

    /* 4. Check B button held; surface with attack if button was released */
    if (!(fp->input.pl.button_hold & B_BUTTON))
    {
        rmxCrashDSPEndInitial(fighter_gobj, FALSE);
        return;
    }

    /* 5. Check animation completion to transition back to digging wait */
    if (fighter_gobj->anim_frame <= 0.0f)
    {
        rmxCrashDSPWaitInitial(fighter_gobj);
    }
}
