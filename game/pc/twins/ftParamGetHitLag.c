/* SRD twin of src/remix/hook-parents/ftParamGetHitLag.c (written by make_twin.py).
 * source-sha256-lf: 7b3ea2de6693197addcc7fd8b7f9426ac440b12b616df1781dae78b4c11828e9
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamGetHitLag -> BSR's ftParamGetHitLag through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamGetHitLag (0x800EA1C0). Folds Japan.hitlag_ (site 0x800EA1D0, fragment 0x804E7B6C).
#include <ft/fighter.h>
#include <it/item.h>
#include <sc/scene.h>
#include <ft/ftcommondata.h>
#include "rmx.h"

extern s32 rmxToggleHitlag;         // 0x80462428, the toggle value
extern s32 rmxToggleEntryHitlag[];  // Toggles.entry_hitlag; [1] = value

// 0x800EA1C0
s32 rmxHP_ftParamGetHitLag(s32 damage, s32 status_id, f32 hitlag_mul)
{
    s32 hitlag_tics;
    f32 mul;
    f32 add;
    u8 game_type;
    s32 toggle;

    // Japan.hitlag_: outside 1P (game types 2 and 5) the hitlag toggle picks the formula
    mul = (1.0F / 3.0F);
    add = 5.0F;
    game_type = gSCManagerBattleState->game_type;

    if ((game_type != 2) && (game_type != 5) && (rmxToggleHitlag != 0))
    {
        toggle = rmxToggleEntryHitlag[1];

        if (toggle == 1)
        {
            add = 4.0F;
        }
        else if (toggle == 2)
        {
            add = 3.0F;
        }
        else if (toggle == 3)
        {
            mul = 0.65234375F;
            add = 6.0F;
        }
        else
        {
            mul = 0.0F;
            add = 0.0F;
        }
    }
    hitlag_tics = (s32) ( (damage * mul) + add ) * hitlag_mul;


    if ((status_id == nFTCommonStatusSquat) || (status_id == nFTCommonStatusSquatWait))
    {
        hitlag_tics *= (2.0F / 3.0F);
    }
    return hitlag_tics;
}
