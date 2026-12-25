/* SRD twin of pc/callee/rmxConkerDSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 746d2d9bc778049fe01ebc8de070295fee4a20446576ea73b75ee1ab4bc044da
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.air_collision (0x80557C30), rmxConkerDSPAirCollision from src/remix/verified/conker_dsp_air_collision.c.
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
#define CONKER_ACTION_DSP_GROUND            236 /* 0x00EC: Down Special Ground Grenade Toss */
void rmxConkerDSPAirToGround(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH20_H_ */
/* In a composed build the bulk210 twin supplies this same callback. */
#ifndef SRD_OVERRIDE_ftRemixConkerDSPAirToGround
void rmxConkerDSPAirToGround(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterGround(fp);
    ftMainSetStatus(fighter_gobj, CONKER_ACTION_DSP_GROUND, fighter_gobj->anim_frame, 1.0F, FTSTATUS_PRESERVE_COLANIM);
}
#endif
sb32 rmxConkerDSPAirCollision(GObj *fighter_gobj)
{
    return mpCommonProcFighterLanding(fighter_gobj, rmxConkerDSPAirToGround);
}
