/* SRD twin of src/remix/hook-parents/ftCommonCatchWaitSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 83efcfb0ecab24aa8ca03d33d4787e8b9d362ade5cc7da29cea02a39eaea2964
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonCatchWaitSetStatus -> BSR's ftCommonCatchWaitSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonCatchWaitSetStatus
#include <ft/fighter.h>
#include "rmx.h"

// Folds LinkShared.grab_shield_fix_ (model parts 21/19 for Link, NLink and Remix 0x1F, 0x5B, 0x23, 0x27) and
// YoshiShared.yoshi_grab_fix_1 (model part 7 = 1 for Yoshi, NYoshi and J Yoshi 0x31).
void rmxHP_ftCommonCatchWaitSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftMainSetStatus(fighter_gobj, nFTCommonStatusCatchWait, 0.0F, 1.0F, FTSTATUS_PRESERVE_SLOPECONTOUR);

    fp->status_vars.common.catchwait.throw_wait = FTCOMMON_CATCH_THROW_WAIT;

    ftParamSetCaptureImmuneMask(fp, FTCATCHKIND_MASK_ALL);

    if ((fp->fkind == nFTKindLink) || (fp->fkind == nFTKindNLink) || (fp->fkind == 0x1F) || (fp->fkind == 0x5B) || (fp->fkind == 0x23) || (fp->fkind == 0x27))
    {
        ftParamSetModelPartID(fighter_gobj, 21, 0);
        ftParamSetModelPartID(fighter_gobj, 19, -1);
    }
    else if ((fp->fkind == nFTKindYoshi) || (fp->fkind == nFTKindNYoshi) || (fp->fkind == 0x31))
    {
        ftParamSetModelPartID(fighter_gobj, 7, 1);
    }
}
