/* SRD twin of src/remix/hook-parents/ftFoxSpecialHiHoldSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 5d6825c1fb72f780a6f1edb6f00023b7573b0ef2cb03ee138d1387185b75c700
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftFoxSpecialHiHoldSetStatus -> BSR's ftFoxSpecialHiHoldSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftFoxSpecialHiHoldSetStatus
#include <ft/fighter.h>
#include "rmx.h"

void rmxHP_ftFoxSpecialHiHoldSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp;

    ftMainSetStatus(fighter_gobj, nFTFoxStatusSpecialHiHold, 0.0F, 1.0F, FTSTATUS_PRESERVE_COLANIM);
    ftMainPlayAnimEventsAll(fighter_gobj);

    /* Falco.up_special_delay_ (0x80540804) replaces the call to ftFoxSpecialHiHoldInitStatusVars: launch delay by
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
