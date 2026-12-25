/* SRD twin of src/remix/hook-parents/ftCommonAttackDashCheckInterruptCommon.c (written by make_twin.py).
 * source-sha256-lf: d5dfd9ea2388c70da1fd2d9429da0cfb1d3ece99a62706cd76e259ccc9e87683
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonAttackDashCheckInterruptCommon -> BSR's ftCommonAttackDashCheckInterruptCommon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <ft/fighter.h>
#include <it/item.h>
#include "rmx.h"

extern s32 rmxDpadControlsTable[];

sb32 rmxHP_ftCommonAttackDashCheckInterruptCommon(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    s32 mode;

    if (fp->input.pl.button_tap & fp->input.button_mask_a)
    {
        if (fp->item_gobj != NULL)
        {
            if ((fp->input.pl.button_hold & fp->input.button_mask_z) || (itGetStruct(fp->item_gobj)->type == nITTypeThrow))
            {
                ftCommonItemThrowSetStatus(fighter_gobj, nFTCommonStatusLightThrowDash);
                return TRUE;
            }
            if (itGetStruct(fp->item_gobj)->type == nITTypeSwing)
            {
                ftCommonItemSwingSetStatus(fighter_gobj, nFTItemSwingTypeAttackDash);
                return TRUE;
            }
        }
        if (attr->is_have_attackdash)
        {
            /* DpadControl.dash_attack_check_ consumes up + A here. The
             * _up_smash branch returns success without setting a status. */
            if (fp->pkind == nFTPlayerKindMan)
            {
                mode = rmxDpadControlsTable[(s8)fp->player];
                if ((mode != 0) && (mode < 3) && (fp->input.pl.stick_range.y > 0))
                {
                    return TRUE;
                }
            }
            ftCommonAttackDashSetStatus(fighter_gobj);
            return TRUE;
        }
    }
    return FALSE;
}
