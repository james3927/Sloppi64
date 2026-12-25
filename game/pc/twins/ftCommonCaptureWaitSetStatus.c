/* SRD twin of src/remix/hook-parents/ftCommonCaptureWaitSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 109a2199ce83bed3dcd5e501956ef2506a98419c6e9f5abdd1dc3e6ba88fba75
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonCaptureWaitSetStatus -> BSR's ftCommonCaptureWaitSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonCaptureWaitSetStatus
#include <ft/fighter.h>
#include "rmx.h"

void rmxHP_ftCommonCaptureWaitSetStatus(GObj *fighter_gobj)
{
    FTStruct *this_fp = ftGetStruct(fighter_gobj);
    FTStruct *capture_fp = ftGetStruct(this_fp->capture_gobj);

    ftMainSetStatus(fighter_gobj, nFTCommonStatusCaptureWait, 0.0F, 1.0F, (FTSTATUS_PRESERVE_TEXTUREPART | FTSTATUS_PRESERVE_MODELPART));

    if ((capture_fp->fkind == nFTKindYoshi) || (capture_fp->fkind == nFTKindNYoshi) || (capture_fp->fkind == 0x31))
    {
        this_fp->is_invisible = TRUE;

        ftParamSetHitStatusAll(fighter_gobj, nGMHitStatusIntangible);
    }
    ftParamSetCaptureImmuneMask(this_fp, FTCATCHKIND_MASK_ALL);
}
