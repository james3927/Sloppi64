/* SRD twin of src/remix/hook-parents/ftCommonGuardPassCheckInterruptGuard.c (written by make_twin.py).
 * source-sha256-lf: 491dc0f8731bc80cda753cee1448a2135da3fe81d48239a4abba6c1167a04978
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonGuardPassCheckInterruptGuard -> BSR's ftCommonGuardPassCheckInterruptGuard through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <ft/fighter.h>
#include "rmx.h"

extern u32 rmxToggleEntrySpotDodge[];
extern u32 rmxSpotDodgeMoveset[];

sb32 rmxHP_ftCommonGuardPassCheckInterruptGuard(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s8 stick_y;

    /* SpotDodge.check_input replaces the call to the normal pass test. */
    if (rmxToggleEntrySpotDodge[1] == 0)
    {
        if (ftCommonPassCheckInputSuccess(fp) == FALSE)
        {
            return FALSE;
        }
    }
    else
    {
        stick_y = fp->input.pl.stick_range.y;
        if ((stick_y >= -32) || (fp->tap_stick_y >= 4))
        {
            return FALSE;
        }
        /* A soft platform still permits a shield drop from -52 to -33. */
        if (!(fp->coll_data.floor_flags & MAP_VERTEX_COLL_PASS) || (stick_y < -52))
        {
            if (!(fp->input.pl.button_hold & fp->input.button_mask_z))
            {
                return FALSE;
            }
            ftMainSetStatus(fp->fighter_gobj, nFTCommonStatusDamageHi2, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
            /* The sole caller just ran ftCommonGuardKneeBendCheckInterruptGuard
             * with this fighter. Its matching frame left fp at sp + 0x1C,
             * the slot that the enabled hook reloads after the status change. */
            fp->motion_scripts[0][0].p_script = rmxSpotDodgeMoveset;
            fp->motion_scripts[1][0].p_script = rmxSpotDodgeMoveset;
            fp->proc_interrupt = NULL;
            fp->proc_map = mpCommonSetFighterFallOnEdgeBreak;
            return TRUE;
        }
    }
    if (fp->input.pl.button_hold & fp->input.button_mask_z)
    {
        ftCommonGuardPassSetStatus(fighter_gobj);
        return TRUE;
    }
    return FALSE;
}
