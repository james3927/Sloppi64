/* SRD twin of src/remix/hook-parents/ftCommonCapturePulledProcCapture.c (written by make_twin.py).
 * source-sha256-lf: f991863e40c8a9ab7d0267ea0015cac73ee6b638ef66c318952ed70e986947d4
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonCapturePulledProcCapture -> BSR's ftCommonCapturePulledProcCapture through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonCapturePulledProcCapture
#include <ft/fighter.h>
#include <it/item.h>
#include "rmx.h"

void rmxHP_ftCommonCapturePulledProcCapture(GObj *fighter_gobj, GObj *capture_gobj)
{
    FTStruct *this_fp = ftGetStruct(fighter_gobj);
    FTStruct *capture_fp;

    ftParamStopVoiceRunProcDamage(fighter_gobj);

    if ((this_fp->item_gobj != NULL) && (itGetStruct(this_fp->item_gobj)->weight == nITWeightHeavy))
    {
        ftSetupDropItem(this_fp);
    }
    if (this_fp->catch_gobj != NULL)
    {
        ftCommonThrownSetStatusDamageRelease(this_fp->catch_gobj);

        this_fp->catch_gobj = NULL;
    }
    else if (this_fp->capture_gobj != NULL)
    {
        ftCommonThrownDecideFighterLoseGrip(this_fp->capture_gobj, fighter_gobj);
    }
    this_fp->is_catch_or_capture = FALSE;

    this_fp->capture_gobj = capture_gobj;

    capture_fp = ftGetStruct(capture_gobj);

    this_fp->lr = -capture_fp->lr;

    {
        s32 custom_action = RMX_CAPTURE_ACTION(capture_fp->fkind);
        s32 status = (custom_action != 0) ? custom_action : nFTCommonStatusCapturePulled;

        ftMainSetStatus(fighter_gobj, status, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
        ftMainPlayAnimEventsAll(fighter_gobj);

        this_fp->status_vars.common.capture.is_goto_pulled_wait = FALSE;

        ftParamSetCaptureImmuneMask(this_fp, FTCATCHKIND_MASK_ALL);
        ftParamMakeRumble(this_fp, 9, 0);
        ftPhysicsStopVelAll(fighter_gobj);

        if (custom_action != 0)
        {
            ftCommonThrownProcPhysics(fighter_gobj);
        }
        else
        {
            ftCommonCapturePulledProcPhysics(fighter_gobj);
        }
        ftCommonCapturePulledProcMap(fighter_gobj);
    }
}
