/* SRD twin of src/remix/hook-parents/ftFoxSpecialHiInitStatusVars.c (written by make_twin.py).
 * source-sha256-lf: 27d5ff09a59b20b18aa64d8a80cb1562d77640e03db500d11f905b05036fb1ac
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftFoxSpecialHiInitStatusVars -> BSR's ftFoxSpecialHiInitStatusVars through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftFoxSpecialHiInitStatusVars
#include <ft/fighter.h>
#include "rmx.h"

void rmxHP_ftFoxSpecialHiInitStatusVars(FTStruct *fp)
{
    if (fp->fkind == 0x43)
    {
        fp->status_vars.fox.specialhi.anim_frames = 0x40;
    }
    else
    {
        fp->status_vars.fox.specialhi.anim_frames = FTFOX_FIREFOX_TRAVEL_TIME;
    }
    fp->status_vars.fox.specialhi.decelerate_wait = 0;
    fp->status_vars.fox.specialhi.pass_timer = 0;
}
