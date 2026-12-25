/* SRD twin of src/remix/hook-parents/mpCollisionGetMapObjPositionID.c (written by make_twin.py).
 * source-sha256-lf: fca0f0fa513939d791e1dfde0b910f57fb3fac47158694e58fcd9e665c2009ea
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_mpCollisionGetMapObjPositionID -> BSR's mpCollisionGetMapObjPositionID through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: mpCollisionGetMapObjPositionID (vanilla 0x800FC894, ovl2, ROM 0x078094, 88 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/mp/mpcollision.c, with the one Remix 2.0.1 patch folded in
// (the only OS.patch_start site in [0x800FC894, 0x800FC8EC) in analysis/hooks.csv):
//
//   0x800FC8B0  Spawn.load_respawn_point_  (src/Spawn.asm:18, j 0x8049348C, 180 bytes, back to 0x800FC8B8)
//       Stage id = lbu 1(*0x800A50E8) (gSCManagerBattleState->gkind), for every mapobj_kind:
//         9 (DREAM_LAND_BETA_1) or 0xA (DREAM_LAND_BETA_2): pos = (0.0, 2526.0 0x451DE000, 0.0), return;
//         0x98 (SECTOR_Z_REMIX): pos = (6580.0 0x45CDA000, 3150.0 0x4544E000, 0.0), return;
//         otherwise the two displaced words (lh t8, 2(t7); mtc1 zero, f16) and back into vanilla.
//
// Vanilla is a leaf with no stack frame, as is this. The fragment's own scratch stores (at/t0 at sp-0xC, sp-8)
// are not reproduced.
// Rule 2 scan of 0x02C00000..+4 MB: jal 0x800FC894 (entry) at 0x8048BE54, and the fragment's j-back 0x804934E0.
#include <ft/fighter.h>
#include <gr/ground.h>
#include <mp/map.h>
#include <sc/scene.h>
#include "rmx.h"

#define RMX_GKIND_DREAM_LAND_BETA_1 0x09        // Stages.id.DREAM_LAND_BETA_1
#define RMX_GKIND_DREAM_LAND_BETA_2 0x0A        // Stages.id.DREAM_LAND_BETA_2
#define RMX_GKIND_SECTOR_Z_REMIX    0x98        // Stages.id.SECTOR_Z_REMIX

void rmxHP_mpCollisionGetMapObjPositionID(s32 mapobj_kind, Vec3f *pos)
{
    u8 gkind = RMX_IX(gSCManagerBattleState, 1, gkind, 0);

    // Spawn.load_respawn_point_
    if ((gkind == RMX_GKIND_DREAM_LAND_BETA_1) || (gkind == RMX_GKIND_DREAM_LAND_BETA_2))
    {
        pos->x = 0.0F;
        pos->y = 2526.0F;
        pos->z = 0.0F;
        return;
    }
    if (gkind == RMX_GKIND_SECTOR_Z_REMIX)
    {
        pos->x = 6580.0F;
        pos->y = 3150.0F;
        pos->z = 0.0F;
        return;
    }
    pos->x = gMPCollisionMapObjs->mapobjs[mapobj_kind].pos.x;
    pos->y = gMPCollisionMapObjs->mapobjs[mapobj_kind].pos.y;
    pos->z = 0.0F;
}
