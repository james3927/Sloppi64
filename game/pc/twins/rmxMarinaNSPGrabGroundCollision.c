/* SRD twin of src/remix/callee/rmxMarinaNSPGrabGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 20ac96f140e735462a3c689b849063c7322ec2ee827ffc61bdbd7a8a2ee64ac6
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarinaNSP.grab_ground_collision_ (0x8056908C), rmxMarinaNSPGrabGroundCollision from src/remix/verified/marina_nsp_grab_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
void rmxMarinaNSPGrabGroundToAir(GObj *fighter_gobj) /* 0x80569100 */
{
    mpCommonSetFighterAir(ftGetStruct(fighter_gobj));
    ftMainSetStatus(fighter_gobj, ftGetStruct(fighter_gobj)->status_id + 5, fighter_gobj->anim_frame, 1.0F, FTSTATUS_PRESERVE_COLANIM);
}
void rmxMarinaNSPGrabGroundCollision(GObj *fighter_gobj) /* 0x8056908c */
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxMarinaNSPGrabGroundToAir);
}
