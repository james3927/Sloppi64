/* SRD twin of src/remix/hook-parents/ftCommonThrownSetStatusImmediate.c (written by make_twin.py).
 * source-sha256-lf: 9c44f791a4561fa1e86d35305bf261992df0408866b92f4798cd7246d9f70395
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonThrownSetStatusImmediate -> BSR's ftCommonThrownSetStatusImmediate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonThrownSetStatusImmediate
#include <ft/fighter.h>
#include "rmx.h"

void rmxHP_ftCommonThrownSetStatusImmediate(GObj *fighter_gobj, s32 status_id)
{
    FTStruct *this_fp = ftGetStruct(fighter_gobj);
    FTStruct *capture_fp = ftGetStruct(this_fp->capture_gobj);

    this_fp->ga = nMPKineticsAir;
    this_fp->jumps_used = 1;

    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);

    if ((capture_fp->fkind == nFTKindYoshi) || (capture_fp->fkind == nFTKindNYoshi) ||
        (capture_fp->fkind == 0x36) || (capture_fp->fkind == 0x31))
    {
        this_fp->is_invisible = TRUE;

        ftParamSetHitStatusAll(fighter_gobj, nGMHitStatusIntangible);
    }
    ftParamSetCaptureImmuneMask(this_fp, FTCATCHKIND_MASK_ALL);

    if 
    (
        (capture_fp->fkind == nFTKindMario)   ||
        (capture_fp->fkind == nFTKindMMario)  ||
        (capture_fp->fkind == nFTKindLuigi)   ||
        (capture_fp->fkind == nFTKindNMario)  ||
        (capture_fp->fkind == nFTKindNLuigi)
    )
    {
        if (capture_fp->status_id == nFTCommonStatusThrowB)
        {
            ftParamMakeRumble(this_fp, 7, 0);
        }
    }
}
