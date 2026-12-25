/* SRD twin of src/remix/callee/rmxGoemonUSPAttackMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 14c23e04077c9cd43a660ce876e0cd54a0c28433562f226bb02fe84620c3b1f9
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonUSP.attack_main_ (0x80571404), rmxGoemonUSPAttackMain from src/remix/verified/goemon_usp_attack_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxGoemonUSPSharedInitial srd_pull_rmxGoemonUSPAttackMain_rmxGoemonUSPSharedInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH44_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftmario/ftmariofunctions.h>
#include <ft/ftchar/ftdonkey/ftdonkeyfunctions.h>
#include <it/itmanager.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32*)((u8*)(fp) + (off)))
#define GOEMON_ACTION_USP                       223 /* 0x00DF: Goemon USP Idle/Cloud */
#define GOEMON_USP_MAX_TIME                     80      /* Frame timer limit before free fall (GoemonSpecial.asm:1282) */
#define GOEMON_USP_AIR_SPEED_MULTIPLIER         0.9375F /* 0x3F700000: free fall horizontal drift multiplier */
#define GOEMON_USP_LANDING_FSM                  0.25F   /* 0x3E800000: landing lag factor (LANDING_FSM) */
void rmxGoemonUSPSharedInitial(GObj *fighter_gobj, s32 status_id);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH44_H_ */
void rmxGoemonUSPSharedInitial(GObj *fighter_gobj, s32 status_id)
{
    FTStruct *fp;

    /* Transition action: status_id, frame_begin = 0.0F, anim_speed = 1.0F, flags = 0 */
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);

    /* Play initial animation events */
    ftMainPlayAnimEventsAll(fighter_gobj);

    /* Set temp variable 2 (motion_vars.flags.flag1) to 1 */
    fp = ftGetStruct(fighter_gobj);
    fp->motion_vars.flags.flag1 = 1;
}
void rmxGoemonUSPAttackMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 timer = RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait);

    /* 1. Check if attack time has exceeded maximum allowed cloud duration (80 frames) */
    if (timer < GOEMON_USP_MAX_TIME)
    {
        /* Increment frame timer */
        RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) = timer + 1;

        /* Check if animation playback has concluded */
        if (fighter_gobj->anim_frame <= 0.0F)
        {
            /* Return to base cloud state */
            rmxGoemonUSPSharedInitial(fighter_gobj, GOEMON_ACTION_USP);
        }
    }
    else
    {
        /* Timer expired: force into free fall with custom drift and 0.25F landing lag */
        ftCommonFallSpecialSetStatus(
            fighter_gobj,
            GOEMON_USP_AIR_SPEED_MULTIPLIER,
            FALSE,
            TRUE,
            FALSE,
            GOEMON_USP_LANDING_FSM,
            FALSE
        );
    }
}
