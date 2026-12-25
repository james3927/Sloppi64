/* SRD twin of src/remix/hook-parents/ftKirbySpecialLwSetDamageResist.c (written by make_twin.py).
 * source-sha256-lf: 5361ddb8e51b4e15e72fc53e0d92dbf63cb0a4e3a7638c59b83fa2da27d56b33
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftKirbySpecialLwSetDamageResist -> BSR's ftKirbySpecialLwSetDamageResist through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftKirbySpecialLwSetDamageResist (vanilla 0x8016141C, ovl3, ROM 0x0DBE5C, 76 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftchar/ftkirby/ftkirbyspeciallw.c, with the one Remix 2.0.1 patch folded in:
//
//   0x80161424  JigglypuffKirbyShared.kirby_rock  (src/jigglypuffkirbyshared.asm:750, fragment 0x8053D648, 28 bytes)
//       Replaces `lw v0, 0x84(a0)` / `addiu t9, zero, 0x26`. Reads fkind (`lw t7, 8(v0)`); for J Kirby
//       (`ori t0, zero, 0x30`) Stone's HP (damage_resist) is 0x32 instead of 0x26. j back to 0x8016142C.
//
// The fragment sets t0, t7 and t9; the parent overwrites t0 and t7 after the j-back before reading them. It reads
// only v0, loaded in the site's delay slot. The only Remix j/jal into the parent's interior is the fragment's j-back.
#include <ft/fighter.h>
#include <ft/ftchar/ftkirby/ftkirby.h>
#include "rmx.h"

#define RMX_FTKIND_JKIRBY 0x30
#define RMX_JKIRBY_STONE_HEALTH_MAX 0x32

void rmxHP_ftKirbySpecialLwSetDamageResist(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    fp->is_damage_resist = TRUE;
    fp->damage_resist = (fp->fkind == RMX_FTKIND_JKIRBY) ? RMX_JKIRBY_STONE_HEALTH_MAX : FTKIRBY_STONE_HEALTH_MAX;  // kirby_rock

    fp->status_vars.kirby.speciallw.duration = FTKIRBY_STONE_DURATION_MAX;
    fp->status_vars.kirby.speciallw.colanim_id = nGMColAnimFighterKirbySpeciaLwHigh;

    ftParamCheckSetFighterColAnimID(fighter_gobj, nGMColAnimFighterKirbySpeciaLwHigh, 0);
}
