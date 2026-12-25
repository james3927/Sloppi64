/* SRD twin of src/remix/callee/rmxMarthNSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 05c61da0d30fa651f476969cb1142e6f68265b2d24eef18ec2e38f73a43a1d91
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarthNSP.air_collision_ (0x8055D010), rmxMarthNSPAirCollision from src/remix/verified/marth_nsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarthNSPAirToGround srd_pull_rmxMarthNSPAirCollision_rmxMarthNSPAirToGround
#endif
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_MARTH_NSP_FLAGS 0x2003 /* keep hitboxes, colanim, sword trail */
void rmxMarthNSPAirToGround(GObj *fighter_gobj) /* 0x8055d084 */
{
    mpCommonSetFighterGround(ftGetStruct(fighter_gobj));
    ftMainSetStatus(fighter_gobj, ftGetStruct(fighter_gobj)->status_id - 7, fighter_gobj->anim_frame, 1.0F, RMX_MARTH_NSP_FLAGS);
}
void rmxMarthNSPAirCollision(GObj *fighter_gobj) /* 0x8055d010 */
{
    mpCommonProcFighterLanding(fighter_gobj, rmxMarthNSPAirToGround);
}
