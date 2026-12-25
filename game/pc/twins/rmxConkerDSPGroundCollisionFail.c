/* SRD twin of src/remix/callee/rmxConkerDSPGroundCollisionFail.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 44458500c00dac1a8de07e254991dbd6ae72ac1625449ed8bb3c067d0001c425
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.ground_collision_fail (0x80557BB8), rmxConkerDSPGroundCollisionFail from src/remix/verified/conker_dsp_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxConkerDSPGroundToAirFail srd_pull_rmxConkerDSPGroundCollisionFail_rmxConkerDSPGroundToAirFail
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
#define CONKER_ACTION_DSP_AIR_FAIL          245 /* 0x00F5: Down Special Air Grenade Fail */
void rmxConkerDSPGroundToAirFail(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH20_H_ */
void rmxConkerDSPGroundToAirFail(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterAir(fp);
    ftMainSetStatus(fighter_gobj, CONKER_ACTION_DSP_AIR_FAIL, fighter_gobj->anim_frame, 1.0F, FTSTATUS_PRESERVE_COLANIM);
    ftPhysicsClampAirVelXMax(fp);
}
sb32 rmxConkerDSPGroundCollisionFail(GObj *fighter_gobj)
{
    return mpCommonProcFighterOnEdge(fighter_gobj, rmxConkerDSPGroundToAirFail);
}
