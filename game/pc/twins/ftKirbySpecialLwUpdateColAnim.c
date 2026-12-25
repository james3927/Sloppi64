/* SRD twin of src/remix/hook-parents/ftKirbySpecialLwUpdateColAnim.c (written by make_twin.py).
 * source-sha256-lf: 36cbbbd84799bbccdc889d0f8fb886eaa7f87dd173076db98ebc946062792e5a
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftKirbySpecialLwUpdateColAnim -> BSR's ftKirbySpecialLwUpdateColAnim through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftKirbySpecialLwUpdateColAnim (vanilla 0x80161368, ovl3, ROM 0x0DBDA8, 180 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftchar/ftkirby/ftkirbyspeciallw.c, with the one Remix 2.0.1 patch folded in:
//
//   0x80161374  JigglypuffKirbyShared.kirby_rock_2  (src/jigglypuffkirbyshared.asm:771, fragment 0x8053D664, 28 bytes)
//       Replaces `lw v1, 0x30(v0)` / `slti at, v1, 0x16`. Reads fkind (`lw at, 8(v0)`); for J Kirby
//       (`addiu at, at, -0x30`) the upper Stone HP threshold is 0x19 instead of 0x16. j back to 0x8016137C.
//       The lower threshold (0xA) is unchanged. `!(fkind - 0x30)` is spelt that way so IDO emits the fragment's
//       `addiu -0x30` and the static check matches it.
//
// The fragment uses only v0 (this function's fp), v1 and at. The only Remix j/jal into the parent's interior is the
// fragment's j-back.
#include <ft/fighter.h>
#include <ft/ftchar/ftkirby/ftkirby.h>
#include "rmx.h"

#define RMX_FTKIND_JKIRBY 0x30
#define RMX_JKIRBY_STONE_HEALTH_MID 0x19

void rmxHP_ftKirbySpecialLwUpdateColAnim(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->damage_resist < ((!(fp->fkind - RMX_FTKIND_JKIRBY)) ? RMX_JKIRBY_STONE_HEALTH_MID : FTKIRBY_STONE_HEALTH_MID))  // kirby_rock_2
    {
        if (fp->damage_resist < FTKIRBY_STONE_HEALTH_LOW)
        {
            if (fp->status_vars.kirby.speciallw.colanim_id != nGMColAnimFighterKirbySpeciaLwLow)
            {
                ftParamCheckSetFighterColAnimID(fighter_gobj, nGMColAnimFighterKirbySpeciaLwLow, 0);
                fp->status_vars.kirby.speciallw.colanim_id = nGMColAnimFighterKirbySpeciaLwLow;
            }
        }
        else if (fp->status_vars.kirby.speciallw.colanim_id != nGMColAnimFighterKirbySpeciaLwMid)
        {
            ftParamCheckSetFighterColAnimID(fighter_gobj, nGMColAnimFighterKirbySpeciaLwMid, 0);
            fp->status_vars.kirby.speciallw.colanim_id = nGMColAnimFighterKirbySpeciaLwMid;
        }
    }
    else if (fp->status_vars.kirby.speciallw.colanim_id != nGMColAnimFighterKirbySpeciaLwHigh)
    {
        ftParamCheckSetFighterColAnimID(fighter_gobj, nGMColAnimFighterKirbySpeciaLwHigh, 0);
        fp->status_vars.kirby.speciallw.colanim_id = nGMColAnimFighterKirbySpeciaLwHigh;
    }
}
