/* SRD twin of src/remix/callee/rmxWarioNSPRecoilPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e48a910969ddcc5f8f74cb87b3ba7fb44bdbbc2e234cbfbef77160c31c16fd5c
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WarioNSP.recoil_physics_ (0x80545184), rmxWarioNSPRecoilPhysics from src/remix/verified/wario_nsp_recoil_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH27_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftcommon.h>
#include <PR/os.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH27_H_ */
void rmxWarioNSPRecoilPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /*
     * Temp variable 2 at offset 0x0180 (motion_vars.flags.flag1):
     * Controls whether the player has stick drift authority during recoil.
     */
    if (fp->motion_vars.flags.flag1 != 0)
    {
        ftPhysicsApplyAirVelDrift(fighter_gobj);
    }
    else
    {
        ftPhysicsApplyAirVelFriction(fighter_gobj);
    }
}
