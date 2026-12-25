/* SRD twin of src/remix/hook-parents/grPupupuWhispyUpdateStop.c (written by make_twin.py).
 * source-sha256-lf: aa4ae12f0b456b91dde0bc0a43080b20816bb3f221483e5413fd298c1913f89a
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_grPupupuWhispyUpdateStop -> BSR's grPupupuWhispyUpdateStop through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: grPupupuWhispyUpdateStop (gr/grcommon/grpupupu.c, ovl2 vram 0x80105DD8, rom 0x0815D8, 92 bytes).
// Folds Remix 2.0.1 hook:
//   0x80105E10 jal 0x8048D278 Hazards.dreamland_downtime_ (Hyper Whispy sets whispy_wind_wait = 37 outside Title scene)
#include <gr/ground.h>
#include <sc/scene.h>
#include "rmx.h"

extern s32 rmxEntryWhispyMode[];

void rmxHP_grPupupuWhispyUpdateStop(void)
{
    if (gGRCommonStruct.pupupu.map_gobj[1]->anim_frame <= 0.0F)
    {
        s32 rand = syUtilsRandIntRange(GRPUPUPU_WHISPY_WAIT_DURATION_RANDOM);
        s32 wait;

        if ((gSCManagerSceneData.scene_curr != nSCKindTitle) && (rmxEntryWhispyMode[1] == 3))
        {
            wait = 37;
        }
        else
        {
            wait = rand + GRPUPUPU_WHISPY_WAIT_DURATION_BASE;
        }
        gGRCommonStruct.pupupu.whispy_wind_wait = wait;
        gGRCommonStruct.pupupu.whispy_status = 1;
    }
}
