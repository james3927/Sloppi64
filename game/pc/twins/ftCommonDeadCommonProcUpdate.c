/* SRD twin of src/remix/hook-parents/ftCommonDeadCommonProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: c651756c2c15c67d0c4e689a4afe13e09f30bb288e013f53e1675f9a97c7159a
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonDeadCommonProcUpdate -> BSR's ftCommonDeadCommonProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <ft/fighter.h>
#include "rmx.h"

extern u32 rmxVsModeFlag;

void rmxHP_ftCommonDeadCommonProcUpdate(GObj *fighter_gobj)
{
    FTStruct *fp;
    s32 wait;

    fp = ftGetStruct(fighter_gobj);
    wait = fp->status_vars.common.dead.wait;

    /* King of the Hill disables the camera 45 frames into the respawn delay. */
    if ((rmxVsModeFlag == 3) && (wait == 75))
    {
        RMX_CAMERA_MODE_BIT(fp);
    }
    fp->status_vars.common.dead.wait = wait - 1;

    if (fp->status_vars.common.dead.wait == 0)
    {
        ftCommonDeadCheckRebirth(fighter_gobj);
    }
}
