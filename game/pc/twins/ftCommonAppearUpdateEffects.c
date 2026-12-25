/* SRD twin of src/remix/hook-parents/ftCommonAppearUpdateEffects.c (written by make_twin.py).
 * source-sha256-lf: f71c3575abff64a71ef4bc802a65aa2c5d7233debc98929f6b8e034f0c10a9d0
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonAppearUpdateEffects -> BSR's ftCommonAppearUpdateEffects through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonAppearUpdateEffects
#include <ft/fighter.h>
#include <gr/ground.h>
#include "rmx.h"

// 0x8013DA14
void rmxHP_ftCommonAppearUpdateEffects(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag1 != 0)
    {
        if ((fp->fkind == nFTKindPikachu) || (fp->fkind == nFTKindPurin) || (fp->fkind == nFTKindNPikachu) || (fp->fkind == nFTKindNPurin)
            || (fp->fkind == 0x2E) || (fp->fkind == 0x2F) || (fp->fkind == 0x2D) || (fp->fkind == 0x32))
        {
            efManagerMBallRaysMakeEffect(&fp->entry_pos);
        }
        fp->motion_vars.flags.flag1 = 0;
    }
    if (fp->motion_vars.flags.flag2 != 0)
    {
        fp->motion_vars.flags.flag2 = 0;

        fp->is_shadow_hide = FALSE;
    }
}
