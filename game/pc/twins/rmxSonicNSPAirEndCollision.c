/* SRD twin of src/remix/callee/rmxSonicNSPAirEndCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 98ff391d7cc33d6e193aa76756e80c982a6ce85641c6aff8631d7a3ee4b08e28
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicNSP.air_end_collision_ (0x8055FF2C), rmxSonicNSPAirEndCollision from src/remix/verified/sonic_nsp_end_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSonicNSPGroundEndTransition srd_pull_rmxSonicNSPAirEndCollision_rmxSonicNSPGroundEndTransition
#endif
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_FKIND_JKIRBY 0x30
#define RMX_IS_KIRBY(fp) (((fp)->fkind == nFTKindKirby) || ((fp)->fkind == RMX_FKIND_JKIRBY))
void rmxSonicNSPGroundEndTransition(GObj *fighter_gobj) /* 0x8055ff50 */
{
    s32 status_id;

    mpCommonSetFighterGround(ftGetStruct(fighter_gobj));
    if (RMX_IS_KIRBY(ftGetStruct(fighter_gobj)))
    {
        status_id = 0x161;
    }
    else status_id = 0x100;
    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, 1);
}
void rmxSonicNSPAirEndCollision(GObj *fighter_gobj) /* 0x8055ff2c */
{
    mpCommonProcFighterLanding(fighter_gobj, rmxSonicNSPGroundEndTransition);
}
