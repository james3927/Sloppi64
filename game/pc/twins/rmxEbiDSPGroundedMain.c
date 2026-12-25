/* SRD twin of src/remix/callee/rmxEbiDSPGroundedMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 16ee42f6fbdc08a3931d3d2599b7ddc97bd82f3903272ddebe876743c17b913a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): EbiDSP.grounded_main_ (0x8057BAF4), rmxEbiDSPGroundedMain from src/remix/verified/bulk044_ebidsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxEbiDSPBeginLanding from src/remix/verified/ebi_dsp_collision.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxEbiDSPBeginLanding srd_pull_rmxEbiDSPGroundedMain_rmxEbiDSPBeginLanding
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxEbiDSPBeginLanding(GObj *fighter_gobj);
#ifndef RMX_FP_U8
#endif
void rmxEbiDSPGroundedMain(GObj *fighter_gobj)
{
    ftAnimEndCheckSetStatus(fighter_gobj, rmxEbiDSPBeginLanding);
}

// ---- pulled in: rmxEbiDSPBeginLanding from src/remix/verified/ebi_dsp_collision.c
#include <ft/ftchar/ftfox/ftfoxfunctions.h>
#include <mp/mptypes.h>
#include <sys/utils.h>
#include <math.h>
#include "rmx.h"
#define EBI_ACTION_DSP_LANDING                  241
void rmxEbiDSPBeginLanding(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Transition action to DSPLanding */
    ftMainSetStatus(fighter_gobj, EBI_ACTION_DSP_LANDING, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);

    /* 2. Switch kinetics to grounded */
    mpCommonSetFighterGround(fp);
}
