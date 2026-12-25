/* SRD twin of src/remix/hook-parents/ifCommonBattlePauseRestoreInterfaceAll.c (written by make_twin.py).
 * source-sha256-lf: ad82d054b6705c342189a126465de86c97c3fe3ff5b260668e26bb448e50573a
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ifCommonBattlePauseRestoreInterfaceAll -> BSR's ifCommonBattlePauseRestoreInterfaceAll through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <if/interface.h>
#include <ft/fighter.h>
#include <gm/generic.h>
#include <gr/ground.h>
#include <sc/scene.h>
#include "rmx.h"

extern u16 sIFCommonBattlePauseCameraRestoreWait;
extern f32 sIFCommonBattlePauseCameraEyeXOrigin;
extern f32 sIFCommonBattlePauseCameraEyeYOrigin;
extern u8 sIFCommonBattlePauseKindInterface;
extern u8 sIFCommonBattlePausePlayer;
extern u8 sIFCommonBattlePausePlayerDetail;
extern void RMX_XN(func_800264A4_270A4)(void);
extern u32 rmxToggleEntryCameraMode[];
extern RMX_PAN_WORD() rmxCameraPanOffsets[];
RMX_ZOOM_TYPE_DECL();
extern u32 rmxToggleEntryDisableHud[];

void rmxHP_ifCommonBattlePauseRestoreInterfaceAll(void)
{
    u8 mag = 1;

    if (sIFCommonBattlePauseCameraRestoreWait != 0)
    {
        sIFCommonBattlePauseCameraRestoreWait--;
        gGMCameraPauseCameraEyeX += (sIFCommonBattlePauseCameraEyeXOrigin - gGMCameraPauseCameraEyeX) * 0.1F;
        gGMCameraPauseCameraEyeY += (sIFCommonBattlePauseCameraEyeYOrigin - gGMCameraPauseCameraEyeY) * 0.1F;
        gmCameraRunFuncCamera(gGMCameraGObj);
        grWallpaperRunProcessAll();
        return;
    }

    ifCommonBattlePauseEjectGObjs();
    ifCommonInterfaceSetGObjFlagsAll(0);
    grWallpaperResumePerspUpdate();

    if (*(GObj **)RMX_DX(0x8004672C, &gGCCommonLinks[15]) != NULL)
    {
        lbCommonEjectGObjLinkedList(*(GObj **)RMX_DX(0x8004672C, &gGCCommonLinks[15]));
        if (*(GObj **)RMX_DX(0x80046730, &gGCCommonLinks[16]) != NULL)
        {
            lbCommonEjectGObjLinkedList(*(GObj **)RMX_DX(0x80046730, &gGCCommonLinks[16]));
        }
    }

    if (rmxToggleEntryCameraMode[1] != 3)
    {
        rmxCameraPanOffsets[0] = 0;
        rmxCameraPanOffsets[1] = 0;
        rmxCameraPanOffsets[2] = 0;
        rmxCameraPanOffsets[3] = 0;
    }

    if (RMX_ZOOM_ACTIVE() != 0)
    {
        mag = 0;
    }

    if (((rmxToggleEntryDisableHud[1] & 2) != 0) || (rmxToggleEntryCameraMode[1] == 3))
    {
        ifCommonInterfaceSetGObjFlagsAll(1);
        mag = 0;
    }

    gIFCommonPlayerInterface.is_magnify_display = mag;

    gSCManagerBattleState->game_status = nSCBattleGameStatusGo;
    gGMCameraPauseCameraEyeX = sIFCommonBattlePauseCameraEyeXOrigin;
    gGMCameraPauseCameraEyeY = sIFCommonBattlePauseCameraEyeYOrigin;
    func_800264A4_270A4();
    syAudioSetBGMVolume(0, 0x7800);

    if (sIFCommonBattlePauseKindInterface == nIFPauseKindDefault)
    {
        ftParamSetModelPartDetailAll(gSCManagerBattleState->players[sIFCommonBattlePausePlayer].fighter_gobj, sIFCommonBattlePausePlayerDetail);
    }

    gcRunAll();
}
