/* SRD twin of pc/callee/rmxConkerDSPAirCollisionFail.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d3f0abc117a660cab4e0c7ede872ee78c706a4459558cf52370ede001bdd1a2c
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.air_collision_fail (0x80557CA0), rmxConkerDSPAirCollisionFail from src/remix/verified/conker_dsp_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#define CONKER_ACTION_DSP_GROUND_FAIL       239 /* 0x00EF: Down Special Ground Grenade Fail */
void rmxConkerDSPAirToGroundFail(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH20_H_ */
/* In a composed build the bulk210 twin supplies this same callback. */
#ifndef SRD_OVERRIDE_ftRemixConkerDSPAirToGroundFail
void rmxConkerDSPAirToGroundFail(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterGround(fp);
    ftMainSetStatus(fighter_gobj, CONKER_ACTION_DSP_GROUND_FAIL, fighter_gobj->anim_frame, 1.0F, FTSTATUS_PRESERVE_COLANIM);
}
#endif
sb32 rmxConkerDSPAirCollisionFail(GObj *fighter_gobj)
{
    return mpCommonProcFighterLanding(fighter_gobj, rmxConkerDSPAirToGroundFail);
}
