/* SRD twin of src/remix/callee/rmxBanjoNSPAirShootPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 87730e2bd83a22d101f648711be9eb8759f9acf5cefa9d6c08ca3a2f6f9e4a07
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoNSP.air_shoot_physics_ (0x8057816C), rmxBanjoNSPAirShootPhysics from src/remix/verified/banjo_air_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH23_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftanimend.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH23_H_ */
void rmxBanjoNSPAirShootPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag1 != 0)
    {
        ftPhysicsApplyAirVelDrift(fighter_gobj);
    }
    else
    {
        ftPhysicsApplyAirVelFriction(fighter_gobj);
    }
}
