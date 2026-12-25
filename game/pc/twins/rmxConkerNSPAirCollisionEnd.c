/* SRD twin of src/remix/callee/rmxConkerNSPAirCollisionEnd.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c3205c6ee490b626d9474b19884a9f70b81b07875f35969b6bd0830083745e11
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerNSP.air_collision_end_ (0x80556BD8), rmxConkerNSPAirCollisionEnd from src/remix/verified/conker_nsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxConkerNSPAirToGround srd_pull_rmxConkerNSPAirCollisionEnd_rmxConkerNSPAirToGround
#endif
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_CONKER_NSP_FLAGS 0x0800
void rmxConkerNSPAirToGround(GObj *fighter_gobj) /* 0x80556c7c */
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterGround(fp);
    ftMainSetStatus(fighter_gobj, fp->status_id - 3, fighter_gobj->anim_frame, 1.0F, RMX_CONKER_NSP_FLAGS);
}
void rmxConkerNSPAirCollisionEnd(GObj *fighter_gobj) /* 0x80556bd8 */
{
    if (fighter_gobj->anim_frame < 6.0F)
    {
        mpCommonProcFighterLanding(fighter_gobj, rmxConkerNSPAirToGround);
    }
    else mpCommonProcFighterCliffWaitOrLanding(fighter_gobj);
}
