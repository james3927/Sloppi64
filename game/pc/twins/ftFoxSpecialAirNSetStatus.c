/* SRD twin of src/remix/hook-parents/ftFoxSpecialAirNSetStatus.c (written by make_twin.py).
 * source-sha256-lf: c67084d5a5fea49b4c23934955cced0c6fed985ec59c2be8c475c1a53904b189
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftFoxSpecialAirNSetStatus -> BSR's ftFoxSpecialAirNSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftFoxSpecialAirNSetStatus
#include <ft/fighter.h>
#include <wp/weapon.h>
#include "rmx.h"

void rmxHP_ftFoxSpecialAirNSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp;

    ftMainSetStatus(fighter_gobj, nFTFoxStatusSpecialAirN, 0.0F, 1.0F, FTSTATUS_PRESERVE_FASTFALL);
    ftMainPlayAnimEventsAll(fighter_gobj);

    /* Phantasm.set_variables_ replaces the call to ftFoxSpecialNInitStatusVars: flag0 and flag1
     * cleared as before, plus flag2 (+0x184) = 1 (INITIAL_SETUP). */
    fp = ftGetStruct(fighter_gobj);

    fp->motion_vars.flags.flag0 = 0;
    fp->motion_vars.flags.flag1 = 0;
    fp->motion_vars.flags.flag2 = 1;
}
