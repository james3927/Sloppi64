/* SRD twin of src/remix/callee/rmxSonicNSPGroundRecoilCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c55cd390401680a45476468b2727c8a02e2dabb94a95b48d896227af10b10141
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicNSP.ground_recoil_collision_ (0x80560090), rmxSonicNSPGroundRecoilCollision from src/remix/verified/sonic_nsp_recoil_move_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSonicNSPAirRecoilTransition srd_pull_rmxSonicNSPGroundRecoilCollision_rmxSonicNSPAirRecoilTransition
#endif
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_FKIND_JKIRBY 0x30
#define RMX_IS_KIRBY(fp) (((fp)->fkind == nFTKindKirby) || ((fp)->fkind == RMX_FKIND_JKIRBY))
void rmxSonicNSPAirRecoilTransition(GObj *fighter_gobj)
{
    s32 status_id;

    mpCommonSetFighterAir(ftGetStruct(fighter_gobj));
    if (RMX_IS_KIRBY(ftGetStruct(fighter_gobj)))
    {
        status_id = 0x164;
    }
    else status_id = 0x103;
    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, 1);
    ftPhysicsClampAirVelXMax(ftGetStruct(fighter_gobj));
}
void rmxSonicNSPGroundRecoilCollision(GObj *fighter_gobj) /* 0x80560090 */
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxSonicNSPAirRecoilTransition);
}
