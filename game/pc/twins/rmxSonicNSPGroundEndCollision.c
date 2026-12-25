/* SRD twin of src/remix/callee/rmxSonicNSPGroundEndCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7327fc253cb0001d041749a485092195efd96ccca0ba8ce55cecaadf687ee9af
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicNSP.ground_end_collision_ (0x8055FF08), rmxSonicNSPGroundEndCollision from src/remix/verified/sonic_nsp_end_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_FKIND_JKIRBY 0x30
#define RMX_IS_KIRBY(fp) (((fp)->fkind == nFTKindKirby) || ((fp)->fkind == RMX_FKIND_JKIRBY))
void rmxSonicNSPAirEndTransition(GObj *fighter_gobj) /* 0x8055ffac */
{
    s32 status_id;

    mpCommonSetFighterAir(ftGetStruct(fighter_gobj));
    if (RMX_IS_KIRBY(ftGetStruct(fighter_gobj)))
    {
        status_id = 0x162;
    }
    else status_id = 0x101;
    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, 1);
    ftPhysicsClampAirVelXMax(ftGetStruct(fighter_gobj));
}
void rmxSonicNSPGroundEndCollision(GObj *fighter_gobj) /* 0x8055ff08 */
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxSonicNSPAirEndTransition);
}
