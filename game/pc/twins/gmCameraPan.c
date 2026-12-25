/* SRD twin of src/remix/hook-parents/gmCameraPan.c (written by make_twin.py).
 * source-sha256-lf: 70a1929db6d613d1659948460394b7e30226ac9c4c2f5832b3fb5ae47f6aefdf
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_gmCameraPan -> BSR's gmCameraPan through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: gmCameraPan (gm/gmcamera.c, ovl2 vram 0x8010C528, rom 0x087D28, 152 bytes).
// Patch: site 0x8010C5A8 (jal syVectorAdd3D) -> jal 0x8048A314 (Camera.frozen_camera_).
#include <ft/fighter.h>
#include <gr/ground.h>
#include <wp/weapon.h>
#include <if/interface.h>
#include <sc/scene.h>
#include <sys/rdp.h>
#ifdef PORT
#include <ft/ftremix/ftremixhooks.h>
#include <string.h>
#endif
#include <gm/gmcamera.h>
#include "rmx.h"

extern u8 sIFCommonBattlePauseKindInterface;
extern s32 rmxEntryHazardMode[];
extern u32 rmxFrozenWorld1[];
extern u32 rmxHrc[];
extern u32 rmxFixedPokefloats[];
extern u32 rmxGbLand[];
extern u32 rmxFrozenFlatZone2[];
extern u32 rmxFrozenFlatZone[];

void rmxHP_gmCameraPan(CObj *cobj, Vec3f *pos, f32 scale)
{
    f32 mag;
    f32 unused;
    Vec3f add;
    u32 *params;
    u8 stage;

    syVectorDiff3D(&add, pos, &cobj->vec.at);
    mag = syVectorMag3D(&add) * scale;
    syVectorNorm3D(&add);
    syVectorScale3D(&add, mag);

    stage = gSCManagerBattleState->gkind;
    params = NULL;

    if (stage == 0x61) params = rmxFrozenWorld1;
    else if (stage == 0x9A) params = rmxHrc;
    else if (stage == 0xC6) params = rmxFixedPokefloats;
    else if ((rmxEntryHazardMode[1] & 1) == 0)
    {
        if (stage == 0x88) params = rmxGbLand;
        else if (stage == 0x62) params = rmxFrozenFlatZone2;
        else if (stage == 0x32) params = rmxFrozenFlatZone;
    }

    if (params == NULL)
    {
        syVectorAdd3D(&cobj->vec.at, &add);
    }
    else
    {
#ifdef PORT
        CObj *camera = CObjGetStruct(gGMCameraGObj);

        memcpy(&camera->vec.eye, params, sizeof(camera->vec.eye));
        memcpy(&camera->vec.at, params + 3, sizeof(camera->vec.at));
        if (stage == 0x9A)
        {
            /* The image holds only the starting X. HRC moves both vectors together. */
            camera->vec.eye.x = camera->vec.at.x = gmRemixCameraGetHrcX();
        }
#else
        ((u32 *)gGMCameraGObj)[0xC4 / 4] = params[0];
        ((u32 *)gGMCameraGObj)[0xC8 / 4] = params[1];
        ((u32 *)gGMCameraGObj)[0xCC / 4] = params[2];
        ((u32 *)gGMCameraGObj)[0xD0 / 4] = params[3];
        ((u32 *)gGMCameraGObj)[0xD4 / 4] = params[4];
        ((u32 *)gGMCameraGObj)[0xD8 / 4] = params[5];
#endif
        sIFCommonBattlePauseKindInterface = 1;
    }
}
