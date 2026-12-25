/* SRD twin of src/remix/hook-parents/gmCameraMakeWallpaperCamera.c (written by make_twin.py).
 * source-sha256-lf: c7fe8307e16e069b7df8936112837d1dea2f4fd88bf5dd643c303ea5212b4ca0
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_gmCameraMakeWallpaperCamera -> BSR's gmCameraMakeWallpaperCamera through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <ft/fighter.h>
#include <sys/rdp.h>
#include "rmx.h"

extern GMCamera gGMCameraStruct;
extern u32 rmxToggleSpecialZoom[];
extern void RMX_XN(rmxRenderLoadFile)(u32 file_id, void **dst);
extern void *rmxZoomBackgroundFile;
extern GObj *rmxZoomBackgroundObject;
extern u32 RMX_XN(rmxZoomTimer);
RMX_ZOOM_TYPE_DECL();

static void rmxSetCameraViewport(CObj *cobj)
{
    syRdpSetViewport
    (
        &cobj->viewport,
        gGMCameraStruct.viewport_ulx,
        gGMCameraStruct.viewport_uly,
        gGMCameraStruct.viewport_lrx,
        gGMCameraStruct.viewport_lry
    );
}

GObj *rmxHP_gmCameraMakeWallpaperCamera(void)
{
    GObj *wallpaper;
    GObj *zoom;
    CObj *cobj;

    wallpaper = gcMakeCameraGObj
    (
        nGCCommonKindWallpaperCamera, NULL, nGCCommonLinkIDCamera, GOBJ_PRIORITY_DEFAULT,
        lbCommonDrawSprite, 80, COBJ_MASK_DLLINK(0), -1, FALSE, nGCProcessKindFunc, NULL, 1, FALSE
    );
    rmxSetCameraViewport(CObjGetStruct(wallpaper));

    /* Zoom.create_zoom_camera (SpecialZoom.asm). Training resets can
     * otherwise carry an active zoom and a stale background into play. */
    if (rmxToggleSpecialZoom[1] != 0)
    {
        RMX_ZOOM_LOAD();
        rmxZoomTimer = 0;
        RMX_ZOOM_RESET();
        rmxZoomBackgroundObject = NULL;

        zoom = gcMakeCameraGObj
        (
            nGCCommonKindUnkCamera3, NULL, nGCCommonLinkIDCamera, GOBJ_PRIORITY_DEFAULT,
            func_80017EC0, 60, COBJ_MASK_DLLINK(5), 1, TRUE, nGCProcessKindFunc, NULL, 1, FALSE
        );
        cobj = CObjGetStruct(zoom);
        rmxSetCameraViewport(cobj);
        cobj->flags |= COBJ_FLAG_DLBUFFERS;
        cobj->vec.at.x = cobj->vec.at.y = cobj->vec.at.z = 0.0F;
        cobj->vec.eye.x = cobj->vec.eye.y = 0.0F;
        cobj->vec.eye.z = 2000.0F;
        cobj->projection.persp.aspect =
            (f32)(gGMCameraStruct.viewport_lrx - gGMCameraStruct.viewport_ulx) /
            (f32)(gGMCameraStruct.viewport_lry - gGMCameraStruct.viewport_uly);
    }
    return wallpaper;
}
