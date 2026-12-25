/* SRD twin of src/remix/callee/rmxPhantasmAirPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: cbee167e521018c2b49349ce1488e069b6955f7b7d93fb052b9de80e774ba830
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Phantasm.air_physics_ (0x8053F56C), rmxPhantasmAirPhysics from src/remix/verified/phantasm_air_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH30_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include "rmx.h"
#define PHANTASM_AIR_PHASE_SLOW_FALL        5    /* SLOW_FALL (0x5) */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH30_H_ */
void rmxPhantasmAirPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag2 == PHANTASM_AIR_PHASE_SLOW_FALL)
    {
        /* Allows stick steering drift in recovery slow-fall phase */
        ftPhysicsApplyAirVelDrift(fighter_gobj);
    }
    else
    {
        /* Prevents player drift steering during startup and dash phases */
        ftPhysicsApplyAirVelFriction(fighter_gobj);
    }
}
