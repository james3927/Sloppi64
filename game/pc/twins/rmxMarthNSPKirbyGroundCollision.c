/* SRD twin of src/remix/callee/rmxMarthNSPKirbyGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 534b2e7e55ba2e948b0d61e3dd7a9944f01d27a7de551f03fa92333d5bf723f9
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarthNSP.kirby_ground_collision_ (0x8055CFEC), rmxMarthNSPKirbyGroundCollision from src/remix/verified/marth_nsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarthNSPGroundToAir srd_pull_rmxMarthNSPKirbyGroundCollision_rmxMarthNSPGroundToAir
#endif
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_MARTH_NSP_FLAGS 0x2003 /* keep hitboxes, colanim, sword trail */
void rmxMarthNSPGroundToAir(GObj *fighter_gobj) /* 0x8055d034 */
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterAir(fp);
    ftMainSetStatus(fighter_gobj, ftGetStruct(fighter_gobj)->status_id + 7, fighter_gobj->anim_frame, 1.0F, RMX_MARTH_NSP_FLAGS);
    ftPhysicsClampAirVelXMax(fp);
}
void rmxMarthNSPKirbyGroundCollision(GObj *fighter_gobj) /* 0x8055cfec */
{
    mpCommonProcFighterOnFloor(fighter_gobj, rmxMarthNSPGroundToAir);
}
