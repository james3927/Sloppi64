/* SRD twin of src/remix/callee/rmxLankyUSPMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d070503da31286ca0dd74cd1b93b9e224bab28225a6838f2721f901477a8e5cb
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyUSP.main_ (0x8058954C), rmxLankyUSPMain from src/remix/verified/lanky_usp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#define LANKY_USP_STICK_X_THRESHOLD             11          /* stick_x deadzone threshold for turn */
#define LANKY_USP_PRESERVE_TIMER_FLAGS          (FTSTATUS_PRESERVE_LOOPSFX | FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_HIT) /* 0x0803: flight timeout (FGM, GFX, hitboxes) */
#define LANKY_USP_PRESERVE_CANCEL_FLAGS         (FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_HIT)                             /* 0x0003: manual B-cancel (GFX, hitboxes) */
#ifdef PORT
extern void LankyUSP_end_initial_(GObj *fighter_gobj, u32 flags); RMX_XL(LankyUSP_end_initial_, ftRemixLankyUSPEndSetStatus)
static void rmxLankyUSPEndInitial(GObj *fighter_gobj, u32 flags)
{
    LankyUSP_end_initial_(fighter_gobj, flags);
}
#else
extern void rmxLankyUSPEndInitial(GObj *fighter_gobj, u32 flags);
#endif
#ifdef PORT
extern void LankyUSP_turn_intial_(GObj *fighter_gobj); RMX_XL(LankyUSP_turn_intial_, ftRemixLankyUSPTurnSetStatus)
static void rmxLankyUSPTurnInitial(GObj *fighter_gobj)
{
    LankyUSP_turn_intial_(fighter_gobj);
}
#else
extern void rmxLankyUSPTurnInitial(GObj *fighter_gobj);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH64_H_ */
void rmxLankyUSPMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 timer;
    s8 stick_x;
    s32 abs_x;

    /* 1. Timer decrement and expiration check */
    timer = RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) - 1;
    RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) = timer; /* task 157: the asm stores in the branch delay slot, also when the timer hits 0 */
    if (timer == 0)
    {
        /* Flight duration elapsed: end flight with preserve flags 0x0803 */
        rmxLankyUSPEndInitial(fighter_gobj, LANKY_USP_PRESERVE_TIMER_FLAGS);
        return;
    }

    /* 2. Manual B-button tap cancel check */
    if (fp->input.pl.button_tap & B_BUTTON)
    {
        /* Player manually cancelled: end flight with preserve flags 0x0003 */
        rmxLankyUSPEndInitial(fighter_gobj, LANKY_USP_PRESERVE_CANCEL_FLAGS);
        return;
    }

    /* 3. Check horizontal stick deflection for turn */
    stick_x = fp->input.pl.stick_range.x;
    abs_x = (stick_x < 0) ? -stick_x : stick_x;

    if (abs_x >= LANKY_USP_STICK_X_THRESHOLD)
    {
        /* Turn if stick direction opposes current facing direction */
        if (((stick_x < 0) && (fp->lr > 0)) || ((stick_x > 0) && (fp->lr < 0)))
        {
            rmxLankyUSPTurnInitial(fighter_gobj);
        }
    }
}
