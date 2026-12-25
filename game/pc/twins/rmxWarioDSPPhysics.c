/* SRD twin of src/remix/callee/rmxWarioDSPPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b6d9db76e0f2596add7ff74e6ff6298ac69a8b35357796e7c618c47e05a744b5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WarioDSP.physics_ (0x805459C0), rmxWarioDSPPhysics from src/remix/verified/wario_dsp_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH16_H_
#include <ft/fighter.h>
#include <ft/ftcommon.h>
#include <mp/mpcommon.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftanimend.h>
#include <ft/ftdef.h>
#include <gm/gmdef.h>
#include "rmx.h"
#define WARIO_DSP_STATE_BEGIN               1   /* Motion variable flag2 state: initiation / charging */
#define WARIO_DSP_STATE_MOVE                2   /* Motion variable flag2 state: descending */
#define WARIO_DSP_MOVE_Y_SPEED              (-80.0f) /* Descent velocity (0xC2A00000) */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH16_H_ */
void rmxWarioDSPPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /*
     * Check if player control is enabled:
     * If flag1 != 0, allow drift control via ftPhysicsApplyAirVelDrift.
     * Otherwise, apply locked aerial velocity via ftPhysicsApplyAirVelFriction.
     */
    if (fp->motion_vars.flags.flag1 != 0)
    {
        ftPhysicsApplyAirVelDrift(fighter_gobj);
    }
    else
    {
        ftPhysicsApplyAirVelFriction(fighter_gobj);
    }

    /* Check ground pound sub-state */
    if (fp->motion_vars.flags.flag2 == WARIO_DSP_STATE_BEGIN)
    {
        /* In startup phase: clamp negative Y velocity to 0 to suspend in air */
        if (fp->physics.vel_air.y < 0.0f)
        {
            fp->physics.vel_air.y = 0.0f;
        }
    }
    else if (fp->motion_vars.flags.flag2 == WARIO_DSP_STATE_MOVE)
    {
        /* In descent phase: lock Y velocity to constant downward speed (-80.0f) */
        fp->physics.vel_air.y = WARIO_DSP_MOVE_Y_SPEED;
    }
}
