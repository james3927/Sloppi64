/* SRD twin of src/remix/hook-parents/func_ovl2_8010C5C0.c (written by make_twin.py).
 * source-sha256-lf: 5fc80f2cd3bea6988ca142b75a3bf2e14ee6126cb6d691c88e790b548628a413
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_func_ovl2_8010C5C0 -> BSR's func_ovl2_8010C5C0 through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
/* Hook parent: func_ovl2_8010C5C0 (gm/gmcamera.c, ovl2 vram 0x8010C5C0, rom 0x087DC0, 176 bytes)
 *
 * Patch: Camera.frozen_camera_ (site 0x8010C658, fragment 0x8048A314) replaces the final
 * jal syVectorAdd3D(&cobj->vec.eye, &sp34). It picks a fixed-camera parameter table by stage id
 * (gSCManagerBattleState->gkind): WORLD1 0x61, HRC 0x9A, POKEFLOATS 0xC6; then, only if
 * Toggles.entry_hazard_mode[1] bit 0 is clear: GB_LAND 0x88, FLAT_ZONE_2 0x62, FLAT_ZONE 0x32.
 * With a table: copies its 6 words to *(gGMCameraGObj)+0xC4..0xD8 and sets the byte at 0x80131828
 * (sIFCommonBattlePauseKindInterface) to 1, skipping the add. Otherwise runs the original syVectorAdd3D.
 * The fragment's own stack saves/restores of t0-t2 are not reproduced. Its registers are all set
 * inside the fragment (no live-in values). Stores go to gobj+0xC4 as the asm says (not the CObj).
 */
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

void rmxHP_func_ovl2_8010C5C0(CObj *cobj, Vec3f *scale)
{
    Vec3f sp34;
    Vec3f pan;
    f32 unused;
    f32 mag;
    u32 *params;
    u8 stage;

    pan.x = cobj->vec.at.x + (gGMCameraStruct.target_dist * scale->x);
    pan.y = cobj->vec.at.y + (gGMCameraStruct.target_dist * scale->y);
    pan.z = cobj->vec.at.z + (gGMCameraStruct.target_dist * scale->z);

    syVectorDiff3D(&sp34, &pan, &cobj->vec.eye);
    mag = syVectorMag3D(&sp34) * 0.1F;
    syVectorNorm3D(&sp34);
    syVectorScale3D(&sp34, mag);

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
        syVectorAdd3D(&cobj->vec.eye, &sp34);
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
        ((u32*)gGMCameraGObj)[0xC4 / 4] = params[0];
        ((u32*)gGMCameraGObj)[0xC8 / 4] = params[1];
        ((u32*)gGMCameraGObj)[0xCC / 4] = params[2];
        ((u32*)gGMCameraGObj)[0xD0 / 4] = params[3];
        ((u32*)gGMCameraGObj)[0xD4 / 4] = params[4];
        ((u32*)gGMCameraGObj)[0xD8 / 4] = params[5];
#endif
        sIFCommonBattlePauseKindInterface = 1;
    }
}
