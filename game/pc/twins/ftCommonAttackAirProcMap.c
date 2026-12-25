/* SRD twin of src/remix/hook-parents/ftCommonAttackAirProcMap.c (written by make_twin.py).
 * source-sha256-lf: 86dd6c95fa10c785ca0a8f1ed2aa90903d5ce03020e96e7978b288c4e63f0f74
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonAttackAirProcMap -> BSR's ftCommonAttackAirProcMap through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonAttackAirProcMap (0x80150A08, ovl3, ROM 0x0CB448, 248 bytes).
//
// Vanilla body from the decomp, with the Remix 2.0.1 patches folded in:
//
//   0x80150A38  AI.z_cancel_ (jal, fragment 0x80518B00): sets a flag for a CPU that should Z-cancel (95 in 100; level
//       below 10 outside Remix 1P also needs the improved AI toggle). Never for humans, the how to play or intro
//       scenes, game type 5, or single button modes without R.
//   0x80150A40  ZCancel._z_cancel_opts (j, fragment 0x8050FA84): replaces the 11 tic test with the Z-cancel toggle
//       (default / disabled / melee 7 tics / auto / glide) and counts successes and misses per port.
//   0x80150A48  ZCancel._cruel_z_cancel (j, fragment 0x8050F744 plus the jump table arms up to 0x8050FA80): punishes a
//       failed Z-cancel when the toggle is set.
//   0x80150AE8  Practice.flash_on_z_cancel_ (jal, fragment 0x80493400): flashes the fighter on a timed plain landing.
#include <ft/fighter.h>
#include <sc/scene.h>
#define RMX_ZC_LANDING_HEADER
#include "rmx.h"

extern void rmxDamageBuryInitial(GObj *fighter_gobj, s32 flag);     // Damage.bury_initial_
extern void rmxFGMPlay(s32 fgm_id);                                 // FGM.play_

extern u32 rmxSinglePlayerModeFlag;          // SinglePlayerModes.singleplayer_mode_flag
extern u32 rmxToggleImprovedAI[];            // Toggles.entry_improved_ai; [1] = value
extern u32 rmxToggleSingleButton[];          // Toggles.entry_single_button_mode
extern u32 rmxToggleZCancelOpts[];           // Toggles.entry_z_cancel_opts
extern u32 rmxTogglePunishZCancel[];         // Toggles.entry_punish_on_failed_z_cancel
extern u32 rmxToggleFlashZCancel[];          // Toggles.entry_flash_on_z_cancel
RMX_ZC_DECL_SUCCESS();              // VsStats.z_cancel_success_tracker
RMX_ZC_DECL_MISS();                 // VsStats.z_cancel_miss_tracker
RMX_ZC_DECL_SPEED();              // ZCancel._cruel_z_cancel._last_known_speed_value
extern u8 rmxTripFlag[];                     // Tripping.tripping.player_trip_flag
extern u32 rmxCruelJumpTable[];              // ZCancel._cruel_z_cancel.jump_table (toggle value - 1)
RMX_ZC_DECL_ON();                      // ZCancel._cruel_z_cancel._on
RMX_ZC_DECL_LAVA();                    // ZCancel._cruel_z_cancel._lava
RMX_ZC_DECL_TAUNT();                   // ZCancel._cruel_z_cancel._force_taunt
RMX_ZC_DECL_BURY();                    // ZCancel._cruel_z_cancel._bury
RMX_ZC_DECL_EGG();                     // ZCancel._cruel_z_cancel._egg
RMX_ZC_DECL_RANDOM();                  // ZCancel._cruel_z_cancel._random
RMX_ZC_DECL_SHIELDBREAK();             // ZCancel._cruel_z_cancel._shield_break
RMX_ZC_DECL_KO();                      // ZCancel._cruel_z_cancel._instant_ko
RMX_ZC_DECL_LAUGH();                   // ZCancel._cruel_z_cancel._laugh
RMX_ZC_DECL_TRIP();                    // ZCancel._cruel_z_cancel._trip
RMX_ZC_DECL_SLEEP();                   // ZCancel._cruel_z_cancel._sleep
RMX_ZC_DECL_INTERFACE();

#define RMX_CRUEL_ON            ((u32)rmxCruelOn)
#define RMX_CRUEL_LAVA          ((u32)rmxCruelLava)
#define RMX_CRUEL_TAUNT         ((u32)rmxCruelTaunt)
#define RMX_CRUEL_BURY          ((u32)rmxCruelBury)
#define RMX_CRUEL_EGG           ((u32)rmxCruelEgg)
#define RMX_CRUEL_RANDOM        ((u32)rmxCruelRandom)
#define RMX_CRUEL_SHIELD_BREAK  ((u32)rmxCruelShieldBreak)
#define RMX_CRUEL_KO            ((u32)rmxCruelKO)
#define RMX_CRUEL_LAUGH         ((u32)rmxCruelLaugh)
#define RMX_CRUEL_TRIP          ((u32)rmxCruelTrip)
#define RMX_CRUEL_SLEEP         ((u32)rmxCruelSleep)

#define RMX_U8(p, o) (*(u8*)((u8*)(p) + (o)))
#define RMX_U16(p, o) (*(u16*)((u8*)(p) + (o)))
#define RMX_S32(p, o) (*(s32*)((u8*)(p) + (o)))

// AI.z_cancel_
static sb32 rmxAIZCancel(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u32 button_mode;
    RMX_ZC_ROWS();
    RMX_ZC_END();
    u8 pkind;
    u8 scene;

    if (RMX_AM(RMX_U8, fp, 0x13, level) < 10)
    {
        if (rmxSinglePlayerModeFlag != 4)
        {
            if (rmxToggleImprovedAI[1] == 0)
            {
                return FALSE;
            }
        }
    }
    scene = gSCManagerSceneData.scene_curr;

    if ((scene == 0x3C) || (scene == 0x2D))
    {
        return FALSE;
    }
    button_mode = rmxToggleSingleButton[1];

    if (button_mode != 0)
    {
        if (button_mode >= 4)
        {
            button_mode -= 3;
        }
        if (button_mode != 3)
        {
            return FALSE;
        }
    }
    RMX_ZC_START();
    last = RMX_ZC_LAST();

    while (TRUE)
    {
        if (last < player)
        {
            return TRUE;
        }
        pkind = RMX_ZC_KIND();

        if (pkind != 2)
        {
            if (RMX_ZC_FIGHTER() == fighter_gobj)
            {
                break;
            }
        }
        RMX_ZC_STEP();
    }
    if (pkind == 0)
    {
        return FALSE;
    }
    *(volatile s32*)&fp->fkind;                 // loaded and unused in the asm

    if (*(u8*)RMX_A0(gSCManagerBattleState, game_type, 0) == 5)
    {
        return FALSE;
    }
    if ((u32)syUtilsRandIntRange(100) < 95)
    {
        return TRUE;
    }
    return FALSE;
}

void rmxHP_ftCommonAttackAirProcMap(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (mpCommonCheckFighterLanding(fighter_gobj) != FALSE)
    {
        u32 flag1 = fp->motion_vars.flags.flag1;

        if (flag1 != 0)
        {
            sb32 is_cpu_cancel = rmxAIZCancel(fighter_gobj);
            s32 opt;
            s32 window = 0;
            sb32 is_success = FALSE;
            sb32 is_miss = FALSE;

            // ZCancel._z_cancel_opts
            if (is_cpu_cancel == FALSE)
            {
                opt = rmxToggleZCancelOpts[1];

                if ((opt == 0) || (opt == 4))
                {
                    window = 11;
                }
                else if (opt == 2)
                {
                    window = 7;
                }
                else if (opt == 3)
                {
                    is_success = TRUE;
                }
                else if (opt != 1)
                {
                    goto cpu_opts;
                }
            }
            else
            {
            cpu_opts:
                opt = rmxToggleZCancelOpts[1];

                if ((opt == 0) || (opt == 2) || (opt == 3))
                {
                    is_success = TRUE;
                }
                else if (opt == 4)
                {
                    is_miss = TRUE;
                }
                else if (opt != 1)
                {
                    window = 7;
                }
            }
            if (window != 0)
            {
                if (fp->tics_since_last_z < window)
                {
                    is_success = TRUE;
                }
                else is_miss = TRUE;
            }
            if (is_success != FALSE)
            {
                RMX_ZC_HIT();
                goto plain_landing;
            }
            if (is_miss != FALSE)
            {
                RMX_ZC_MISS();

                if (RMX_ZC_GLIDE())
                {
                    return;
                }
            }
            // ZCancel._cruel_z_cancel
            RMX_ZC_OPTIONS();

            if (opt != 0)
            {
                RMX_ZC_SAVE();

                if (*(s8*)RMX_A0(gSCManagerBattleState, game_type, 0) != 3)
                {
                    u32 arm = rmxCruelJumpTable[opt - 1];

                    if (arm == RMX_CRUEL_RANDOM)
                    {
                        arm = rmxCruelJumpTable[syUtilsRandIntRange(10)];   // toggle 1 to 10, less 1
                    }
                    if (arm == RMX_CRUEL_ON)
                    {
                        RMX_AMS(RMX_U16, fp, 0xF6, coll_data.floor_flags, 0) = 0x12;
                    }
                    else if (arm == RMX_CRUEL_LAVA)
                    {
                        RMX_AMS(RMX_U16, fp, 0xF6, coll_data.floor_flags, 0) = 0x1E;
                    }
                    else if (arm == RMX_CRUEL_SHIELD_BREAK)
                    {
                        ftCommonShieldBreakFlySetStatus(fighter_gobj);
                        RMX_ZC_UP();
                        return;
                    }
                    else if (arm == RMX_CRUEL_KO)
                    {
                        if ((gSCManagerSceneData.scene_curr != 1) || (RMX_ZC_STAGE() != 0xD) || (RMX_ZC_MAGNIFY() != 0))
                        {
                            FTStruct *ko_fp = ftGetStruct(fighter_gobj);

                            RMX_ZC_KO();
                            ftCommonDeadDownSetStatus(fighter_gobj);
                        }
                        return;
                    }
                    else if (arm == RMX_CRUEL_TAUNT)
                    {
                        ftCommonAppealSetStatus(fighter_gobj);
                        return;
                    }
                    else if (arm == RMX_CRUEL_BURY)
                    {
                        rmxDamageBuryInitial(fighter_gobj, 1);
                        return;
                    }
                    else if (arm == RMX_CRUEL_LAUGH)
                    {
                        func_800269C0_275C0(0x524);
                    }
                    else if (arm == RMX_CRUEL_EGG)
                    {
                        RMX_ZC_EGG();
                        RMX_ZC_CLEAR();
                        ftMainSetStatus(fighter_gobj, 0xB2, 0.0F, 1.0F, 0);
                        ftCommonYoshiEggProcStatus(fighter_gobj);
                        {
                            FTStruct *egg_fp = ftGetStruct(fighter_gobj);

                            RMX_BS(s16, egg_fp, 0x18C, 1, ((egg_fp)->is_invisible = 1));
                        }
                        return;
                    }
                    else if (arm == RMX_CRUEL_SLEEP)
                    {
                        ftCommonFuraSleepSetStatus(fighter_gobj);
                        return;
                    }
                    else if (arm == RMX_CRUEL_TRIP)
                    {
                        rmxTripFlag[RMX_AM(RMX_U8, fp, 0xD, player)] = RMX_AM(RMX_U8, fp, 0xD, player);
                        RMX_ZC_TRIP();
                        ftMainSetStatus(fighter_gobj, 0x2D, 0.0F, 1.0F, 0);
                        rmxFGMPlay(0x456);
                        rmxTripFlag[RMX_AM(RMX_U8, fp, 0xD, player)] = 1;
                        return;
                    }
                }
                RMX_ZC_RESTORE();
            }
            {
                s32 landing_motion_id = nFTCommonMotionLandingAirStart - nFTCommonMotionAttackAirStart;

                if (fp->data->mainmotion->motion_desc[fp->motion_id + landing_motion_id].anim_file_id != 0)
                {
                    ftCommonLandingAirSetStatus(fighter_gobj);
                }
                else ftCommonLandingAirNullSetStatus(fighter_gobj, F_PCT_TO_DEC(flag1));
            }
            return;
        }
    plain_landing:
        if (fp->physics.vel_air.y > FTCOMMON_ATTACKAIR_SKIPLANDING_VEL_Y_MAX)
        {
            ftCommonWaitSetStatus(fighter_gobj);
        }
        else
        {
            // Practice.flash_on_z_cancel_
            ftCommonLandingSetStatus(fighter_gobj);

            if (rmxToggleFlashZCancel[1] != 0)
            {
                if (fp->tics_since_last_z < 11)
                {
                    ftParamCheckSetFighterColAnimID(fp->fighter_gobj, 8, 0);
                }
            }
        }
    }
}
