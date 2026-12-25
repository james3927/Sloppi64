/* SRD twin of src/remix/callee/rmxSonicDSPGroundEndCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7cb5354fc69c89c0676e573134c67e0cd17eaf6acdc964324ad3d0e279977ce2
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicDSP.ground_end_collision_ (0x805613B0), rmxSonicDSPGroundEndCollision from src/remix/verified/mewtwo_sonic_sheik_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSonicDSPAirEndTransition srd_pull_rmxSonicDSPGroundEndCollision_rmxSonicDSPAirEndTransition
#endif
#include <ft/fighter.h>
#include "rmx.h"
#define SONIC_ACTION_DSP_AIR_END            252 /* li a1,0xfc; draft: 249 */
void rmxSonicDSPAirEndTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterAir(fp);

    ftMainSetStatus(
        fighter_gobj,
        SONIC_ACTION_DSP_AIR_END,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_NONE);

    ftPhysicsClampAirVelXMax(fp);
}
void rmxSonicDSPGroundEndCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxSonicDSPAirEndTransition);
}
