/* SRD twin of src/remix/callee/rmxMarinaNSPGrabAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d6065231caf395bde7cfb67313d57171c26a7ddc52f0a02fbd3381f286c6db2f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarinaNSP.grab_air_collision_ (0x805690DC), rmxMarinaNSPGrabAirCollision from src/remix/verified/marina_nsp_grab_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
void rmxMarinaNSPGrabAirToGround(GObj *fighter_gobj) /* 0x80569144 */
{
    mpCommonSetFighterGround(ftGetStruct(fighter_gobj));
    ftMainSetStatus(fighter_gobj, ftGetStruct(fighter_gobj)->status_id - 5, fighter_gobj->anim_frame, 1.0F, FTSTATUS_PRESERVE_COLANIM);
}
void rmxMarinaNSPGrabAirCollision(GObj *fighter_gobj) /* 0x805690dc */
{
    mpCommonProcFighterLanding(fighter_gobj, rmxMarinaNSPGrabAirToGround);
}
