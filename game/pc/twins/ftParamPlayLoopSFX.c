/* SRD twin of src/remix/hook-parents/ftParamPlayLoopSFX.c (written by make_twin.py).
 * source-sha256-lf: 5ef77694ec2327764fdf2d444422b0dd348a9ac68b28d4db20391c9ae55f46ba
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamPlayLoopSFX -> BSR's ftParamPlayLoopSFX through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamPlayLoopSFX
#include <ft/fighter.h>
#include <it/item.h>
#include <sc/scene.h>
#include <ft/ftcommondata.h>
#include "rmx.h"

void rmxHP_ftParamPlayLoopSFX(FTStruct *fp, u16 sfx_id)
{
    /* Sonic.spin_dash_fgm_patch_ (0x80563878): the spin-dash charge sounds (0x3D8, 0x3DE) stop the stored loop sound
     * and always play the new one (back to the jal at 0x800E81B0); any other sound plays only when none is stored. */
    if ((sfx_id == 0x3D8) || (sfx_id == 0x3DE))
    {
        ftParamStopLoopSFX(fp);
    }
    else if (fp->p_loop_sfx != NULL)
    {
        return;
    }
    fp->p_loop_sfx = func_800269C0_275C0(sfx_id);
    fp->loop_sfx_id = (fp->p_loop_sfx != NULL) ? fp->p_loop_sfx->sfx_id : 0;
}
