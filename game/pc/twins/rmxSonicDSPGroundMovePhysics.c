/* SRD twin of src/remix/callee/rmxSonicDSPGroundMovePhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 407f815427fbacfb9f0ea0e299202685458a790bc8950154def28e9489025d62
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicDSP.ground_move_physics_ (0x80561100), rmxSonicDSPGroundMovePhysics from src/remix/verified/special_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* BSR's name for the same table (dMPCollisionMaterialFrictions at the same N64 address) */
#define dRmxSurfaceFrictionTable dMPCollisionMaterialFrictions
#endif
#include <ft/fighter.h>
#include "rmx.h"
extern f32 dRmxSurfaceFrictionTable[];
static void rmxGroundPhysics(GObj *fighter_gobj, f32 mul)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftPhysicsSetGroundVelFriction(fp, dRmxSurfaceFrictionTable[fp->coll_data.floor_flags & MAP_VERTEX_MAT_MASK] * mul);
    ftPhysicsSetGroundVelTransferAir(fighter_gobj);
}
void rmxSonicDSPGroundMovePhysics(GObj *fighter_gobj) /* 0x80561100 */
{
    rmxGroundPhysics(fighter_gobj, 0.25F);
}
