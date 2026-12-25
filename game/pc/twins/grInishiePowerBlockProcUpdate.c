/* SRD twin of src/remix/hook-parents/grInishiePowerBlockProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: 8974767a8cb1cf403dfd74feab3a88aec561f9879e3d9c538d73a6aeedddaf92
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_grInishiePowerBlockProcUpdate -> BSR's grInishiePowerBlockProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: grInishiePowerBlockProcUpdate (0x80109968). Folds Hazards.mushroom_kingdom_pow_ (site 0x801099AC, fragment 0x8048B29C).
#include <gr/ground.h>
#include <ft/fighter.h>
#include <it/item.h>
#include <sc/scene.h>
#include <reloc_data.h>
#include "rmx.h"

enum grInishiePowerBlockStatus
{
    nGRInishiePowerBlockStatusWait,
    nGRInishiePowerBlockStatusMake,
    nGRInishiePowerBlockStatusSleep,
    nGRInishiePowerBlockStatusDamage
};

extern void grInishiePowerBlockUpdateWait(void);
extern void grInishiePowerBlockUpdateMake(void);
extern void grInishiePowerBlockUpdateDamage(void);

extern u32 rmxToggleEntryHazardMode[];  // Toggles.entry_hazard_mode; [1] = value

// 0x80109968
void rmxHP_grInishiePowerBlockProcUpdate(GObj *ground_gobj)
{
    u8 scene;

    switch (gGRCommonStruct.inishie.pblock_status)
    {
    case nGRInishiePowerBlockStatusWait:
        grInishiePowerBlockUpdateWait();
        break;

    case nGRInishiePowerBlockStatusMake:
        scene = gSCManagerSceneData.scene_curr;

        if (((scene != 0x16) && (scene != 0x36)) || !(rmxToggleEntryHazardMode[1] & 1))
        {
            grInishiePowerBlockUpdateMake();
        }
        break;

    case nGRInishiePowerBlockStatusDamage:
        grInishiePowerBlockUpdateDamage();
        break;
    }
}
