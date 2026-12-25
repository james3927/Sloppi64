/* SRD twin of src/remix/hook-parents/gmCameraSetStatus.c (written by make_twin.py).
 * source-sha256-lf: d94f329239e76557c7145ce192aff21bd59daa9f220a859f3840edbd9fafdc34
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_gmCameraSetStatus -> BSR's gmCameraSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: gmCameraSetStatus (gm/gmcamera.c, ovl2 vram 0x8010CEF4, rom 0x0886F4, 44 bytes).
// Folds Remix 2.0.1 hook:
//   0x8010CF10 j 0x80489E34 Camera.fixed_camera_always_ (delay slot 0x8010CF14 sw t6, 8(v0))
#include <gm/generic.h>
#include <sc/scene.h>
#include "rmx.h"

extern void (*dGMCameraFuncList[])(GObj *);
extern u32 rmxEntryCameraMode[];
extern u32 rmxEntryHazardMode[];

void rmxHP_gmCameraSetStatus(s32 status_id)
{
    u8 stage;

    gGMCameraStruct.status_prev = gGMCameraStruct.status_curr;
    gGMCameraStruct.status_curr = status_id;

    if (rmxEntryCameraMode[1] == 2)
    {
        return;
    }

    stage = gSCManagerBattleState->gkind;
    if ((stage == 0x61) || (stage == 0x9A) || (stage == 0xC6))
    {
        return;
    }

    if ((rmxEntryHazardMode[1] & 1) == 0)
    {
        if ((stage == 0x88) || (stage == 0x62) || (stage == 0x32))
        {
            return;
        }
    }

    gGMCameraStruct.func_camera = dGMCameraFuncList[status_id];
}
