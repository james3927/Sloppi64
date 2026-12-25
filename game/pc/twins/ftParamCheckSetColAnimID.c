/* SRD twin of src/remix/hook-parents/ftParamCheckSetColAnimID.c (written by make_twin.py).
 * source-sha256-lf: e70357362497dd7843af7dc785c721a5d8288a45f69ee650e6f5f1bb890bbd26
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamCheckSetColAnimID -> BSR's ftParamCheckSetColAnimID through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamCheckSetColAnimID (vanilla 0x800E974C, ovl2, ROM 0x064F4C, 200 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftparam.c, with one Remix 2.0.1 patch folded in:
//
//   0x800E9760  GFXRoutine.extend_gfx_routine_table_ (src/GFXRoutine.asm:418, fragment 0x8050A050, 52 bytes), `j`:
//               Replaces `addu t0, v1, t9; addu v0, v1, t6` (index lookups into dGMColScriptsDescs).
//               For either colanim->colanim_id or colanim_id, if (u32)id < 0x56 looks up dGMColScriptsDescs[id],
//               otherwise looks up GFXRoutine.gfx_routine_table_extended[id - 0x56] (table base - 0x2B0 + id * 8).
//
// Live-ins: none (fragment uses v1, t8, t9, a1, t6 set by parent).
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_COLANIM_VANILLA_COUNT 0x56

extern GMColDesc dGMColScriptsDescs[];
extern GMColDesc rmxGfxRoutineTableExtended[];  // GFXRoutine.gfx_routine_table_extended

// 0x800E974C
sb32 rmxHP_ftParamCheckSetColAnimID(GMColAnim *colanim, s32 colanim_id, s32 length)
{
    GMColDesc *curr_desc;
    GMColDesc *new_desc;
    s32 curr_id = colanim->colanim_id;

    // GFXRoutine.extend_gfx_routine_table_ (GFXRoutine.asm:418)
    curr_desc = ((u32)curr_id < RMX_COLANIM_VANILLA_COUNT) ? &dGMColScriptsDescs[curr_id] : &rmxGfxRoutineTableExtended[curr_id - RMX_COLANIM_VANILLA_COUNT];
    new_desc = ((u32)colanim_id < RMX_COLANIM_VANILLA_COUNT) ? &dGMColScriptsDescs[colanim_id] : &rmxGfxRoutineTableExtended[colanim_id - RMX_COLANIM_VANILLA_COUNT];

    if (new_desc->priority >= curr_desc->priority)
    {
        s32 i;

        colanim->colanim_id = colanim_id;
        colanim->length = length;
        colanim->cs[0].p_script = new_desc->p_script;
        colanim->cs[0].color_event_timer = 0;
        colanim->cs[0].script_id = 0;

        for (i = 1; i < ARRAY_COUNT(colanim->cs); i++)
        {
            colanim->cs[i].p_script = NULL;
        }
        colanim->is_use_color1 = colanim->is_use_light = colanim->is_use_color2 = colanim->skeleton_id = 0;

        return TRUE;
    }
    return FALSE;
}
