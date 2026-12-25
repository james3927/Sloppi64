/* SRD twin of src/remix/callee/rmxSheikUSPGroundBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 5184c4210db660516869566b0e4d605adb2032b95cd5554cb9df7053c6397be8
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikUSP.ground_begin_collision_ (0x805650E4), rmxSheikUSPGroundBeginCollision from src/remix/verified/mewtwo_sonic_sheik_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSheikUSPAirBeginTransition srd_pull_rmxSheikUSPGroundBeginCollision_rmxSheikUSPAirBeginTransition
#endif
#include <ft/fighter.h>
#include "rmx.h"
#define SHEIK_ACTION_USPA_BEGIN             231 /* li a1,0xe7; draft: 230 */
void rmxSheikUSPAirBeginTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterAir(fp);

    ftMainSetStatus(
        fighter_gobj,
        SHEIK_ACTION_USPA_BEGIN,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_NONE);

    ftPhysicsClampAirVelXMax(fp);
}
void rmxSheikUSPGroundBeginCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxSheikUSPAirBeginTransition);
}
