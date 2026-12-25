/* SRD twin of src/remix/hook-parents/ftParamPlayVoice.c (written by make_twin.py).
 * source-sha256-lf: f2c990cf5f930d3210b9a9936a882af3b6ffa59e59256c6d32304383daaed9cf
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamPlayVoice -> BSR's ftParamPlayVoice through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamPlayVoice
#include <ft/fighter.h>
#include <it/item.h>
#include <sc/scene.h>
#include <ft/ftcommondata.h>
#include "rmx.h"

void rmxHP_ftParamPlayVoice(FTStruct *fp, u16 voice_id)
{
    /* Wario.alternate_voice_ (0x805477F8): for Wario's neutral special voice (0x2FB), if L is held
     * and the alternate-voice flag is clear, play the alternate voice (0x300) and set the flag. */
    if ((voice_id == 0x2FB) && ((fp->input.pl.button_hold & 0x20) != 0) && (*(s32 *)(RMX_AT(fp, 0xADC, passive_vars.mario.is_expend_tornado)) == 0))
    {
        voice_id = 0x300;
        *(s32 *)(RMX_AT(fp, 0xADC, passive_vars.mario.is_expend_tornado)) = 1;
    }

    fp->p_voice = func_800269C0_275C0(voice_id);

    fp->voice_id = (fp->p_voice != NULL) ? fp->p_voice->sfx_id : 0;
}
