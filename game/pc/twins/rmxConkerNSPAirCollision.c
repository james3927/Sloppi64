/* SRD twin of src/remix/callee/rmxConkerNSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 84087ef2b8b9d7c87b9cc59c2ca8343eebeeea9f186156a1fb783d45f26055cd
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerNSP.air_collision_ (0x80556BB0), rmxConkerNSPAirCollision from src/remix/verified/conker_nsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_CONKER_NSP_FLAGS 0x0800
void rmxConkerNSPAirToGround(GObj *fighter_gobj) /* 0x80556c7c */
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterGround(fp);
    ftMainSetStatus(fighter_gobj, fp->status_id - 3, fighter_gobj->anim_frame, 1.0F, RMX_CONKER_NSP_FLAGS);
}
void rmxConkerNSPAirCollision(GObj *fighter_gobj) /* 0x80556bb0 */
{
    mpCommonProcFighterLanding(fighter_gobj, rmxConkerNSPAirToGround);
}
