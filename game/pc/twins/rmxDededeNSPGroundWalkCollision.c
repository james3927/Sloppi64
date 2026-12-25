/* SRD twin of src/remix/callee/rmxDededeNSPGroundWalkCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 8c67f24d4badcb3ee14d61229420160ec568e30acf8f4995a7c1d36ffa0172af
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeNSP.ground_walk_collision_ (0x8056D724), rmxDededeNSPGroundWalkCollision from src/remix/verified/dedede_nsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
extern void dRmxDededeNSPGroundWalkFallInitial(GObj *fighter_gobj); RMX_XL(dRmxDededeNSPGroundWalkFallInitial, ftRemixDededeNSPGroundWalkFallInitial)
void rmxDededeNSPGroundWalkCollision(GObj *fighter_gobj) /* 0x8056d724 */
{
    mpCommonProcFighterOnFloor(fighter_gobj, dRmxDededeNSPGroundWalkFallInitial);
}
