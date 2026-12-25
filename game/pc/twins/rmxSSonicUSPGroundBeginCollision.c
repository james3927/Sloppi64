/* SRD twin of src/remix/callee/rmxSSonicUSPGroundBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: cc8539942712130c4e4fa47088cf5a3a833d014ed4164699314d02700ea3395c
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SSonicUSP.ground_begin_collision_ (0x805615A4), rmxSSonicUSPGroundBeginCollision from src/remix/verified/mewtwo_sonic_sheik_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSSonicUSPAirBeginTransition srd_pull_rmxSSonicUSPGroundBeginCollision_rmxSSonicUSPAirBeginTransition
#endif
#include <ft/fighter.h>
#include "rmx.h"
#define SSONIC_ACTION_USP_AIR_BEGIN         259
void rmxSSonicUSPAirBeginTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterAir(fp);

    ftMainSetStatus(
        fighter_gobj,
        SSONIC_ACTION_USP_AIR_BEGIN,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_NONE);

    ftPhysicsClampAirVelXMax(fp);
}
void rmxSSonicUSPGroundBeginCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxSSonicUSPAirBeginTransition);
}
