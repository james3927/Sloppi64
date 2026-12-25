/* SRD twin of src/remix/callee/rmxEbiDSPRecoilAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 32124e58dfd32fb3bba41890e3a82f94bfc5c83d5db8ba303107e9cba75d05ba
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): EbiDSP.recoil_air_collision_ (0x8057BDC8), rmxEbiDSPRecoilAirCollision from src/remix/verified/ebi_dsp_recoil_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxEbiDSPRecoilGroundTransition srd_pull_rmxEbiDSPRecoilAirCollision_rmxEbiDSPRecoilGroundTransition
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH63_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <sys/utils.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
void rmxEbiDSPRecoilGroundTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH63_H_ */
void rmxEbiDSPRecoilGroundTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Switch fighter kinetics to grounded state */
    mpCommonSetFighterGround(fp);

    /* Transition action to standard heavy landing (Action 32) */
    ftMainSetStatus(fighter_gobj, nFTCommonStatusLandingHeavy, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
}
sb32 rmxEbiDSPRecoilAirCollision(GObj *fighter_gobj)
{
    return mpCommonProcFighterCliff(fighter_gobj, rmxEbiDSPRecoilGroundTransition);
}
