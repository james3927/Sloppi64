/* SRD twin of src/remix/hook-parents/ftMainClearGroundElementsAll.c (written by make_twin.py).
 * source-sha256-lf: 079c52c8a4a6935356d4682050fb87cdf8fae273e998395692ca65b8d4c83a73
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainClearGroundElementsAll -> BSR's ftMainClearGroundElementsAll through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftMainClearGroundElementsAll (ovl2, vanilla 0x800E1CF0, ROM 0x05D4F0, 88 bytes).
// Folded Remix 2.0.1 patch (exact 5/5 ROM word-diffs):
//   0x800E1D00  Hazards.many_barrels_fix_._clear_array (src/Hazards.asm:849, 0x8048BCB0, 72 B)
//               + 4 inline patch words (0x800E1D04..10): when gSCManagerBattleState->gkind == 0xC5
//               (BTP_BANJO), clears rmxBarrelArray[0..11] (up to &rmxBarrelArraySize) and zeros
//               rmxBarrelArraySize instead of sFTMainGroundObstacles[0..1] and sFTMainGroundObstaclesNum.
#include <ssb_types.h>
#include <ft/fighter.h>
#include <gr/ground.h>
#include <sc/scene.h>
#include "rmx.h"

extern GRObstacle sFTMainGroundObstacles[2];
extern GRHazard sFTMainGroundHazards[1];
extern s32 sFTMainGroundObstaclesNum;
extern s32 sFTMainGroundHazardsNum;
extern GRObstacle rmxBarrelArray[];
extern s32 rmxBarrelArraySize;

void rmxHP_ftMainClearGroundElementsAll(void)
{
    GRObstacle *obs;
    GRObstacle *obs_end;
    s32 i;

    sFTMainGroundHazardsNum = 0;

    if (gSCManagerBattleState->gkind == 0xC5)
    {
        obs = rmxBarrelArray;
        obs_end = RMX_BARREL_END();
        rmxBarrelArraySize = 0;
    }
    else
    {
        obs = RMX_OBSTACLE_BASE();
        obs_end = RMX_OBSTACLE_END();
        sFTMainGroundObstaclesNum = 0;
    }

    do
    {
        obs->gobj = NULL;
        obs++;
    } while (obs < obs_end);

    for (i = 0; i < ARRAY_COUNT(sFTMainGroundHazards); i++)
    {
        sFTMainGroundHazards[i].gobj = NULL;
    }
}
