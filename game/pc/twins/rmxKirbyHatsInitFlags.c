/* SRD twin of src/remix/m6/rmxKirbyHatsInitFlags.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: b11cbfb124268591e29947255a857eae9b12ba8f6c7671912369f5b365957a38
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit: the KirbyHats part of Size.initialize_base_multiplier_table_ (0x8050522C,
// instructions 0x80505244-0x805052AC). Inputs: the fighter ($v1) for its port, and the word at 0x20($t2) (the create
// descriptor's copy kind; 0x1C = Character.id.NONE, the magic hat). KirbyHats.spawn_with_hat 0x29 is the debug
// menu's '???' entry (CharacterSelectDebugMenu.KirbyHat.MAX_VALUE - 1). BSR seam: ftRemixKirbyPowerInitFighter
// (fp, desc->copy_kind), which does more than this part; the PC binding is not made yet. N64: gated with the shim.
#include <ft/fighter.h>
#include "rmx.h"

extern s32 rmxKirbyHatsSpawnWithHat[];       // KirbyHats.spawn_with_hat
extern s32 rmxKirbyHatsMagicHatOn[];         // KirbyHats.magic_hat_on
extern s32 rmxKirbyHatsTauntLosesPower[];    // KirbyHats.taunt_loses_power

void rmxKirbyHatsInitFlags(FTStruct *fp, s32 copy_kind)
{
    s32 port = fp->player;
    s32 spawn = rmxKirbyHatsSpawnWithHat[port];
    s32 on = FALSE;

    if (copy_kind == 0x1C)
    {
        on = TRUE;
    }
    if (spawn == 0x29)
    {
        on = TRUE;
    }
    rmxKirbyHatsMagicHatOn[port] = on;
    rmxKirbyHatsTauntLosesPower[port] = (spawn == 0) ? TRUE : FALSE;
}
