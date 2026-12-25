/* SRD twin of src/remix/callee/rmxMewtwoUSPGroundBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 69f40055ea60c93cba5281458040990900e91a21b54a215d9bf01ee875df44e0
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MewtwoUSP.ground_begin_collision_ (0x8055A534), rmxMewtwoUSPGroundBeginCollision from src/remix/verified/mewtwo_sonic_sheik_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
#define MEWTWO_ACTION_USP_AIR_BEGIN         237
void rmxMewtwoUSPAirBeginTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterAir(fp);

    ftMainSetStatus(
        fighter_gobj,
        MEWTWO_ACTION_USP_AIR_BEGIN,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_NONE);

    ftPhysicsClampAirVelXMax(fp);
}
void rmxMewtwoUSPGroundBeginCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxMewtwoUSPAirBeginTransition);
}
