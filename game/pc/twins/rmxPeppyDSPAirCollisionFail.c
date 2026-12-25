/* SRD twin of src/remix/callee/rmxPeppyDSPAirCollisionFail.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 02b46c042dc16f2c06d479f319b06f2721377130b55cbac00591d6be56f2f203
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeppyDSP.air_collision_fail (0x80574F74), rmxPeppyDSPAirCollisionFail from src/remix/verified/peppy_dsp_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeppyDSPAirToGroundFail srd_pull_rmxPeppyDSPAirCollisionFail_rmxPeppyDSPAirToGroundFail
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH54_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define PEPPY_ACTION_DSP_IGNITE_GROUND          239 /* 0x00EF: Peppy Down Special Detonate Ground (Fail) */
void rmxPeppyDSPAirToGroundFail(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH54_H_ */
void rmxPeppyDSPAirToGroundFail(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Switch kinetics to grounded state */
    mpCommonSetFighterGround(fp);

    /* Change action to grounded detonation click, preserving animation frame and color */
    ftMainSetStatus(
        fighter_gobj,
        PEPPY_ACTION_DSP_IGNITE_GROUND, /* 239 / 0x00EF */
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_COLANIM /* 0x0002 */
    );
}
void rmxPeppyDSPAirCollisionFail(GObj *fighter_gobj)
{
    mpCommonProcFighterLanding(fighter_gobj, rmxPeppyDSPAirToGroundFail);
}
