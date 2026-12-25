/* SRD twin of src/remix/hook-parents/ftNessSpecialHiInitStatusVars.c (written by make_twin.py).
 * source-sha256-lf: 235d4e00ae899d78583d36766c187ee5f599906f25f8e60930d92a6c95a3a93e
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftNessSpecialHiInitStatusVars -> BSR's ftNessSpecialHiInitStatusVars through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftNessSpecialHiInitStatusVars
#include <ft/fighter.h>
#include <wp/weapon.h>
#include "rmx.h"

void rmxHP_ftNessSpecialHiInitStatusVars(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    fp->status_vars.ness.specialhi.pkjibaku_delay = FTNESS_PKJIBAKU_DELAY;
    if (fp->fkind == 0x25)
    {
        fp->status_vars.ness.specialhi.pkthunder_end_delay = 0x14;
    }
    else
    {
        fp->status_vars.ness.specialhi.pkthunder_end_delay = FTNESS_PKTHUNDER_END_DELAY;
    }
    fp->status_vars.ness.specialhi.pkthunder_gravity_delay = FTNESS_PKTHUNDER_GRAVITY_DELAY;
    fp->passive_vars.ness.is_thunder_destroy = FALSE;
    fp->passive_vars.ness.pkthunder_trail_id = 0;
}
