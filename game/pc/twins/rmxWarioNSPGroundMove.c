/* SRD twin of src/remix/callee/rmxWarioNSPGroundMove.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 70531fad979cc2f6e0fe207b634bccaf225749d9167156502e3bc90cfe1978fb
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WarioNSP.ground_move_ (0x80544C94), rmxWarioNSPGroundMove from src/remix/verified/wario_nsp_ground_move.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH28_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include "rmx.h"
#define WARIO_NSP_MOVE_BEGIN                    1   /* Moveset temp variable 3 value 1: slow movement */
#define WARIO_NSP_MOVE_MOVE                     2   /* Moveset temp variable 3 value 2: apply full speed */
#define WARIO_NSP_X_SPEED                       64.0F /* 0x42800000: Base body slam ground velocity */
#define WARIO_NSP_DECEL                         0.875F /* 0x3F600000: Body slam startup deceleration factor */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH28_H_ */
void rmxWarioNSPGroundMove(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag2 == WARIO_NSP_MOVE_BEGIN)
    {
        fp->physics.vel_ground.x *= WARIO_NSP_DECEL;
    }
    else if (fp->motion_vars.flags.flag2 == WARIO_NSP_MOVE_MOVE)
    {
        fp->physics.vel_ground.x = WARIO_NSP_X_SPEED;
    }
}
