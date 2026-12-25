/* SRD twin of src/remix/callee/rmxConkerDSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: fd236cc0693ec48a256c5737b877435b83f826258a19c3ac5721c510cd35055a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.ground_collision (0x80557B40), rmxConkerDSPGroundCollision from src/remix/verified/conker_dsp_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxConkerDSPGroundToAir srd_pull_rmxConkerDSPGroundCollision_rmxConkerDSPGroundToAir
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH20_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <gm/gmcollision.h>
#include <it/itmain.h>
#include <PR/os.h>
#include "rmx.h"
#define CONKER_ACTION_DSP_AIR               241 /* 0x00F1: Down Special Air Grenade Toss */
void rmxConkerDSPGroundToAir(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH20_H_ */
void rmxConkerDSPGroundToAir(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterAir(fp);
    ftMainSetStatus(fighter_gobj, CONKER_ACTION_DSP_AIR, fighter_gobj->anim_frame, 1.0F, FTSTATUS_PRESERVE_COLANIM);
    ftPhysicsClampAirVelXMax(fp);
}
sb32 rmxConkerDSPGroundCollision(GObj *fighter_gobj)
{
    return mpCommonProcFighterOnEdge(fighter_gobj, rmxConkerDSPGroundToAir);
}
