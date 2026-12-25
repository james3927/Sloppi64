/* SRD twin of src/remix/hook-parents/ftCommonThrowProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: c8fca1b3b7f784f8978a61507c02cbb310af2ec8d2dbbb4d2fb57a0fb328333d
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonThrowProcUpdate -> BSR's ftCommonThrowProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonThrowProcUpdate
// Folds DKShared.cargo_hold_fix_2: the forward-throw cargo hold (Shouldered + ThrowFWait) also applies to Remix
// fighter ids 0x2C, 0x3F and 0x54, besides vanilla Donkey, NDonkey and GDonkey.
#include <ft/fighter.h>
#include "rmx.h"

void rmxHP_ftCommonThrowProcUpdate(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag1 != 0)
    {
        fp->motion_vars.flags.flag1 = 0;

        fp->lr = -fp->lr;

        fp->physics.vel_ground.x = -fp->physics.vel_ground.x;
    }
    if (fp->motion_vars.flags.flag2 != 0)
    {
        ftCommonThrownProcPhysics(fp->catch_gobj);
        ftCommonThrownReleaseThrownUpdateStats(fp->catch_gobj, (fp->motion_vars.flags.flag2 == 1) ? -fp->lr : fp->lr, (fp->status_id == nFTCommonStatusThrowB) ? 1 : 0, TRUE);

        fp->motion_vars.flags.flag2 = 0;

        fp->catch_gobj = NULL;

        ftParamSetCaptureImmuneMask(fp, FTCATCHKIND_MASK_NONE);
    }
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        if ((fp->fkind == nFTKindDonkey) || (fp->fkind == nFTKindNDonkey) || (fp->fkind == nFTKindGDonkey) || (fp->fkind == 0x2C) || (fp->fkind == 0x3F) || (fp->fkind == 0x54))
        {
            if (fp->status_id == nFTCommonStatusThrowF)
            {
                ftCommonCaptureShoulderedSetStatus(fp->catch_gobj);
                ftDonkeyThrowFWaitSetStatus(fighter_gobj);

                return;
            }
        }
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}
