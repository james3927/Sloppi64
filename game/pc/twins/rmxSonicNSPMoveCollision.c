/* SRD twin of src/remix/callee/rmxSonicNSPMoveCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 73361760ca810707d06d33f08af41ad244d45e4b7cbff01484d6abd5f7e9a506
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicNSP.move_collision_ (0x8055FD44), rmxSonicNSPMoveCollision from src/remix/verified/sonic_nsp_recoil_move_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
extern void dRmxSonicNSPBounceInitial(GObj *fighter_gobj); RMX_XL(dRmxSonicNSPBounceInitial, ftRemixSonicNSPBounceInitial)
void rmxSonicNSPMoveCollision(GObj *fighter_gobj) /* 0x8055fd44 */
{
    mpCommonProcFighterLanding(fighter_gobj, dRmxSonicNSPBounceInitial);
}
