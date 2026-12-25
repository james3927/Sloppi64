/* SRD twin of src/remix/callee/rmxEbiDSPCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 10290e5671452db8730c6ef1107c65bdcc06c48b765a558f0273212e584ccc46
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): EbiDSP.collision_ (0x8057BBD4), rmxEbiDSPCollision from src/remix/verified/ebi_dsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxEbiDSPBeginLanding srd_pull_rmxEbiDSPCollision_rmxEbiDSPBeginLanding
#endif
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftfox/ftfoxfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <sys/utils.h>
#include <PR/os.h>
#include <PR/gu.h>
#include <math.h>
#include "rmx.h"
#define EBI_ACTION_DSP_LANDING                  241
#define EBI_DSP_MOVE                            2
void rmxEbiDSPBeginLanding(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Transition action to DSPLanding */
    ftMainSetStatus(fighter_gobj, EBI_ACTION_DSP_LANDING, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);

    /* 2. Switch kinetics to grounded */
    mpCommonSetFighterGround(fp);
}
void rmxEbiDSPCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Check if grounded */
    if (fp->ga == nMPKineticsGround)
    {
        mpCommonSetFighterFallOnEdgeBreak(fighter_gobj);
    }
    else if (fp->motion_vars.flags.flag2 == EBI_DSP_MOVE)
    {
        /* 2. Active downward dive: test landing with ledge grab allowed */
        mpCommonProcFighterCliff(fighter_gobj, rmxEbiDSPBeginLanding);
    }
    else
    {
        /* 3. Startup / stall phase: standard aerial collision without dedicated landing */
        mpCommonProcFighterCliffWaitOrLanding(fighter_gobj);
    }
}
