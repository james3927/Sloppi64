/* SRD twin of src/remix/hook-parents/ftMainProcUpdateInterrupt.c (written by make_twin.py).
 * source-sha256-lf: e37910daf5aa3f073cdc93a4594b266ba21bcf7ed26f4ae7bb8dc558f7500ff6
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainProcUpdateInterrupt -> BSR's ftMainProcUpdateInterrupt through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftMainProcUpdateInterrupt (vanilla 0x800E1260, ovl2, ROM 0x05CA60, 2,704 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftmain.c, with the eight Remix 2.0.1 patch sites inside it folded in
// (the Remix ROM differs from the base ROM in this function only at these words):
//
//   0x800E12FC  CharacterSelectDebugMenu.DpadControl.set_R_macro             (css/DpadControl.asm:99)    jal; Dpad Control on: R = L+A, not Z+A
//   0x800E1330  CharacterSelectDebugMenu.DpadFunctions.dpad_macro_check_      (css/DpadFunctions.asm:36)  Dpad Control (stick swap / stickless) and Dpad macros (smash, tilt, special)
//   0x800E1378  CharacterSelectDebugMenu.DpadFunctions.dpad_macro_check_held_ (css/DpadFunctions.asm:552) Dpad macros: keep A/B held while the d-pad is held
//   0x800E142C  Training.shield_break_mode_                                   (Training.asm:2314)         jal (one word); Training shield break / infinite shield for CPUs and key players
//   0x800E1808  Poison.star_fix                                               (Poison.asm:17)             re-routes the star branch through 0x800E1820 (no behaviour change)
//   0x800E1820  Poison.poison_hook                                            (Poison.asm:36)             no healing: PoisonDmg debug toggle (css/PoisonDmg.asm:65), then Poison._poison_check
//   0x800E1998  SSonicUSP.teleport_cancel_patch_                              (Sonic/SonicSpecial.asm:3596) jal in place of `jalr proc_update`: Super Sonic up+B cancel
//   0x800E19CC  Combo.improve_meter_                                          (Combo.asm:23)              Improved Combo Meter toggle: grabs, wall bounces (and tech chase) keep the combo
//
// Live-in registers: none from the caller. The fragments read a2 = fp, v0 = &fp->input.pl, a0 = fp->input.controller,
// a1/a3 = the held-button mask, v1 = the tap mask, t8 = fp->hitlag_tics, v1 = fp->damage_heal (0x818) and v0 =
// fp->proc_update / a0 = fighter_gobj, all set by this function just before each site; the Poison and PoisonDmg code
// re-enters at 0x800E1828/0x800E1830/0x800E1850/0x800E18C8 with v0 = fp->item_gobj (or reloaded there) and
// reloads a2 from this function's own frame slot 0x1C(sp) (= fp), which the C does with its own fp.
// Callee side (reverse live-in): the fighter procs read a2 = fp (DededeNSP.ground_idle_transition_), so the four
// proc calls and the Super Sonic call go through the shims rmxHPProcCallWithA2Code / rmxHPSonicCallWithA2Code.
// The only caller is the gcAddGObjProcess process (ftmanager.c); Remix's Item.Stopwatch compares the process
// pointer against 0x800E1260, which stays the entry address.
#include <ft/fighter.h>
#include <wp/weapon.h>
#include <it/item.h>
#include <gr/ground.h>
#include <sc/scene.h>
#include <sys/controller.h>
#define RMX_IP_HEADER
#include "rmx.h"

#ifndef PORT
extern alSoundEffect* func_800269C0_275C0(u16);

// Remix data and C-ABI routines (bound by the manifest's data_syms)
extern s32 rmxDpadControlsTable[];               // CharacterSelectDebugMenu.DpadControl.dpad_controls_table, by port
extern s32 rmxDpadMacroTable[];                  // CharacterSelectDebugMenu.DpadFunctions.dpad_macro_table, by port
extern s32 rmxDpadStickSwapFlag;                 // CharacterSelectDebugMenu.DpadFunctions.stick_swap_flag
extern s32 rmxDpadMoveTimer[];                   // CharacterSelectDebugMenu.DpadFunctions.dpad_move_timer, by port
extern u32 rmxToggleEntrySingleButtonMode[];     // Toggles.entry_single_button_mode; [1] = current value
extern u32 rmxToggleEntryChargedSmashes[];       // Toggles.entry_charged_smashes; [1] = current value
extern u32 rmxTrainingEntryDpadMenu[];           // Training.entry_dpad_menu; [1] = current value
extern u32 rmxTrainingEntryShieldBreakMode[];    // Training.entry_shield_break_mode; [1] = current value
extern u32 rmxTrainingEntryOosOption[];          // Training.entry_oos_option; [1] = current value
extern u8 rmxTrainingPlayerShieldStatus[];       // Training.player_shield_status, by port
extern s16 rmxTrainingOosInputsFrame1[];         // Training.oos_inputs_frame_1: {button mask, stick} per option
extern s16 rmxTrainingOosInputsFrame2[];         // Training.oos_inputs_frame_2 (= frame_1 + 0x30)
extern s32 rmxPoisonPoisonedPlayers[];           // Poison.poisoned_players: {duration, damage, type, unused} per port
extern u8 rmxCloakedPlayers[];                   // Item.CloakingDevice.cloaked_players, by port
extern u32 rmxGfxOverrideTable[];                // GFXRoutine.port_override.override_table, by port
extern u8 rmxGfxDoomAcid[];                      // GFXRoutine.DOOM_ACID (its address is stored)
extern s32 rmxStaminaTotalHP;                    // Stamina.TOTAL_HP
extern u32 rmxToggleEntryGameSpeed[];            // Toggles.entry_game_speed; [1] = current value
extern s32 rmxSpeedAdditionalAdvance;            // Speed.additional_advance
extern s32 rmxPoisonDmgStateTable[];             // CharacterSelectDebugMenu.PoisonDmg.state_table, by port
extern u32 rmxToggleEntryImprovedComboMeter[];   // Toggles.entry_improved_combo_meter; [1] = current value
extern u32 rmxToggleEntryTechChaseComboMeter[];  // Toggles.entry_tech_chase_combo_meter; [1] = current value
extern u16 rmxComboActionTable[];                // Combo.improve_meter_.action_table (0-terminated)
extern u16 rmxComboActionTableTechChase[];       // Combo.improve_meter_.action_table_tech_chase (runs on into action_table)
extern u32 rmxCharacterGetHitboxCollisionFlags(FTStruct *fp);   // Character.get_hitbox_collision_flags_
extern void rmxSSonicUSPAirBeginInitial(GObj *fighter_gobj);    // SSonicUSP.air_begin_initial_

// vanilla globals the Remix code reads (declared in headers, bound via decomp_syms)
#define RMX_SCENE_CURR       (gSCManagerSceneData.scene_curr)                   // Global.current_screen (0x800A4AD0)
#define RMX_VS_MODE          (gSCManagerTransferBattleState.game_rules)         // Stamina.VS_MODE byte (0x800A4D0B)
#define RMX_MATCH_TIMER RMX_IP_MATCH_CLOCK()               // Poison: current match timer (0x801313F8)

// Callee reverse live-in: DededeNSP.ground_idle_transition_ (0x8016328C, reached via proc_update)
// reads $a2 as fp (`lw a1, 0x8(a2)`). Casting the 1-arg callback to a 3-arg O32 function pointer
// passes (fighter_gobj, fp, fp) in ($a0, $a1, $a2) in pure C with zero asm veneer.
#define rmxHPProcCallWithA2(gobj, fp, func) \
    (((void (*)(GObj*, FTStruct*, FTStruct*))(func))((gobj), (fp), (fp)))
#define rmxHPSonicCallWithA2(gobj, fp, func, proc_update) \
    (((void (*)(GObj*, FTStruct*, FTStruct*))(func))((gobj), (fp), (fp)))

// fields by offset (as the asm addresses them)
#define RMX_S32(p, o) (*(s32*)((u8*)(p) + (o)))
#define RMX_S16(p, o) (*(s16*)((u8*)(p) + (o)))
#define RMX_U16(p, o) (*(u16*)((u8*)(p) + (o)))
#endif

// CharacterSelectDebugMenu.DpadFunctions.dpad_macro_check_ (0x805265EC..0x80526C10), at 0x800E1330.
// a2 = fp, a0 = controller, a3 = held mask (*hold), v1 = tap mask (*tap), v0 = pl. Writes the held mask (a3), the tap
// mask (v1), the stick pair (sh 0x1C2(a2)), and in Stick Swap mode clears the controller's stick bytes.
static void rmxHPDpadMacroCheck(FTStruct *fp, RMX_IP_ARGS())
{
    s32 a3 = *hold;
    s32 v1 = *tap;
    s32 port = (s8)fp->player;
    s32 *timer;
    s32 at, a0, t4, t9;

    // _check_dpad_controls
    RMX_IP_MODE();

    if (at == 0)
    {
        goto check_dpad_macros;
    }
    RMX_IP_SWAP() = 0;

    if ((at & 1) != 0)
    {
        // Stick Swap (J): the stick generates d-pad bits
        RMX_IP_SWAP() = at & 1;

        // _dpad_macro_move_setup
        a0 = a3 & 0xF0FF;

        if (controller->stick_range.x != 0)
        {
            a0 |= ((controller->stick_range.x & 0xFF00) == 0) ? 0x100 : 0x200;
            controller->stick_range.x = 0;
        }
        if (controller->stick_range.y != 0)
        {
            a0 |= ((controller->stick_range.y & 0xFF00) == 0) ? 0x800 : 0x400;
            controller->stick_range.y = 0;
        }
        goto dpad_macro_move;
    }
    if ((at == 2) || (at == 4))
    {
        a0 = a3;                                    // Stickless (J): the d-pad bits as they are
        goto dpad_macro_move;
    }
    goto check_dpad_macros;

dpad_macro_move:
    timer = &RMX_IP_TIMER();

    if ((a0 & 0xF00) == 0)
    {
        at = *timer - 1;

        if (at >= 0)
        {
            *timer = at;
        }
        goto dpad_macro_move_return;
    }
    // _no_move_countdown
    t9 = *timer;
    at = 10;

    if (t9 == 0)
    {
        t9 = at;
    }
    t9 = (t9 < 10);
    *timer = at - t9;

    if ((fp->status_id == 0xD) && !(fp->status_total_tics < 16))         // Walk3 held 16 frames
    {
        *timer = 0;
        t9 = 1;
    }
    // _dpad_move_check
    t4 = 0;

    if ((a0 & 0xC00) == 0)
    {
        goto dpad_move_checked_down;
    }
    at = fp->fkind;

    if ((at == 0x1) || (at == 0x29) || (at == 0x1D) || (at == 0x37) || (at == 0x42))
    {
        // FOX, JFOX, FALCO, WOLF, PEPPY
        if ((a0 & 0x300) == 0)
        {
            goto dpad_move_check_up;
        }
        at = fp->status_id;

        if ((u32)at < 226)
        {
            goto dpad_move_check_up;
        }
        if ((at == 0xE5) || (at == 0xE6) || (at == 0xE3) || (at == 0xE4))
        {
            goto dpad_move_check_special;
        }
        goto dpad_move_check_up;
    }
    else if (at == 0x39)
    {
        // MTWO
        at = fp->status_id;

        if ((at == 0xEA) || (at == 0xED))
        {
            goto dpad_move_check_special;
        }
        goto dpad_move_check_up;
    }
    else if (at == 0x3E)
    {
        // SHEIK
        at = fp->status_id;

        if ((at == 0xE4) || (at == 0xE7))
        {
            goto dpad_move_check_special;
        }
        goto dpad_move_check_up;
    }
    else if ((at == 0x9) || (at == 0x32) || (at == 0x2D))
    {
        // PIKACHU, JPIKA, EPIKA
        at = fp->status_id;

        if ((u32)at < 232)
        {
            goto dpad_move_check_up;
        }
        if (!((u32)at < 238))
        {
            goto dpad_move_check_up;
        }
        if ((a0 & 0x300) != 0)
        {
            goto dpad_move_check_special;
        }
        goto dpad_move_check_up_max;
    }
    else if ((at == 0x41) || (at == 0x46))
    {
        // GOEMON, EBI
        at = fp->status_id;

        if ((at == 0xDF) || (at == 0xE0))
        {
            goto dpad_move_check_up_max;
        }
        goto dpad_move_check_up;
    }
dpad_move_check_up:
    if ((a0 & 0x800) != 0)
    {
        if (fp->ga != nMPKineticsGround)
        {
            t4 += 40;
        }
        else t4 += 80;
    }
    goto dpad_move_check_down;

dpad_move_check_up_max:
    if ((a0 & 0x800) != 0)
    {
        t4 += 80;
    }
dpad_move_check_down:
    if ((a0 & 0x400) != 0)
    {
        t4 += 176;
    }
    if (t9 != 0)
    {
        goto dpad_move_full;
    }
    goto check_for_platform;

dpad_move_check_special:
    if ((a0 & 0x800) != 0)
    {
        if ((a0 & 0x4000) != 0)
        {
            t4 += 40;
        }
        else t4 += 80;
    }
    else if ((a0 & 0x4000) != 0)
    {
        t4 += 216;
    }
    else t4 += 176;

    goto dpad_move_checked_down;

check_for_platform:
    at = fp->status_id;

    if (at == 0x1D)                                 // CrouchIdle
    {
        goto dpad_move_checked_down;
    }
    if (!((u32)at < 37))                            // DamageHigh1
    {
        goto dpad_move_checked_down;
    }
    if (RMX_IP_FLOOR() != 0)
    {
        goto dpad_move_checked_down;
    }
    if ((RMX_IP_PASS() & 0x4000) == 0)          // soft platform
    {
        goto dpad_move_checked_down;
    }
    RMX_IP_CLIFF();

dpad_move_checked_down:
    if (t9 != 0)
    {
        goto dpad_move_full;
    }
    if ((a0 & 0x8000) != 0)
    {
        goto dpad_move_full;
    }
    // _facilitate_walk3
    at = fp->status_id;

    if (!(at < 220))
    {
        goto dpad_move_full;
    }
    if (at == 0x99)                                 // Shield
    {
        goto dpad_move_full;
    }
    if (at != 0xC)                                  // Walk2
    {
        goto dpad_move_partial;
    }
    if (fp->status_total_tics < 3)
    {
        goto dpad_move_partial;
    }
    RMX_IP_TIMER() = 9;
    goto dpad_move_full;

dpad_move_partial:
    if ((a0 & 0x200) != 0)
    {
        t4 -= 10240;
    }
    if ((a0 & 0x100) != 0)
    {
        t4 += 10240;
    }
    RMX_IP_STICK();
    goto dpad_macro_move_return;

dpad_move_full:
    if ((a0 & 0x200) != 0)
    {
        t4 -= 20480;
    }
    if ((a0 & 0x100) != 0)
    {
        t4 += 20480;
    }
    if (((a0 & 0xC000) == 0) && (fp->status_id == 0x12) && (fp->status_total_tics == 10))     // Turn tap
    {
        t4 &= 0xFF;
    }
    RMX_IP_STICK();

dpad_macro_move_return:
    RMX_IP_DONE();
    RMX_IP_SWAP() = 0;

    if (at == 0)
    {
        goto normal;
    }
check_dpad_macros:
    at = RMX_IP_MAP();

    if (at == 0)
    {
        goto normal;
    }
    if (RMX_IP_SINGLE() != 0)
    {
        goto normal;
    }
    if ((RMX_SCENE_CURR == 0x36) && (RMX_IP_DPAD_MENU() != 0x2))
    {
        goto normal;
    }
    // _check_macro_type
    if (at == 2)
    {
        goto dpad_macro_tilt;
    }
    if ((a3 & 0xF00) == 0)
    {
        goto normal;
    }
    if (at == 1)
    {
        t9 = 0x8000;                                // Smash: A
    }
    else if (at == 3)
    {
        t9 = 0x4000;                                // Special: B
    }
    else goto normal;

    // _check_usmash
    if ((a3 & 0x800) != 0)
    {
        at = fp->status_id;

        if ((at == 0xF) || (at == 0x10))            // Dash, Run
        {
            goto add_c_jump;
        }
        if (at == 0x14)                             // JumpSquat
        {
            goto smash_input;
        }
        if (at == 0x99)                             // Shield
        {
            goto add_c_jump;
        }
        if (at == 0x15)                             // ShieldJumpSquat
        {
            goto smash_input;
        }
    }
    // _smash_other
    if ((pl->button_hold & 0xF00) != 0)
    {
        goto normal;
    }
smash_input:
    v1 = a3 | t9;

    if ((a3 & 0x800) != 0)
    {
        t4 = 0x50;
        goto overwrite;
    }
    if ((a3 & 0x400) != 0)
    {
        t4 = 0xB0;
        goto overwrite;
    }
    if ((a3 & 0x200) != 0)
    {
        t4 = 0xB000;
        goto overwrite;
    }
    if ((a3 & 0x100) != 0)
    {
        t4 = 0x5000;
        goto overwrite;
    }
add_c_jump:
    v1 = a3 | 0x8;                                  // C-up: jump
    goto normal;

dpad_macro_tilt:
    if ((a3 & 0xF00) == 0)
    {
        goto normal;
    }
    if ((pl->button_hold & 0xF00) != 0)
    {
        goto normal;
    }
    at = fp->status_id;

    if ((at == 0x99) || (at == 0x98) || (at == 0x9C) || (at == 0x9D))   // Shield, ShieldOn, RollF, RollB
    {
        goto shielded_tilt;
    }
    t4 = 0;

    if ((a3 & 0x800) != 0)
    {
        t4 |= 0x28;
    }
    if ((a3 & 0x400) != 0)
    {
        t4 |= 0xD8;
    }
    if ((a3 & 0x200) != 0)
    {
        t4 |= 0xD800;
    }
    if ((a3 & 0x100) != 0)
    {
        t4 |= 0x2800;
    }
    goto tilt_pressed;

shielded_tilt:
    v1 = a3;

    if ((a3 & 0x800) != 0)
    {
        t4 = 0x35;
        goto overwrite;
    }
    if ((a3 & 0x400) != 0)
    {
        t4 = 0xD8;
        goto tilt_pressed;
    }
    if ((a3 & 0x200) != 0)
    {
        t4 = 0xB000;
        goto overwrite;
    }
    if ((a3 & 0x100) != 0)
    {
        t4 = 0x5000;
        goto overwrite;
    }
    goto normal;

tilt_pressed:
    v1 = a3 | 0x8000;

overwrite:
    RMX_IP_STICK();
    a3 |= 0x8000;

normal:
    *hold = a3;
    *tap = v1;
}

// CharacterSelectDebugMenu.DpadFunctions.dpad_macro_check_held_ (0x80526C10..0x80526CD4), at 0x800E1378: a3 = held mask.
static u16 rmxHPDpadMacroCheckHeld(FTStruct *fp, s32 a3)
{
    s32 port = (s8)fp->player;
    RMX_IP_HELD();

    if ((t7 == 2) || (t7 == 4))
    {
        return a3;
    }
    if ((RMX_SCENE_CURR == 0x36) && (RMX_IP_DPAD_MENU() != 0x2))
    {
        return a3;
    }
    // _check_macro_type
    t7 = RMX_IP_MAP();

    if (t7 == 0)
    {
        return a3;
    }
    if (t7 == 3)
    {
        t7 = 0x4000;
    }
    else
    {
        if (RMX_IP_CHARGE() == 0)
        {
            return a3;
        }
        if (t7 == 1)
        {
            t7 = 0x8000;
        }
        else return a3;
    }
    // _check_dpad
    if ((a3 & 0xF00) != 0)
    {
        a3 |= t7;
    }
    return a3;
}

// Training.shield_break_mode_ (0x804E3304..0x804E34B4), at 0x800E142C in place of `sh a3, 0(v0)`:
// a2 = fp, v0 = pl, a3 = held mask. Ends with the held mask stored (original line 1).
static void rmxHPShieldBreakMode(FTStruct *fp, FTPlayerInput *pl, s32 a3)
{
    u8 *t3;
    s32 at, v1, t7;
    s16 *t7p;
    f32 stun;

    v1 = (s32)RMX_SCENE_CURR - 0x36;                // asm: addiu v1, v1, -0x36; bnez

    if (v1 != 0)
    {
        goto original;
    }
    v1 = RMX_IP_SHIELD_MODE();

    if (v1 == 0)
    {
        goto original;
    }
    v1 -= 2;

    if (v1 == 0)
    {
        RMX_IP_SHIELD() = 0x37;                   // infinite: force max shield
        goto force_shield;
    }
    // _shield_break_mode
    t3 = RMX_IP_SHIELD_STATE();
    at = *t3;

    if (at == 0)
    {
        goto shielding;
    }
    if (at == 1)
    {
        goto in_shield_stun;
    }
    v1 = 3;

    if (at == 3)
    {
        goto end_oos;
    }
oos:
    t7 = 2;

    if (at == t7)
    {
        t7 = 3;
    }
    a3 = RMX_IP_OOS();

    if ((a3 == 6) || (a3 == 7))                     // DSP, NAir: wait for the end of jumpsquat
    {
        if (fp->status_id == 0x15)                  // ShieldJumpSquat
        {
            a3 = RMX_IP_BEND();

            if (fp->status_total_tics != a3)
            {
                t7 = 2;
            }
        }
    }
    // _oos_input
    *t3 = t7;
    t7 = RMX_IP_OOS() << 2;

    if (*t3 == v1)
    {
        t7 += 48;                                   // oos_inputs_frame_2 - oos_inputs_frame_1
    }
    t7p = RMX_IP_OOS_ONE();
    a3 = t7p[0];
    pl->button_tap = a3;
    RMX_IP_OOS_STICK();
    pl->button_release = 0x2000;
    goto original;

end_oos:
    *t3 = 0;
    t7p = RMX_IP_OOS_TWO();
    a3 = t7p[0];
    pl->button_release = a3;
    RMX_IP_OOS_STICK();
    goto force_shield;

shielding:
    if (fp->status_id == 0x9B)                      // ShieldStun
    {
        *t3 = 1;
        goto force_shield;
    }
    RMX_IP_SHIELD() = 0x37;
    goto force_shield;

in_shield_stun:
    if (fp->status_id != 0x9B)
    {
        *t3 = 0;
        goto original;
    }
    stun = RMX_IP_STUN() - 1.0F;
    v1 = RMX_IP_STUN_TEST();                              // mfc1 + blez: the float's bits

    if (v1 <= 0)
    {
        at = 0x3F800000;                            // at still holds 1.0F's bits at _oos
        goto oos;
    }
force_shield:
    a3 = 0x2000;                                    // Z

original:
    pl->button_hold = a3;
}

// CharacterSelectDebugMenu.PoisonDmg.apply_damage (0x80527670..0x8052781C), entered when damage_heal is 0.
// Returns 0: on to Poison._poison_check; 1: Heal ("anti venom", v1 = 2, back at 0x800E1828); 2: damage applied (0x800E1850).
static s32 rmxHPPoisonDmgApply(FTStruct *fp)
{
    s32 t5, t6, at;

    t5 = gSCManagerBattleState->time_passed;

    if (t5 == 0)
    {
        return 0;
    }
    t6 = RMX_IP_SPEED();

    if (t6 != 0)
    {
        if (RMX_IP_EXTRA() != 0)
        {
            return 0;
        }
        if ((t6 == 9) || (t6 == 11))
        {
            t5 = ((u32)(t5 & 0x7F) < 3) ^ 1;
        }
    }
    if ((t5 & 0x7F) != 0)
    {
        return 0;
    }
    if (fp->star_invincible_tics != 0)
    {
        return 0;
    }
    if (fp->status_id < 10)                         // respawning
    {
        return 0;
    }
    t6 = RMX_IP_POISON();

    if (t6 == 0)
    {
        return 0;
    }
    if (RMX_IP_STAMINA())                           // Stamina
    {
        if (RMX_IP_DEAD())
        {
            return 0;
        }
    }
    // _check_type
    if (t6 == 0x4)
    {
        return 1;
    }
    if (RMX_IP_CLOAK_CSS() != 0)
    {
        return 0;
    }
    if (t6 == 0x1)
    {
        t6 = 1;
    }
    else if (t6 == 0x2)
    {
        t6 = 2;
    }
    else if (t6 == 0x3)
    {
        t6 = 4;
    }
    else return 0;

    // _apply_damage
    t5 = fp->percent_damage + t6;

    if (!((u32)t5 < 1000))
    {
        t5 = 999;
    }
    if (RMX_IP_STAMINA())
    {
        at = RMX_IP_HP();

        if ((at == t5) || !(t5 < at))
        {
            t5 = at;
        }
    }
    fp->percent_damage = t5;

    return 2;
}

// Poison.poison_hook._poison_check (0x80516750..0x8051698C; the _ko block 0x805168C0..0x80516904 is unreachable).
// Returns 0: back at 0x800E18C8; 2: damage applied, back at 0x800E1850.
static s32 rmxHPPoisonCheck(FTStruct *fp)
{
    s32 *entry;
    u32 *gfx;
    s32 t7, at;
    s16 timer = RMX_MATCH_TIMER;                    // read first (nothing below writes it): keeps lui/lh together

    entry = RMX_IP_ROW();
    t7 = entry[0];

    if (t7 == 0)
    {
        return 0;
    }
    t7 -= 1;

    if (RMX_IP_CLOAK() != 0)
    {
        return 0;
    }
    entry[0] = t7;

    if (t7 == 0)
    {
        gfx = &RMX_IP_OVERRIDE();

        if (*gfx == 121)
        {
            *gfx = 0;
            return 0;
        }
    }
    // _poison_continue
    if ((timer & 0x1F) != 0)
    {
        return 0;
    }
    if (fp->invincible_tics != 0)
    {
        return 0;
    }
    if (fp->star_invincible_tics != 0)
    {
        return 0;
    }
    if (fp->status_id < 10)                         // respawning: clear the poison and its overlay
    {
        entry[0] = 0;
        RMX_IP_OVERRIDE() = 0;
        return 0;
    }
    // _poison_continue_2
    t7 = fp->percent_damage + entry[1];

    if ((RMX_SCENE_CURR == 22) && (RMX_IP_STAMINA()))
    {
        if (RMX_IP_DEAD())
        {
            return 0;
        }
        at = RMX_IP_HP();

        if (at < t7)
        {
            t7 = at;
        }
    }
    // _continue
    fp->percent_damage = t7;
    gfx = &RMX_IP_OVERRIDE();

    if (*gfx == 0)
    {
        *gfx = 121;
        RMX_IP_ACID();
    }
    func_800269C0_275C0(28);

    return 2;
}

static void rmxHPProcessInput(GObj *fighter_gobj, FTStruct *this_fp)
{
    FTPlayerInput *pl = &this_fp->input.pl;
    FTComputerInput *cp;
    SYController *controller;
    u16 button_tap_mask;
    u16 button_hold;
    u16 button_hold_com;
    u16 button_hold_out;

    pl->stick_prev.x = pl->stick_range.x;
    pl->stick_prev.y = pl->stick_range.y;

    switch (this_fp->pkind)
    {
    case nFTPlayerKindMan:
        RMX_IP_CONTROLLER();
        RMX_IP_BUTTONS();

        pl->stick_range.x = controller->stick_range.x;
        pl->stick_range.y = controller->stick_range.y;

        if (button_hold & R_TRIG)
        {
            if (RMX_IP_R_MODE() == 0)
            {
                button_hold |= (A_BUTTON | Z_TRIG);
            }
            else button_hold |= (A_BUTTON | L_TRIG);
        }

        button_tap_mask = (button_hold ^ pl->button_hold) & button_hold;

        button_hold_out = button_hold;
        RMX_IP_PRESS();

        pl->button_tap = (this_fp->hitlag_tics != 0) ? pl->button_tap | button_tap_mask : button_tap_mask;

        button_tap_mask = RMX_IP_RELEASE();

        pl->button_release = (this_fp->hitlag_tics != 0) ? pl->button_release | button_tap_mask : button_tap_mask;

        pl->button_hold = rmxHPDpadMacroCheckHeld(this_fp, button_hold_out);
        break;

    case nFTPlayerKindCom:
        ftComputerProcessAll(fighter_gobj);
        goto next;

    case nFTPlayerKindKey:
    case nFTPlayerKindGameKey:
        ftKeyProcessKeyEvents(fighter_gobj);

    next:
        cp = &this_fp->input.cp;
        RMX_IP_DISPLAY();

        if (button_hold_com & R_TRIG)
        {
            button_hold_com |= (A_BUTTON | Z_TRIG);
        }
        pl->stick_range.x = cp->stick_range.x;
        pl->stick_range.y = cp->stick_range.y;

        button_tap_mask = (button_hold_com ^ pl->button_hold) & button_hold_com;

        pl->button_tap = (this_fp->hitlag_tics != 0) ? pl->button_tap | button_tap_mask : button_tap_mask;

        button_tap_mask = (button_hold_com ^ pl->button_hold) & pl->button_hold;

        pl->button_release = (this_fp->hitlag_tics != 0) ? pl->button_release | button_tap_mask : button_tap_mask;

        RMX_IP_TRAINING();
        break;
    }
    if (this_fp->input.pl.stick_range.x > I_CONTROLLER_RANGE_MAX)
    {
        this_fp->input.pl.stick_range.x = I_CONTROLLER_RANGE_MAX;
    }
    if (this_fp->input.pl.stick_range.x < -I_CONTROLLER_RANGE_MAX)
    {
        this_fp->input.pl.stick_range.x = -I_CONTROLLER_RANGE_MAX;
    }
    if (this_fp->input.pl.stick_range.y > I_CONTROLLER_RANGE_MAX)
    {
        this_fp->input.pl.stick_range.y = I_CONTROLLER_RANGE_MAX;
    }
    if (this_fp->input.pl.stick_range.y < -I_CONTROLLER_RANGE_MAX)
    {
        this_fp->input.pl.stick_range.y = -I_CONTROLLER_RANGE_MAX;
    }
    if (gSCManagerBackupData.error_flags & LBBACKUP_ERROR_HALFSTICKRANGE)
    {
        this_fp->input.pl.stick_range.x *= 0.5F;
        this_fp->input.pl.stick_range.y *= 0.5F;
    }
    if (this_fp->input.pl.stick_range.x >= 20)
    {
        if (this_fp->input.pl.stick_prev.x >= 20)
        {
            this_fp->tap_stick_x++, this_fp->hold_stick_x++;
        }
        else this_fp->tap_stick_x = this_fp->hold_stick_x = 1;
    }
    else if (this_fp->input.pl.stick_range.x <= -20)
    {
        if (this_fp->input.pl.stick_prev.x <= -20)
        {
            this_fp->tap_stick_x++, this_fp->hold_stick_x++;
        }
        else this_fp->tap_stick_x = this_fp->hold_stick_x = 1;
    }
    else this_fp->tap_stick_x = this_fp->hold_stick_x = FTINPUT_STICKBUFFER_TICS_MAX;

    if (this_fp->tap_stick_x > FTINPUT_STICKBUFFER_TICS_MAX)
    {
        this_fp->tap_stick_x = FTINPUT_STICKBUFFER_TICS_MAX;
    }
    if (this_fp->hold_stick_x > FTINPUT_STICKBUFFER_TICS_MAX)
    {
        this_fp->hold_stick_x = FTINPUT_STICKBUFFER_TICS_MAX;
    }
    if (this_fp->input.pl.stick_range.y >= 20)
    {
        if (this_fp->input.pl.stick_prev.y >= 20)
        {
            this_fp->tap_stick_y++, this_fp->hold_stick_y++;
        }
        else this_fp->tap_stick_y = this_fp->hold_stick_y = 1;
    }
    else if (this_fp->input.pl.stick_range.y <= -20)
    {
        if (this_fp->input.pl.stick_prev.y <= -20)
        {
            this_fp->tap_stick_y++, this_fp->hold_stick_y++;
        }
        else this_fp->tap_stick_y = this_fp->hold_stick_y = 1;
    }
    else this_fp->tap_stick_y = this_fp->hold_stick_y = FTINPUT_STICKBUFFER_TICS_MAX;

    if (this_fp->tap_stick_y > FTINPUT_STICKBUFFER_TICS_MAX)
    {
        this_fp->tap_stick_y = FTINPUT_STICKBUFFER_TICS_MAX;
    }
    if (this_fp->hold_stick_y > FTINPUT_STICKBUFFER_TICS_MAX)
    {
        this_fp->hold_stick_y = FTINPUT_STICKBUFFER_TICS_MAX;
    }
}

static void rmxHPProcessJostle(GObj *fighter_gobj, FTStruct *this_fp)
{
    FTStruct *other_fp;
    FTAttributes *this_attr;
    FTAttributes *other_attr;
    GObj *other_gobj;
    f32 jostle_dist_x;
    f32 dist_z;
    sb32 is_check_self;
    sb32 is_jostle = FALSE;
    f32 this_jostle;

    this_fp->physics.vel_jostle_x = this_fp->physics.vel_jostle_z = 0.0F;

    if ((this_fp->ga == nMPKineticsGround) && !(this_fp->is_jostle_ignore))
    {
        other_gobj = gGCCommonLinks[nGCCommonLinkIDFighter];

        is_check_self = FALSE;

        while (other_gobj != NULL)
        {
            other_fp = ftGetStruct(other_gobj);

            if ((fighter_gobj != other_gobj) && (other_fp->capture_gobj == NULL))
            {
                if ((other_fp->ga == nMPKineticsGround) && (this_fp->coll_data.floor_line_id == other_fp->coll_data.floor_line_id))
                {
                    this_attr = this_fp->attr;
                    other_attr = other_fp->attr;

                    this_jostle = this_fp->attr->jostle_width;

                    jostle_dist_x = (DObjGetStruct(fighter_gobj)->translate.vec.f.x + (this_attr->jostle_x * this_fp->lr)) - (DObjGetStruct(other_gobj)->translate.vec.f.x + (other_attr->jostle_x * other_fp->lr));

                    if (ABS(jostle_dist_x) < (this_jostle + other_attr->jostle_width))
                    {
                        is_jostle = TRUE;

                        if (jostle_dist_x == 0.0F)
                        {
                            this_fp->physics.vel_jostle_x += (6.75F * ((is_check_self != FALSE) ? -1 : 1));
                        }
                        else this_fp->physics.vel_jostle_x += (6.75F * ((jostle_dist_x < 0.0F) ? -1 : 1));

                        dist_z = DObjGetStruct(fighter_gobj)->translate.vec.f.z - DObjGetStruct(other_gobj)->translate.vec.f.z;

                        if (dist_z == 0.0F)
                        {
                            if (jostle_dist_x == 0.0F)
                            {
                                this_fp->physics.vel_jostle_z += (3.0F * ((is_check_self != FALSE) ? -1 : 1));
                            }
                            else this_fp->physics.vel_jostle_z += (3.0F * ((jostle_dist_x < 0.0F) ? 1 : -1));
                        }
                        else this_fp->physics.vel_jostle_z += (3.0F * ((dist_z < 0.0F) ? -1 : 1));
                    }
                }
            }
            else is_check_self = TRUE;

            other_gobj = other_gobj->link_next;
        }
        if ((is_jostle == FALSE) && (DObjGetStruct(fighter_gobj)->translate.vec.f.z != 0.0F))
        {
            this_fp->physics.vel_jostle_z = ((DObjGetStruct(fighter_gobj)->translate.vec.f.z < 0.0F) ? +1 : -1) * 3.0F;
        }
    }
}

static void rmxHPSonicTeleportCancel(GObj *fighter_gobj, FTStruct *this_fp)
{
    volatile u32 frame_pad[10];

    frame_pad[0] = 0;

    if ((this_fp->fkind == 0x3D) && !(this_fp->input.pl.stick_range.y < 40) &&
        (this_fp->input.pl.button_tap & 0x4000) &&
        (RMX_IP_COLLISION() & 0xF0))
    {
        RMX_IP_CANCEL();
    }
    else RMX_IP_UPDATE();
}

// 0x800E1260
void rmxHP_ftMainProcUpdateInterrupt(GObj *fighter_gobj)
{
    FTStruct *this_fp = ftGetStruct(fighter_gobj);
    s32 damage_heal;
    s32 poison;
    sb32 is_hitstun;

    if (!(this_fp->is_control_disable))
    {
        this_fp->status_total_tics++;
    }
    if (!(this_fp->is_control_disable))
    {
        rmxHPProcessInput(fighter_gobj, this_fp);
    }
    if (this_fp->tics_since_last_z < FTINPUT_ZTRIGLAST_TICS_MAX)
    {
        this_fp->tics_since_last_z++;
    }
    if (this_fp->input.pl.button_tap & this_fp->input.button_mask_z)
    {
        this_fp->tics_since_last_z = 0;
    }
    if (this_fp->hitlag_tics != 0)
    {
        this_fp->hitlag_tics--;

        if (this_fp->hitlag_tics == 0)
        {
            this_fp->is_knockback_paused = FALSE;

            if (this_fp->proc_lagend != NULL)
            {
                RMX_IP_LAGEND();
            }
        }
    }
    this_fp->is_events_forward = TRUE;

    if (this_fp->hitlag_tics == 0)
    {
        ftMainPlayAnimEventsAll(fighter_gobj);
    }
    ftMainRunUpdateColAnim(fighter_gobj);

    if (this_fp->intangible_tics != 0)
    {
        this_fp->intangible_tics--;

        if (this_fp->intangible_tics == 0)
        {
            this_fp->special_hitstatus = (this_fp->invincible_tics != FALSE) ? nGMHitStatusInvincible : nGMHitStatusNormal;

            if (this_fp->colanim.colanim_id == 0xA)
            {
                ftParamResetStatUpdateColAnim(fighter_gobj);
            }
        }
    }
    if (this_fp->invincible_tics != 0)
    {
        this_fp->invincible_tics--;

        if ((this_fp->invincible_tics == 0) && (this_fp->intangible_tics == 0))
        {
            this_fp->special_hitstatus = nGMHitStatusNormal;

            if (this_fp->colanim.colanim_id == 0xA)
            {
                ftParamResetStatUpdateColAnim(fighter_gobj);
            }
        }
    }
    if (this_fp->star_invincible_tics != 0)
    {
        this_fp->star_invincible_tics--;

        if (this_fp->star_invincible_tics == 0)
        {
            this_fp->star_hitstatus = nGMHitStatusNormal;

            if (this_fp->colanim.colanim_id == 0x4A)
            {
                ftParamResetStatUpdateColAnim(fighter_gobj);
            }
        }
        else if (this_fp->star_invincible_tics == ITSTAR_WARN_BEGIN_FRAME)
        {
            ftParamTryUpdateItemMusic();
        }
    }
    damage_heal = this_fp->damage_heal;

    if (damage_heal == 0)
    {
        poison = rmxHPPoisonDmgApply(this_fp);

        if (poison == 1)
        {
            damage_heal = 2;
            goto heal;
        }
        if (poison == 0)
        {
            poison = rmxHPPoisonCheck(this_fp);
        }
        if (poison == 0)
        {
            goto item_check;
        }
        goto stock_damage;
    }
heal:
    this_fp->damage_heal = damage_heal - 1;

    if (this_fp->percent_damage != 0)
    {
        this_fp->percent_damage--;

        func_800269C0_275C0(nSYAudioFGMPlayerHeal);

    stock_damage:
        gSCManagerBattleState->players[this_fp->player].stock_damage_all = this_fp->percent_damage;
    }
    if (this_fp->percent_damage == 0)
    {
        this_fp->damage_heal = 0;
    }
    if ((this_fp->damage_heal == 0) && (this_fp->colanim.colanim_id == 0x9))
    {
        ftParamResetStatUpdateColAnim(fighter_gobj);
    }
item_check:
    if ((this_fp->item_gobj != NULL) && (this_fp->status_id != nFTCommonStatusLightGet) && (itGetStruct(this_fp->item_gobj)->kind == nITKindHammer))
    {
        ftHammerUpdateStats(fighter_gobj);
    }
    if (this_fp->shuffle_tics != 0)
    {
        this_fp->shuffle_tics--;

        this_fp->shuffle_frame_index++;

        if (this_fp->shuffle_frame_index == this_fp->shuffle_index_max)
        {
            this_fp->shuffle_frame_index = 0;
        }
    }
    if (this_fp->proc_passive != NULL)
    {
        RMX_IP_PASSIVE();
    }
    if (this_fp->hitlag_tics == 0)
    {
        if ((this_fp->playertag_wait > 1) && !(this_fp->is_control_disable))
        {
            this_fp->playertag_wait--;
        }
        if (this_fp->proc_update != NULL)
        {
            rmxHPSonicTeleportCancel(fighter_gobj, this_fp);
        }
        if (this_fp->proc_interrupt != NULL)
        {
            RMX_IP_INTERRUPT();
        }
        is_hitstun = this_fp->is_hitstun;

        if (RMX_IP_IMPROVED() != 0)
        {
            RMX_IP_COMBO();
            u16 action = RMX_IP_ACTION();
            u16 entry = *table;

            if (RMX_IP_TECH() != 0)
            {
                RMX_IP_PREFIX();
                entry = *table;
            }
            do
            {
                table++;

                if (action == entry)
                {
                    goto overwrite_flag;
                }
                entry = *table;
            }
            while (entry != 0);

            if ((RMX_IP_KB() != 0) && (RMX_IP_HITSTUN() != 0))
            {
            overwrite_flag:
                is_hitstun = 1;
            }
        }
        if (!(is_hitstun))
        {
            gSCManagerBattleState->players[this_fp->player].combo_damage_foe = 0;
            gSCManagerBattleState->players[this_fp->player].combo_count_foe = 0;
        }
        rmxHPProcessJostle(fighter_gobj, this_fp);
    }
    this_fp->coll_data.vel_push.x = this_fp->coll_data.vel_push.y = this_fp->coll_data.vel_push.z = 0.0F;
}
