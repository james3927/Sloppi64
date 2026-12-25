/* SRD twin of src/remix/callee/rmxSonicNSPAirRecoilCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7f7af4aa4e02a188d0f7783b2f775d6fcf58f2173fd1a003b7aaefc478dee249
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicNSP.air_recoil_collision_ (0x805600B4), rmxSonicNSPAirRecoilCollision from src/remix/verified/sonic_nsp_recoil_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_FKIND_JKIRBY 0x30
#define RMX_IS_KIRBY(fp) (((fp)->fkind == nFTKindKirby) || ((fp)->fkind == RMX_FKIND_JKIRBY))
static void rmxSonicNSPAirRecoilGroundTransition(GObj *fighter_gobj)
{
    s32 status_id;

    mpCommonSetFighterGround(ftGetStruct(fighter_gobj));
    if (RMX_IS_KIRBY(ftGetStruct(fighter_gobj)))
    {
        status_id = 0x163;
    }
    else status_id = 0x102;
    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, 1);
}
void rmxSonicNSPAirRecoilCollision(GObj *fighter_gobj) /* 0x805600b4 */
{
    mpCommonProcFighterLanding(fighter_gobj, rmxSonicNSPAirRecoilGroundTransition);
}
