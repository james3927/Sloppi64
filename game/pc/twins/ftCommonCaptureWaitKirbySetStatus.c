/* SRD twin of src/remix/hook-parents/ftCommonCaptureWaitKirbySetStatus.c (written by make_twin.py).
 * source-sha256-lf: 40e56993e9f7541a23760efd99d6d8aadf87647f7f9876088bd14766ebc2019f
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonCaptureWaitKirbySetStatus -> BSR's ftCommonCaptureWaitKirbySetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonCaptureWaitKirbySetStatus
#include <ft/fighter.h>
#include <it/item.h>
#include <reloc_data.h>
#include "rmx.h"

void rmxHP_ftCommonCaptureWaitKirbySetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftMainSetStatus(fighter_gobj, nFTCommonStatusCaptureWaitKirby, 0.0F, 1.0F, (FTSTATUS_PRESERVE_TEXTUREPART | FTSTATUS_PRESERVE_MODELPART));
    ftParamSetCaptureImmuneMask(fp, FTCATCHKIND_MASK_ALL);

    fp->is_invisible = TRUE;

    ftParamSetHitStatusAll(fighter_gobj, nGMHitStatusIntangible);

    {
        FTStruct *absorber_fp = RMX_CAPTURE_OWNER(fp);
        s32 breakout_wait;

        if (RMX_DEDEDE_HAT(absorber_fp) != 0)
        {
            breakout_wait = 0xFA + fp->percent_damage;
        }
        else
        {
            breakout_wait = 0x1F4;
        }

        ftCommonCaptureTrappedInitBreakoutVars(fp, breakout_wait);
    }
}
