/* SRD twin of src/remix/callee/rmxGoemonNSPGroundWalkPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 1789c063dc84e32580aa81fe83dce6782c264cb9781b664747a81a9c84a18f25
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.ground_walk_physics_ (0x805709E8), rmxGoemonNSPGroundWalkPhysics from src/remix/verified/goemon_ground_walk_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
void rmxGoemonNSPGroundWalkPhysics(GObj *fighter_gobj) /* 0x805709e8 */
{
    ftPhysicsSetGroundVelAbsStickRange(ftGetStruct(fighter_gobj), 0.25F, 30.0F);
    ftPhysicsSetGroundVelTransferAir(fighter_gobj);
}
