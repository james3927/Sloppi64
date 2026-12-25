/* SRD twin of src/remix/callee/rmxDSamusDSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 59d806b3aa7b058246b3fc19f95119e176ceba1170ad3aafe86b603964142682
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DSamusDSP.air_collision_ (0x805481B4), rmxDSamusDSPAirCollision from src/remix/verified/crash_dsamus_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDSamusDSPLandingInitial srd_pull_rmxDSamusDSPAirCollision_rmxDSamusDSPLandingInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH35_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftdef.h>
#include <ft/ftmain.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define DSAMUS_ACTION_DSP_LANDING               233 /* 0x00E9: Dark Samus Down Special Landing */
#define DSAMUS_DSP_LANDING_VEL_MUL              0.625F /* 0x3F200000: Down special landing horizontal velocity factor */
void rmxDSamusDSPLandingInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH35_H_ */
void rmxDSamusDSPLandingInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterGround(fp);
    fp->physics.vel_ground.x *= DSAMUS_DSP_LANDING_VEL_MUL;
    ftMainSetStatus(
        fighter_gobj,
        DSAMUS_ACTION_DSP_LANDING,
        0.0F,
        1.0F,
        FTSTATUS_PRESERVE_NONE);
}
void rmxDSamusDSPAirCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag2 != 0)
    {
        mpCommonProcFighterLanding(fighter_gobj, rmxDSamusDSPLandingInitial);
    }
    else
    {
        mpCommonProcFighterCliffFloorCeil(fighter_gobj);
    }
}
