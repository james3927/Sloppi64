/* SRD twin of src/remix/callee/rmxWarioNSPAirMove.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7ac5fd05be5001ae8db370f544e00a1e495b39579a4a244ee6e1f01d1ac1d052
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WarioNSP.air_move_ (0x80544EE8), rmxWarioNSPAirMove from src/remix/verified/wario_nsp_air_move.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH33_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define WARIO_NSP_MOVE_BEGIN                    1   /* Moveset temp variable 3 value 1: slow movement */
#define WARIO_NSP_MOVE_MOVE                     2   /* Moveset temp variable 3 value 2: apply full speed */
#define WARIO_NSP_DECEL                         0.875F  /* 0x3F600000: Body slam startup deceleration factor */
#define WARIO_NSP_GRAVITY                       2.75F   /* 0x40300000: Body slam vertical gravity / fall speed */
#define WARIO_NSP_X_SPEED                       64.0F   /* 0x42800000: Body slam horizontal air speed */
#define WARIO_NSP_Y_SPEED                       30.0F   /* 0x41F00000: Body slam base vertical jump speed */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH33_H_ */
void rmxWarioNSPAirMove(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Evaluate movement phase flags from moveset command 0x5C */
    if (fp->motion_vars.flags.flag2 == WARIO_NSP_MOVE_BEGIN)
    {
        fp->physics.vel_air.x *= WARIO_NSP_DECEL;
        fp->physics.vel_air.y = WARIO_NSP_GRAVITY;
    }
    else if (fp->motion_vars.flags.flag2 == WARIO_NSP_MOVE_MOVE)
    {
        fp->physics.vel_air.x = WARIO_NSP_X_SPEED * (f32)fp->lr;
    }

    /* 2. Evaluate vertical launch impulse trigger from moveset command 0x58 */
    if (fp->motion_vars.flags.flag1 != 0)
    {
        f32 angle;

        fp->motion_vars.flags.flag1 = 0;
        angle = ftCaptainSpecialNGetAngle(fp->input.pl.stick_range.y);
        fp->physics.vel_air.y = (sinf(angle) * WARIO_NSP_X_SPEED * 0.75F) + WARIO_NSP_Y_SPEED;
    }
}
