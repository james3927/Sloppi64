/* SRD twin of src/remix/callee/rmxLankyUSPTurnMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 9e0b5e391d02ec0bd1ef3f497c34400a913da443c921e026a1b257cce4c2a3bc
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyUSP.turn_main_ (0x805895D0), rmxLankyUSPTurnMain from src/remix/verified/lanky_usp_turn_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxLankyUSPMoveInitial from src/remix/verified/lanky_usp_begin_main.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxLankyUSPMoveInitial srd_pull_rmxLankyUSPTurnMain_rmxLankyUSPMoveInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH60_H_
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
#include <mp/mptypes.h>
#include <sys/objanim.h>
#include <sys/utils.h>
#include <PR/os.h>
#include <PR/gu.h>
#include <math.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
void rmxLankyUSPMoveInitial(GObj *fighter_gobj);
#ifdef PORT
extern void LankyUSP_end_initial_(GObj *fighter_gobj, u32 flags); RMX_XL(LankyUSP_end_initial_, ftRemixLankyUSPEndSetStatus)
static void rmxLankyUSPEndInitial(GObj *fighter_gobj, u32 flags)
{
    LankyUSP_end_initial_(fighter_gobj, flags);
}
#else
extern void rmxLankyUSPEndInitial(GObj *fighter_gobj, u32 flags);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH60_H_ */
void rmxLankyUSPTurnMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 timer;

    /* 1. Direction reversal triggered by animation script keyframe */
    if (fp->motion_vars.flags.flag0 != 0)
    {
        fp->lr = -fp->lr;
        fp->motion_vars.flags.flag0 = 0;
    }

    /* 2. Timer decrement and expiration check */
    timer = RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait);
    timer--;
    RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) = timer; /* task 157: the asm stores in the branch delay slot, also when the timer hits 0 */
    if (timer == 0)
    {
        /* Flight duration elapsed: end flight with preserve flags 0x0803 */
        rmxLankyUSPEndInitial(fighter_gobj, FTSTATUS_PRESERVE_LOOPSFX | FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_HIT);
        return;
    }

    /* 3. Manual B-button cancel check */
    if (fp->input.pl.button_tap & B_BUTTON)
    {
        /* Player manually cancelled: end flight with preserve flags 0x0003 */
        rmxLankyUSPEndInitial(fighter_gobj, FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_HIT);
        return;
    }

    /* 4. Turn animation completion check */
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        /* Turn complete: resume forward balloon travel */
        rmxLankyUSPMoveInitial(fighter_gobj);
    }
}

// ---- pulled in: rmxLankyUSPMoveInitial from src/remix/verified/lanky_usp_begin_main.c
#include <sys/obj.h>
#define LANKY_ACTION_USP_MOVE                   231 /* 0x00E7: Lanky Up Special Ascending Movement (Action.USPMove) */
#define LANKY_USP_MOVE_STATUS_FLAGS             (FTSTATUS_PRESERVE_LOOPSFX | FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_HIT) /* 0x0803 */
void rmxLankyUSPMoveInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Transition action to USPMove with frame 0.0F, speed 1.0F, and preserve flags 0x0803 */
    ftMainSetStatus(
        fighter_gobj,
        LANKY_ACTION_USP_MOVE,
        0.0F,
        1.0F,
        LANKY_USP_MOVE_STATUS_FLAGS);

    /* 2. Process initial animation script commands and hitboxes */
    ftMainPlayAnimEventsAll(fighter_gobj);

    /* 3. Consume all remaining mid-air jumps */
    fp->jumps_used = fp->attr->jumps_max;

    /* 4. Set kinetic state to aerial */
    fp->ga = nMPKineticsAir;
}
