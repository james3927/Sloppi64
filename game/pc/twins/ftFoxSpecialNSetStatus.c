/* SRD twin of src/remix/hook-parents/ftFoxSpecialNSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 074324427106368bc425688e868b9419eb2130d590bcbdc656c673e1b3ce74a5
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftFoxSpecialNSetStatus -> BSR's ftFoxSpecialNSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftFoxSpecialNSetStatus
#include <ft/fighter.h>
#include <wp/weapon.h>
#include "rmx.h"

void rmxHP_ftFoxSpecialNSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp;

    ftMainSetStatus(fighter_gobj, nFTFoxStatusSpecialN, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);

    /* Phantasm.set_variables_ (0x8053F680) replaces the call to ftFoxSpecialNInitStatusVars: flag0 and flag1
     * cleared as before, plus +0x184 = 1 (INITIAL_SETUP). */
    fp = ftGetStruct(fighter_gobj);

    fp->motion_vars.flags.flag0 = 0;
    fp->motion_vars.flags.flag1 = 0;
    fp->motion_vars.flags.flag2 = 1;
}
