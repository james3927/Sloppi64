/* SRD twin of src/remix/callee/rmxCrashUSPCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 03552c6b8a5d947ffb6b5c921c31603f3dea82bd0fc6dc62f41b2c11d0ff0123
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashUSP.collision_ (0x80580858), rmxCrashUSPCollision from src/remix/verified/crash_dsamus_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxCrashUSPLandingInitial srd_pull_rmxCrashUSPCollision_rmxCrashUSPLandingInitial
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
#define CRASH_ACTION_USP_LANDING                237 /* 0x00ED: Crash Up Special Landing */
void rmxCrashUSPLandingInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH35_H_ */
void rmxCrashUSPLandingInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterGround(fp);
    ftMainSetStatus(
        fighter_gobj,
        CRASH_ACTION_USP_LANDING,
        0.0F,
        1.0F,
        FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);
    fp->physics.vel_ground.x = 0.0F;
}
void rmxCrashUSPCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->ga == nMPKineticsGround)
    {
        mpCommonSetFighterFallOnEdgeBreak(fighter_gobj);
    }
    else
    {
        mpCommonProcFighterCliff(fighter_gobj, rmxCrashUSPLandingInitial);
    }
}
