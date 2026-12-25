/* SRD twin of src/remix/verified/t128_joypad_check_buttons_all.c (T9-7, Joypad.check_buttons_all_).
 * source-sha256-lf: ee953efe46861826731d7c68f0768adaa4de34eeaaddff5387311d55f8443531
 * four-port exact holds and masked taps or holds including the stage BGM picker. */
/*
 * Verified Remix routine: Joypad.check_buttons_all_ (0x804430b0, 180 B, src/Joypad.asm).
 * Draft: src/remix/bulk-t128/t128_joypad_check_buttons_all.c.
 * Gate: run_gate.sh 2x3000f strict IDENTICAL (d10-peach-b 4 hits 69p, ht8-spawn-team2p 4 hits 69p; d10-wario-nsp 48/48).
 * Mutable globals/statics added: none (0).
 */
#include <ssb_types.h>
#include "rmx.h"

extern s32 rmxJoypadCheckButtons(u32 mask, s32 player, u32 type, s32 match_any);

/* The Remix caller keeps a0-a3 and t0 live across this call. */
s32 t128_joypad_check_buttons_all(u32 mask, s32 match_any, u32 type)
{
    s32 result;
    s32 player;

    result = 0;
    for (player = 0; player < 4; player++)
    {
        result |= rmxJoypadCheckButtons(mask, player, type, match_any);
    }
    return result;
}
