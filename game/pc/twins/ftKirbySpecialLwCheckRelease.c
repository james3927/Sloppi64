/* SRD twin of src/remix/hook-parents/ftKirbySpecialLwCheckRelease.c (written by make_twin.py).
 * source-sha256-lf: 3df11b03d1926590c014a27f7967a97b67561db0ba4b0cc064c5e88fd13afc24
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftKirbySpecialLwCheckRelease -> BSR's ftKirbySpecialLwCheckRelease through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftKirbySpecialLwCheckRelease (vanilla 0x801614B4, ovl3, ROM 0x0DBEF4, 124 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftchar/ftkirby/ftkirbyspeciallw.c, with the one Remix 2.0.1 patch folded in:
//
//   0x801614E4  JigglypuffKirbyShared.kirby_rock_3  (src/jigglypuffkirbyshared.asm:792, fragment 0x8053D680, 28 bytes)
//       Replaces `lh a0, 0xB18(v1)` / `slti at, a0, 0x8E`. Reads fkind (`lw at, 8(v1)`); for J Kirby
//       (`addiu at, at, -0x30`) the duration bound for releasing Stone is 0x92 instead of 0x8E. j back to 0x801614EC.
//       `!(fkind - 0x30)` is spelt that way so IDO emits the fragment's `addiu -0x30` and the static check matches it.
//
// The fragment uses only v1 (this function's fp), a0 (the duration it loads) and at. The only Remix j/jal into the
// parent's interior is the fragment's j-back.
#include <ft/fighter.h>
#include <ft/ftchar/ftkirby/ftkirby.h>
#include "rmx.h"

#define RMX_FTKIND_JKIRBY 0x30
#define RMX_JKIRBY_STONE_RELEASE_BOUND 0x92

sb32 rmxHP_ftKirbySpecialLwCheckRelease(GObj *fighter_gobj, sb32 is_allow_release)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (is_allow_release == TRUE)
    {
        if (fp->input.pl.button_tap & fp->input.button_mask_b)
        {
            return TRUE;
        }
    }
    else if ((fp->status_vars.kirby.speciallw.duration < ((!(fp->fkind - RMX_FTKIND_JKIRBY)) ? RMX_JKIRBY_STONE_RELEASE_BOUND : (FTKIRBY_STONE_DURATION_MAX - FTKIRBY_STONE_DURATION_MIN))) && (fp->input.pl.button_tap & fp->input.button_mask_b))  // kirby_rock_3
    {
        return TRUE;
    }
    if (fp->status_vars.kirby.speciallw.duration > 0)
    {
        fp->status_vars.kirby.speciallw.duration--;

        return FALSE;
    }
    else return TRUE;
}
