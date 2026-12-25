/* SRD twin of src/remix/hook-parents/gmCameraUpdatePlayerZoom.c (written by make_twin.py).
 * source-sha256-lf: 64ee8823474246e024d55ccccf91bc64c5f2f6e8b57832662d86d58085328fb1
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_gmCameraUpdatePlayerZoom -> BSR's gmCameraUpdatePlayerZoom through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: gmCameraUpdatePlayerZoom (gm/gmcamera.c, ovl2 vram 0x8010C938, rom 0x088138, 324 bytes).
// Patches:
//   0x8010C9AC jal 0x80505C74 (Size.adjust_camera_center_point_._5): pos.y += fp->attr->cam_offset_y * size_mult[fp->player]
//   0x8010C9BC j   0x80513EB4 (Zoom.zoomed_in_camera_offset): if special_zoom && zoom_timer > 0 && |ox|<600 && |oy|<600, pos.x+=ox, pos.y+=oy
//   0x8010C9C4 jal 0x80505BB4 (Size.adjust_camera_zoom_multiplier_): target_dist = pzoom_dist * size_mult[fp->player]
//   0x8010C9CC j   0x80489ED0 (Camera.vs_pause_pan_): pos.x+=pan[0], pos.y+=pan[1], target_dist+=pan[2], if pan[3]!=0 fovy=pzoom_fov+pan[3]
#include <ft/fighter.h>
#include <gr/ground.h>
#include <wp/weapon.h>
#include <if/interface.h>
#include <sc/scene.h>
#include <sys/rdp.h>
#include <gm/gmcamera.h>
#include "rmx.h"

extern f32 rmxSizeMultiplierTable[];
extern s32 rmxEntrySpecialZoom[];
extern s32 rmxZoomTimer;
extern f32 rmxZoomOffset[];
extern f32 rmxCameraPanOffsets[];
extern f32 rmxCameraFovy;

void rmxHP_gmCameraUpdatePlayerZoom(GObj *camera_gobj)
{
    CObj *cobj;
    FTStruct *fp;
    Vec3f eye;
    Vec3f angle;
    Vec3f unused;
    Vec3f pos;
    f32 unused2;
    f32 pzoom_fov;

    cobj = CObjGetStruct(camera_gobj);
    pos = DObjGetStruct(gGMCameraStruct.pzoom_fighter_gobj)->translate.vec.f;
    fp = ftGetStruct(gGMCameraStruct.pzoom_fighter_gobj);

    pos.y += fp->attr->cam_offset_y * rmxSizeMultiplierTable[fp->player];

    pzoom_fov = gGMCameraStruct.pzoom_fov;
    gmCameraAdjustFOV(pzoom_fov);

    if (rmxEntrySpecialZoom[1] != 0 && rmxZoomTimer > 0)
    {
        f32 ox = rmxZoomOffset[0];
        f32 oy = rmxZoomOffset[1];
        if (ABS(ox) < 600.0F && ABS(oy) < 600.0F)
        {
            pos.x += ox;
            pos.y += oy;
        }
    }

    {
        FTStruct *zfp = ftGetStruct(gGMCameraStruct.pzoom_fighter_gobj);
        f32 dist = rmxSizeMultiplierTable[zfp->player] * gGMCameraStruct.pzoom_dist;
        pos.x += rmxCameraPanOffsets[0];
        pos.y += rmxCameraPanOffsets[1];
        dist += rmxCameraPanOffsets[2];
        if (*(u32 *)&rmxCameraPanOffsets[3] != 0)
        {
            rmxCameraFovy = pzoom_fov + rmxCameraPanOffsets[3];
        }
        gGMCameraStruct.target_dist = dist;
    }

    gmCameraPan(cobj, &pos, gGMCameraStruct.pzoom_pan_scale);

    eye.y = gGMCameraPauseCameraEyeX + gGMCameraStruct.pzoom_eye_x;
    eye.x = gGMCameraPauseCameraEyeY + gGMCameraStruct.pzoom_eye_y;

    angle.y = -lbCommonSin(eye.x);
    angle.z = lbCommonCos(eye.x);
    angle.x = lbCommonSin(eye.y) * angle.z;
    angle.z *= lbCommonCos(eye.y);

    func_ovl2_8010C5C0(cobj, &angle);
    gmCameraApplyVel(cobj);
    gmCameraApplyFOV(cobj);
}
