/* SRD twin of src/remix/callee/rmxGoemonUSPJumpMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4de32de63dd5debe47165a86e4dab7267d10ba2f061ab7b43280d75958e7fc85
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonUSP.jump_main_ (0x80571478), rmxGoemonUSPJumpMain from src/remix/verified/goemon_usp_jump_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH49_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define GOEMON_USP_JUMP_SPEED                   64.0F /* 0x42800000: Jump Y velocity */
#define GOEMON_USP_AIR_SPEED_MULTIPLIER         0.9375F /* 0x3F700000: Special fall horizontal speed multiplier */
#define GOEMON_USP_LANDING_FSM                  0.25F   /* 0x3E800000: Special fall landing lag multiplier */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH49_H_ */
void rmxGoemonUSPJumpMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* If temp variable 1 (motion_vars.flags.flag0) == 1, trigger upward jump impulse */
    if (fp->motion_vars.flags.flag0 == 1)
    {
        fp->motion_vars.flags.flag0 = 2;
        fp->physics.vel_air.y = GOEMON_USP_JUMP_SPEED;
    }

    /* Check if animation playback has concluded */
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        /* Transition into Special Fall with 0.9375F horizontal speed multiplier and 0.25F landing lag */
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
