/* SRD twin of src/remix/hook-parents/ftCommonCaptureYoshiProcCapture.c (written by make_twin.py).
 * source-sha256-lf: 6564b102b63f49f05d9fbff8e5a74b74d408147afa1f3e00ab4940f85cb5c154
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonCaptureYoshiProcCapture -> BSR's ftCommonCaptureYoshiProcCapture through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonCaptureYoshiProcCapture
#include <ft/fighter.h>
#include <it/item.h>
#include "rmx.h"

void rmxHP_ftCommonCaptureYoshiProcCapture(GObj *fighter_gobj, GObj *capture_gobj)
{
    FTStruct *this_fp = ftGetStruct(fighter_gobj);
    FTStruct *capture_fp;
    s32 action_id;
    FTStruct *grabber_fp;
    s32 grabber_fkind;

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

    mpCommonSetFighterAir(this_fp);

    action_id = 0xB1;
    grabber_fp = ftGetStruct(this_fp->capture_gobj);
    grabber_fkind = grabber_fp->fkind;

    if (grabber_fkind == 0x36)
    {
        action_id = 0xB8;
    }
    else if (grabber_fkind == 0x47)
    {
        action_id = 0xBA;
    }
    else if (grabber_fkind == 0x3F)
    {
        action_id = 0xBA;
    }
    else if (grabber_fkind == 0x30)
    {
        if (*(s32 *)(RMX_AT(grabber_fp, 0xADC, passive_vars.mario.is_expend_tornado)) == 0x3F)
        {
            action_id = 0xBA;
        }
    }
    else if (grabber_fkind == 8)
    {
        if (*(s32 *)(RMX_AT(grabber_fp, 0xADC, passive_vars.mario.is_expend_tornado)) == 0x3F)
        {
            action_id = 0xBA;
        }
    }

    ftMainSetStatus(fighter_gobj, action_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);

    this_fp->status_vars.common.captureyoshi.stage = 0;
    this_fp->status_vars.common.captureyoshi.breakout_wait = 0;

    ftParamSetCaptureImmuneMask(this_fp, FTCATCHKIND_MASK_ALL);
    ftPhysicsStopVelAll(fighter_gobj);
    ftCommonCaptureYoshiProcPhysics(fighter_gobj);
    mpCommonUpdateFighterProjectFloor(fighter_gobj);
}
