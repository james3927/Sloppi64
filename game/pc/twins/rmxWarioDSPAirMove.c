/* SRD twin of src/remix/callee/rmxWarioDSPAirMove.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 05fa337a565bfb49be8cad7f7577fd77078e831e3d8ed808b38ba0a551e0ce01
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WarioDSP.air_move_ (0x80545958), rmxWarioDSPAirMove from src/remix/verified/wario_dsp_air_move.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH36_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define WARIO_DSP_DECEL                         0.875F  /* 0x3F600000: Deceleration factor */
#define WARIO_DSP_BEGIN                         1       /* Moveset temp variable 3 value 1: slow down Y velocity */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH36_H_ */
void rmxWarioDSPAirMove(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Dampen horizontal aerial velocity */
    fp->physics.vel_air.x *= WARIO_DSP_DECEL;

    /* 2. Check BEGIN phase from moveset command 0x5C */
    if (fp->motion_vars.flags.flag2 == WARIO_DSP_BEGIN)
    {
        fp->physics.vel_air.y *= WARIO_DSP_DECEL;
    }
}
