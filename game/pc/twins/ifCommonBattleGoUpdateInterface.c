/* SRD twin of src/remix/hook-parents/ifCommonBattleGoUpdateInterface.c (written by make_twin.py).
 * source-sha256-lf: 9fe9368107db3d2f1e92ddae8eea1b4d42d91beff48b5f6dc470775e1789c80f
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ifCommonBattleGoUpdateInterface -> BSR's ifCommonBattleGoUpdateInterface through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ifCommonBattleGoUpdateInterface (vanilla 0x8011403C, ovl2, ROM 0x08F83C, 632 bytes).
// Folded Remix 2.0.1 patches (736 B total):
//   0x8011407C  TwelveCharBattle.gentlemens_reset_._pause_press_check (0x804FB330, 24 B): limits pause scan to 2 ports in 12CB.
//   0x8011408C  Pause.hold_ (0x80492140, 156 B): hold-to-pause counter when Toggles.entry_hold_to_pause is on.
//   0x80114118  Camera.prevent_fixed_camera_pause_bonus_ (0x80489EAC, 36 B): skips bonus map zoom in Fixed camera mode.
//   0x801141B4  Camera.pause_initial_ (0x80489F38, 100 B): clears camera_pan_offsets_ (unless Scene cam) and sets pause kind=1 in Fixed cam.
//   0x80114230  Camera.pause_disable_control_flag_ (0x8048A804, 140 B): clears pause kind to 0 in Fixed cam or Flat/World1/HRC stages.
//   0x8011427C  Speed.handle_rate_ (0x80517AC0, 280 B): Stopwatch / Game Speed frame-advance rate control around gcRunAll.
#include <if/interface.h>
#include <ft/fighter.h>
#include <gm/generic.h>
#include <sc/scene.h>
#include "rmx.h"

extern u8 sIFCommonBattlePausePlayerDetail;
extern f32 sIFCommonBattlePauseCameraEyeXOrigin;
extern f32 sIFCommonBattlePauseCameraEyeYOrigin;
extern u8 sIFCommonBattlePauseKindInterface;
extern void ifCommonBattlePauseInitInterface(s32 player);
extern u32 RMX_XN(rmxTwelveCBFlag);
extern u32 RMX_XN(rmxToggleHoldToPauseValue);
extern s8 RMX_XN(rmxPauseHoldInputTable)[];
extern u32 RMX_XN(rmxToggleCameraModeValue);
extern u32 RMX_XN(rmxCameraPanOffsets)[];
extern u32 rmxToggleHazardMode[];
extern s8 rmxWatchSpeedFlag;
extern u32 rmxToggleGameSpeed[];
extern u8 rmxSpeedWaitingTimeTable[];
extern s32 rmxSpeedWaitingTimer;
extern u32 rmxSpeedAdditionalAdvance;

static void rmxHP_ifCommonBattleGoRunSpeed(void)
{
    volatile u32 *gs = rmxToggleGameSpeed;
    s32 spd = rmxWatchSpeedFlag;

    if (spd == 0)
    {
        spd = (s32)gs[1];
        if (spd == 0)
        {
            rmxSpeedAdditionalAdvance = 0;
            gcRunAll();
            return;
        }
    }

    if (spd == 5)
    {
        rmxSpeedAdditionalAdvance = 1;
        gcRunAll();
        rmxSpeedAdditionalAdvance = 0;
        gcRunAll();
        return;
    }
    if (spd == 6)
    {
        rmxSpeedAdditionalAdvance = 1;
        gcRunAll();
        rmxSpeedAdditionalAdvance = 1;
        gcRunAll();
        rmxSpeedAdditionalAdvance = 0;
        gcRunAll();
        return;
    }

    {
        volatile s32 one = 1;
        u8 *entry = &rmxSpeedWaitingTimeTable[(spd - one) << 1];
        u32 active = entry[0];
        u32 total = entry[1];
        s32 t = rmxSpeedWaitingTimer - one;
        u32 in_range;

        if (t < 0)
        {
            t = 0;
        }
        if (t == 0)
        {
            rmxSpeedWaitingTimer = (s32)total;
        }
        else
        {
            rmxSpeedWaitingTimer = t;
        }
        in_range = ((u32)t < active);

        spd = rmxWatchSpeedFlag;
        if (spd == 0)
        {
            spd = (s32)gs[1];
        }

        if ((u32)spd < 7U)
        {
            if (in_range == 0)
            {
                rmxSpeedAdditionalAdvance = 1;
                gcRunAll();
            }
            rmxSpeedAdditionalAdvance = 0;
            gcRunAll();
        }
        else
        {
            if (in_range != 0)
            {
                rmxSpeedAdditionalAdvance = 0;
                gcRunAll();
            }
        }
    }
}

void rmxHP_ifCommonBattleGoUpdateInterface(void)
{
    GObj *fighter_gobj;
    FTStruct *fp;
    s32 player;
    s32 max_players;
    Vec3f sp68;
    Vec3f sp5C;

    max_players = (RMX_QUERY(rmxTwelveCBFlag) != 0) ? 2 : 4;

    for (player = 0; player < max_players; player++)
    {
        sb32 start_triggered;

        if (RMX_QUERY(rmxToggleHoldToPauseValue) == 0)
        {
            start_triggered = (gSYControllerDevices[player].button_tap & START_BUTTON);
        }
        else
        {
            if ((gSYControllerDevices[player].button_hold & START_BUTTON) == 0)
            {
                rmxPauseHoldInputTable[player] = 0;
                start_triggered = 0;
            }
            else
            {
                volatile s32 hold_thresh = 0x1E;
                s32 frames = rmxPauseHoldInputTable[player] + 1;
                start_triggered = (hold_thresh < frames);
                if (start_triggered != 0)
                {
                    frames = 0;
                }
                rmxPauseHoldInputTable[player] = (s8)frames;
            }
        }

        if (start_triggered)
        {
            volatile s32 pstride = 0x74;
            SCPlayerData *bp = (SCPlayerData *)(RMX_PLAYER_AT(gSCManagerBattleState, player, pstride));

            if (bp->pkind != nFTPlayerKindNot)
            {
                if ((gSCManagerBattleState->gkind != nGRKindBonus3) || (bp->pkind != nFTPlayerKindCom))
                {
                    fighter_gobj = bp->fighter_gobj;

                    fp = ftGetStruct(fighter_gobj);

                    if ((fp->status_id == nFTCommonStatusSleep) && (ftCommonSleepCheckIgnorePauseMenu(fighter_gobj) != FALSE))
                    {
                        continue;
                    }
                    if (!(fp->is_menu_ignore))
                    {
                        if (gSCManagerBattleState->game_type == nSCBattleGameTypeBonus)
                        {
                            if (RMX_QUERY(rmxToggleCameraModeValue) != 2)
                            {
                                sp68.x = gMPCollisionGroundData->zoom_start.x;
                                sp68.y = gMPCollisionGroundData->zoom_start.y;
                                sp68.z = gMPCollisionGroundData->zoom_start.z;

                                sp5C.x = gMPCollisionGroundData->zoom_end.x;
                                sp5C.y = gMPCollisionGroundData->zoom_end.y;
                                sp5C.z = gMPCollisionGroundData->zoom_end.z;

                                gmCameraSetStatusMapZoom(&sp68, &sp5C);

                                sIFCommonBattlePauseKindInterface = nIFPauseKindBonus;
                            }
                        }
                        else
                        {
                            sb32 out_bounds;

                            if (RMX_QUERY(rmxToggleCameraModeValue) != 3)
                            {
                                volatile u32 *pan = RMX_PAN_WORDS(rmxCameraPanOffsets);
                                pan[0] = 0;
                                pan[1] = 0;
                                pan[2] = 0;
                                pan[3] = 0;
                            }

                            out_bounds = gmCameraCheckPausePlayerOutBounds(&DObjGetStruct(fighter_gobj)->translate.vec.f);

                            if (RMX_QUERY(rmxToggleCameraModeValue) == 2)
                            {
                                sIFCommonBattlePauseKindInterface = 1;
                            }

                            if (out_bounds != FALSE)
                            {
                                sIFCommonBattlePauseKindInterface = nIFPauseKindPlayerNA;
                            }
                            else
                            {
                                u8 pause_kind = nIFPauseKindDefault;
                                u8 gkind;
                                volatile u32 *hz;

                                gmCameraSetStatusPlayerZoom(fighter_gobj, 0.0F, 0.0F, ftGetStruct(fighter_gobj)->attr->closeup_camera_zoom, 0.1F, 29.0F);

                                sIFCommonBattlePauseCameraEyeXOrigin = gGMCameraPauseCameraEyeX;
                                sIFCommonBattlePauseCameraEyeYOrigin = gGMCameraPauseCameraEyeY;

                                if (RMX_QUERY(rmxToggleCameraModeValue) == 2)
                                {
                                    pause_kind = 0;
                                }
                                else
                                {
                                    gkind = gSCManagerBattleState->gkind;
                                    hz = rmxToggleHazardMode;
                                    if (((hz[1] & 1) == 0) && ((gkind == 0x62) || (gkind == 0x32) || (gkind == 0x88)))
                                    {
                                        pause_kind = 0;
                                    }
                                    else if ((gkind == 0x61) || (gkind == 0x9A))
                                    {
                                        pause_kind = 0;
                                    }
                                }
                                sIFCommonBattlePauseKindInterface = pause_kind;

                                sIFCommonBattlePausePlayerDetail = fp->detail_curr;

                                ftParamSetModelPartDetailAll(fighter_gobj, nFTPartsDetailHigh);
                            }
                        }
                        ifCommonBattlePauseInitInterface(player);

                        return;
                    }
                }
            }
            sIFCommonBattlePauseKindInterface = 0;

            ifCommonBattlePauseInitInterface(player);

            return;
        }
    }
    rmxHP_ifCommonBattleGoRunSpeed();
}

