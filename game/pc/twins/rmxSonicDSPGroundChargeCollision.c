/* SRD twin of src/remix/callee/rmxSonicDSPGroundChargeCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 8044c5d50aab576ad26b0006b87403ed6c3d1b8c255544c72794b9f3be5d2bc3
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicDSP.ground_charge_collision_ (0x80560D98), rmxSonicDSPGroundChargeCollision from src/remix/verified/mewtwo_sonic_sheik_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSonicDSPAirChargeTransition srd_pull_rmxSonicDSPGroundChargeCollision_rmxSonicDSPAirChargeTransition
#endif
#include <ft/fighter.h>
#include "rmx.h"
#define SONIC_ACTION_DSP_AIR_CHARGE         249 /* li a1,0xf9; draft: 247 */
void rmxSonicDSPAirChargeTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterAir(fp);

    ftMainSetStatus(
        fighter_gobj,
        SONIC_ACTION_DSP_AIR_CHARGE,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_NONE);

    ftPhysicsClampAirVelXMax(fp);
}
void rmxSonicDSPGroundChargeCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxSonicDSPAirChargeTransition);
}
