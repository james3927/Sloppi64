/* SRD twin of src/remix/m6/rmxCharEnvColorInitOverride.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: 7cad2d9ded0f081ac0cf85aa4a13b6b787d97e7e9622db377f94bd119015d2fd
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit: CharEnvColor.initialize_override_table_ (0x80509060, 108 B), entered
// by jal from ftManagerInitFighter 0x800D7CBC with the fighter in $v1. It sets the fighter's env colour override from
// its CharEnvColor state: NORMAL (0) clears it; on the how-to-play / demo screens (scene id >= 0x3C, except 0x77, the
// bonus 3 / multiman screen) it is cleared too; NONE (2) -> 0xFFFFFF01, DARK (3) -> 0x000000FF, otherwise (cloaked)
// 0xFFFFFF10. The shim replays the fragment for its registers ($t3, $t4 = fp + 0xF8, $t9); this C makes the store.
#ifdef PORT
#include <ft/ftremix/ftremixenvcolor.h>
#endif
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

#ifdef PORT
extern void *srd_home_rmxCharEnvColorOverrideTable(void);
extern void *srd_home_rmxCharEnvColorStateTable(void);
#else
extern s32 rmxCharEnvColorOverrideTable[];   // CharEnvColor.override_table
extern s32 rmxCharEnvColorStateTable[];      // CharEnvColor.state_table (override_table + 0x20)
#endif

void rmxCharEnvColorInitOverride(FTStruct *fp)
{
    s32 port = fp->player;
#ifdef PORT
    const FTRemixEnvColorState *states = srd_home_rmxCharEnvColorStateTable();
    s32 state = (s32)states[port];
#else
    s32 state = rmxCharEnvColorStateTable[port];
#endif
    s32 value;

    if (state == 0)
    {
        value = 0;
    }
    else if ((gSCManagerSceneData.scene_curr != 0x77) && (gSCManagerSceneData.scene_curr >= 0x3C))
    {
        value = 0;
    }
    else if (state == 2)
    {
        value = -0xFF;
    }
    else if (state == 3)
    {
        value = 0xFF;
    }
    else value = -0xF0;

#ifdef PORT
    u32 *overrides = srd_home_rmxCharEnvColorOverrideTable();
    overrides[port] = (u32)value;
#else
    rmxCharEnvColorOverrideTable[port] = value;
#endif
}
