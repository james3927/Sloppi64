/* SRD twin of src/remix/callee/rmxGoemonNSPGroundBackWalkPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6f978318c5dd36f61fef3223fe9d4f38c4cc181c852c5ea72e41f4ee9c1b818d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.ground_back_walk_physics_ (0x80570A18), rmxGoemonNSPGroundBackWalkPhysics from src/remix/verified/goemon_ground_walk_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
void rmxGoemonNSPGroundBackWalkPhysics(GObj *fighter_gobj) /* 0x80570a18 */
{
    ftPhysicsSetGroundVelAbsStickRange(ftGetStruct(fighter_gobj), -0.25F, 30.0F);
    ftPhysicsSetGroundVelTransferAir(fighter_gobj);
}
