/* SRD twin of src/remix/callee/rmxLankyUSPBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 01504b1834d3a0c29355511d7441252f90b0c492b638839ccac87cd747f9a0a8
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyUSP.begin_main_ (0x8058950C), rmxLankyUSPBeginMain from src/remix/verified/lanky_usp_begin_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxLankyUSPMoveInitial srd_pull_rmxLankyUSPBeginMain_rmxLankyUSPMoveInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH52_H_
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
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define LANKY_ACTION_USP_MOVE                   231 /* 0x00E7: Lanky Up Special Ascending Movement (Action.USPMove) */
#define LANKY_USP_MAX_TIME                      120     /* Balloon flight duration timer (frames) */
#define LANKY_USP_MOVE_STATUS_FLAGS             (FTSTATUS_PRESERVE_LOOPSFX | FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_HIT) /* 0x0803 */
void rmxLankyUSPMoveInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH52_H_ */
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
void rmxLankyUSPBeginMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check if startup animation has concluded */
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        /* Initialize balloon duration timer (120 frames) */
        RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) = LANKY_USP_MAX_TIME;

        /* Transition to sustained balloon movement */
        rmxLankyUSPMoveInitial(fighter_gobj);
    }
}
