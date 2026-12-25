/* SRD twin of src/remix/hook-parents/ftCommonKneeBendProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: 5dabfa84f2970648f09b5bea0e8f9a2b905c29bcb895607e86527187e5ed1be3
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonKneeBendProcUpdate -> BSR's ftCommonKneeBendProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonKneeBendProcUpdate
#include <ft/fighter.h>
#include "rmx.h"

void rmxHP_ftCommonKneeBendProcUpdate(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;

    fp->status_vars.common.kneebend.anim_frame += DObjGetStruct(fighter_gobj)->anim_speed;

    if
    (
        (fp->status_vars.common.kneebend.input_source == FTCOMMON_KNEEBEND_INPUT_TYPE_BUTTON)&&
        (fp->status_vars.common.kneebend.anim_frame <= FTCOMMON_KNEEBEND_SHORTHOP_FRAMES)    &&
        (fp->input.pl.button_release & (R_CBUTTONS | L_CBUTTONS | D_CBUTTONS | U_CBUTTONS))
    )
    {
        fp->status_vars.common.kneebend.is_shorthop = TRUE;
    }
    {
        RMX_LH(f32, rmxSizeMultiplierTable, 0x80504F54);
        f32 multiplier = rmxSizeMultiplierTable[fp->player];
        f32 length = attr->kneebend_anim_length;
        if (multiplier > 1.0F)
        {
            length += 1.0F;
        }
        if (length <= fp->status_vars.common.kneebend.anim_frame)
        {
            ftCommonJumpSetStatus(fighter_gobj);
        }
    }
}
