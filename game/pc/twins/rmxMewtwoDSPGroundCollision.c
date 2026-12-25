/* SRD twin of src/remix/callee/rmxMewtwoDSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 89f8608bafd83a89a778cac787cf04fbfbff377207d00ff0cd4ae976359ed09a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MewtwoDSP.ground_collision_ (0x8055AC74), rmxMewtwoDSPGroundCollision from src/remix/verified/mewtwo_dsp_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMewtwoDSPAirTransition srd_pull_rmxMewtwoDSPGroundCollision_rmxMewtwoDSPAirTransition
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH40_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define MEWTWO_ACTION_DSP_AIR                   230 /* 0x00E6: Mewtwo DSP Air */
void rmxMewtwoDSPAirTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH40_H_ */
void rmxMewtwoDSPAirTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterAir(fp);

    ftMainSetStatus(
        fighter_gobj,
        MEWTWO_ACTION_DSP_AIR,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_HIT);

    ftPhysicsClampAirVelXMax(fp);
}
void rmxMewtwoDSPGroundCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxMewtwoDSPAirTransition);
}
