/* SRD twin of src/remix/hook-parents/ftFoxSpecialAirHiHoldSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 3dbd27feeb84f6cfdcb88faf95f8fb3e32d1b6ec2ae294aa8af090ea7f5c20d4
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftFoxSpecialAirHiHoldSetStatus -> BSR's ftFoxSpecialAirHiHoldSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftFoxSpecialAirHiHoldSetStatus
#include <ft/fighter.h>
#include "rmx.h"

void rmxHP_ftFoxSpecialAirHiHoldSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp;

    ftMainSetStatus(fighter_gobj, nFTFoxStatusSpecialAirHiHold, 0.0F, 1.0F, FTSTATUS_PRESERVE_COLANIM);
    ftMainPlayAnimEventsAll(fighter_gobj);

    /* Falco.up_special_delay_ replaces the call to ftFoxSpecialHiHoldInitStatusVars: launch delay by
     * fkind, Falco 0x1D -> 0x16, Slippy 0x43 -> 12, Peppy 0x42 -> 16, else FTFOX_FIREFOX_LAUNCH_DELAY (0x23). */
    fp = ftGetStruct(fighter_gobj);

    if (fp->fkind == 0x1D)
    {
        fp->status_vars.fox.specialhi.launch_delay = 0x16;
    }
    else if (fp->fkind == 0x43)
    {
        fp->status_vars.fox.specialhi.launch_delay = 12;
    }
    else if (fp->fkind == 0x42)
    {
        fp->status_vars.fox.specialhi.launch_delay = 16;
    }
    else
    {
        fp->status_vars.fox.specialhi.launch_delay = FTFOX_FIREFOX_LAUNCH_DELAY;
    }
}
