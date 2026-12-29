/* Native homes for the verified interrupt parent. D-pad movement uses the
 * delayed sample before the display and single-button filter. The same donor
 * helper then runs the press mapping after the tap mask is available. */
#ifdef PORT
#include <ft/ftremix/ftremixhooks.h>
#include <ft/ftremix/ftremixdpadmenu.h>
#include <gm/gmremixpanel.h>
#include <gm/gmremixtoggle.h>
#include <gm/gmremixstamina.h>
#include <it/itremix/itremixcloakingdevice.h>
#include <sc/sc1pmode/sc1ptrainingremixsbm.h>
#include "remix/remix_training.h"

#define RMX_SCENE_CURR (gSCManagerSceneData.scene_curr)
#define RMX_MATCH_TIMER (*(u16 *)rb_expose_addr__ft_ftremix_ftremixpoison__sFTRemixPoisonTimer())

extern void *rb_expose_addr__ft_ftremix_ftremixpoison__sFTRemixPoisonTimer(void);
extern void *rb_expose_addr__ft_ftremix_ftremixdpad__sFTRemixDpadControlSamples(void);
extern void *srd_home_rmxDpadMoveTimer(void);
extern void *srd_home_rmxTrainingPlayerShieldStatus(void);
extern void *srd_home_rmxTrainingOosInputsFrame1(void);
extern void *srd_home_rmxTrainingOosInputsFrame2(void);
extern void *srd_home_rmxPoisonPoisonedPlayers(void);
extern void *srd_home_rmxGfxOverrideTable(void);
extern void *srd_home_rmxComboActionTable(void);
extern void *srd_home_rmxComboActionTableTechChase(void);

static inline s32 srdIPPanel(s32 option, s32 player)
{
    return (unsigned)player < GMCOMMON_PLAYERS_MAX ? gmRemixPanelGet(option, player) : 0;
}

static inline void srdIPStick(FTPlayerInput *pl, u16 packed)
{
    pl->stick_range.x = (s8)(packed >> 8);
    pl->stick_range.y = (s8)packed;
}

static void rmxHPDpadMacroCheck(FTStruct *, FTPlayerInput *, SYController *, u16 *, u16 *, sb32);

static inline SYController *srdIPSample(FTStruct *fp, SYController *input)
{
    s32 mode = srdIPPanel(REMIX_PANEL_DPAD_CONTROL, fp->player);
    SYController *delayed = ftRemixInputDelayController(fp, input);
    SYController *sample;
    FTPlayerInput stick;
    u16 physical, held, tap;

    if (mode == 0) return delayed;
    sample = (SYController *)rb_expose_addr__ft_ftremix_ftremixdpad__sFTRemixDpadControlSamples() + fp->player;
    *sample = *delayed;
    physical = delayed->button_hold & 0x0F00;

    /* Some callers have already exchanged the axes and D-pad bits globally.
     * Preserve the delayed sample and feed only the physical pad to movement. */
    if (mode & 1)
    {
        u16 mapped = 0;
        if (delayed->stick_range.x >= 40) mapped |= R_JPAD;
        if (delayed->stick_range.x <= -40) mapped |= L_JPAD;
        if (delayed->stick_range.y >= 30) mapped |= U_JPAD;
        if (delayed->stick_range.y <= -30) mapped |= D_JPAD;
        if (ftRemixDpadMenuHasSwappedController()) physical = mapped;
        else sample->button_hold = (sample->button_hold & ~0x0F00) | mapped;
    }
    if (sample->button_hold & R_TRIG)
        sample->button_hold = (sample->button_hold & ~R_TRIG) | A_BUTTON | L_TRIG;
    /* Use the donor's direct D-pad branch with the physical buttons. This
     * preserves simultaneous opposing directions, even in Stick Swap mode. */
    held = (sample->button_hold & ~0x0F00) | physical;
    tap = sample->button_tap;
    stick = fp->input.pl;
    stick.stick_range.x = mode == 4 ? sample->stick_range.x : 0;
    stick.stick_range.y = mode == 4 ? sample->stick_range.y : 0;
    rmxHPDpadMacroCheck(fp, &stick, sample, &held, &tap, TRUE);
    sample->stick_range.x = stick.stick_range.x;
    sample->stick_range.y = stick.stick_range.y;
    return sample;
}

static inline u16 srdIPButtons(FTStruct *fp, SYController *sample)
{
    u16 held = sample->button_hold;
    u16 tap = sample->button_tap;

    ftRemixInputDisplayUpdate(fp, held, sample->stick_range.x, sample->stick_range.y);
    ftRemixSingleButtonModeFilter(&held, &tap, sc1PTrainingRemixGetSingleButtonGate());
    return held;
}

/* Two separately homed 48-byte tables are adjacent only in the ROM. */
static inline s16 *srdIPOos(unsigned offset)
{
    void *base = offset < 48 ? srd_home_rmxTrainingOosInputsFrame1() : srd_home_rmxTrainingOosInputsFrame2();
    return (s16 *)base + (offset % 48) / 2;
}

/* The five tech-chase entries fall through to the 23-entry base table.
 * Join the two read-only arrays on this call's stack. */
static inline u16 *srdIPCombo(u16 *out, const u16 *base)
{
    u16 *prefix = (u16 *)srd_home_rmxComboActionTableTechChase();
    int i;

    for (i = 0; i < 5; i++) out[i] = prefix[i];
    for (i = 0; i < 23; i++) out[i + 5] = base[i];
    return out;
}

static inline u32 srdIPHitFlags(FTStruct *fp)
{
    unsigned i, j;
    u32 flags = 0;

    for (i = 0; i < ARRAY_COUNT(fp->attack_colls); i++)
    {
        FTAttackColl *coll = &fp->attack_colls[i];
        if (!coll->attack_state) continue;
        for (j = 0; j < ARRAY_COUNT(coll->attack_records); j++)
        {
            GMAttackRecord *record = &coll->attack_records[j];
            if (record->victim_flags.is_interact_hurt) flags |= 0x80;
            if (record->victim_flags.is_interact_shield) flags |= 0x40;
            if (record->victim_flags.is_interact_reflect) flags |= 0x20;
            if (record->victim_flags.is_interact_absorb) flags |= 0x10;
        }
    }
    return flags;
}

#define RMX_IP_DONE() if (movement) return; at = swap_flag
#define RMX_IP_ARGS() FTPlayerInput *pl, SYController *controller, u16 *hold, u16 *tap, sb32 movement
#define RMX_IP_MODE() s32 swap_flag = 0; at = srdIPPanel(REMIX_PANEL_DPAD_CONTROL, port); if (movement) at = 2; else { if (at == 2 || at == 4) return; at = 0; }
#define RMX_IP_SWAP() swap_flag
#define RMX_IP_TIMER() ((s32 *)srd_home_rmxDpadMoveTimer())[port]
#define RMX_IP_FLOOR() fp->coll_data.floor_dist
#define RMX_IP_PASS() fp->coll_data.floor_flags
#define RMX_IP_CLIFF() fp->coll_data.floor_flags = (fp->coll_data.floor_flags & ~0xFFFF) | MAP_VERTEX_COLL_CLIFF
#define RMX_IP_STICK() srdIPStick(pl, t4)
#define RMX_IP_MAP() srdIPPanel(REMIX_PANEL_DPAD_FUNCTIONS, port)
#define RMX_IP_SINGLE() gmRemixToggle(single_button_mode)
#define RMX_IP_DPAD_MENU() remix_training_get(REMIX_TRAINING_DPAD)
#define RMX_IP_HELD() s32 t7 = srdIPPanel(REMIX_PANEL_DPAD_CONTROL, port)
#define RMX_IP_CHARGE() gmRemixToggle(charged_smashes)
#define RMX_IP_SHIELD_MODE() remix_training_get(REMIX_TRAINING_SHIELD_BREAK)
#define RMX_IP_SHIELD() fp->shield_health
#define RMX_IP_SHIELD_STATE() &((u8 *)srd_home_rmxTrainingPlayerShieldStatus())[fp->player]
#define RMX_IP_OOS_TWO() srdIPOos(48 + (remix_training_get(REMIX_TRAINING_OOS) << 2))
#define RMX_IP_OOS_ONE() srdIPOos(t7)
#define RMX_IP_OOS() remix_training_get(REMIX_TRAINING_OOS)
#define RMX_IP_BEND() fp->attr->kneebend_anim_length
#define RMX_IP_OOS_STICK() srdIPStick(pl, (u16)t7p[1])
#define RMX_IP_STUN() fp->status_vars.common.guard.setoff_frames
#define RMX_IP_STUN_TEST() (stun > 0.0F)
#define RMX_IP_SPEED() gmRemixToggle(game_speed)
#define RMX_IP_EXTRA() ftRemixSpeedIsAdditionalAdvance()
#define RMX_IP_POISON() srdIPPanel(REMIX_PANEL_POISON_DAMAGE, fp->player)
#define RMX_IP_CLOAK_CSS() itRemixCloakingDeviceIsCloaked(fp->player)
#define RMX_IP_HP() gmRemixStaminaGetTotalHP()
#define RMX_IP_STAMINA() gmRemixStaminaIsActive()
#define RMX_IP_DEAD() gmRemixStaminaIsDefeated(fp->player)
#define RMX_IP_ROW() ((s32 *)srd_home_rmxPoisonPoisonedPlayers() + fp->player * 3)
#define RMX_IP_CLOAK() itRemixCloakingDeviceIsCloaked(fp->player)
#define RMX_IP_OVERRIDE() ((u32 *)srd_home_rmxGfxOverrideTable())[fp->player]
#define RMX_IP_ACID() ftRemixPoisonSetEffectScript(fp) /* the script only, as the N64's store below does */
#define RMX_IP_CONTROLLER() controller = srdIPSample(this_fp, this_fp->input.controller)
#define RMX_IP_BUTTONS() button_hold = srdIPButtons(this_fp, controller)
#define RMX_IP_R_MODE() srdIPPanel(REMIX_PANEL_DPAD_CONTROL, this_fp->player)
#define RMX_IP_PRESS() rmxHPDpadMacroCheck(this_fp, pl, controller, &button_hold_out, &button_tap_mask, FALSE)
#define RMX_IP_RELEASE() (button_hold_out ^ pl->button_hold) & pl->button_hold
#define RMX_IP_DISPLAY() ftRemixInputDisplayUpdate(this_fp, cp->button_inputs, cp->stick_range.x, cp->stick_range.y); button_hold_com = cp->button_inputs
#define RMX_IP_TRAINING() do { if (gSCManagerBattleState && gSCManagerBattleState->game_type == nSCBattleGameTypeTraining && this_fp->pkind == nFTPlayerKindCom && (unsigned)this_fp->player < GMCOMMON_PLAYERS_MAX) rmxHPShieldBreakMode(this_fp, pl, button_hold_com); else pl->button_hold = button_hold_com; } while (0)
#define RMX_IP_COLLISION() srdIPHitFlags(this_fp)
#define RMX_IP_CANCEL() ftRemixSSonicUSPInterruptPatch(fighter_gobj, this_fp->proc_update)
#define RMX_IP_UPDATE() this_fp->proc_update(fighter_gobj)
#define RMX_IP_IMPROVED() gmRemixToggle(improved_combo_meter)
#define RMX_IP_COMBO() u16 *table = (u16 *)srd_home_rmxComboActionTable(); u16 joined[28]
#define RMX_IP_ACTION() ((u16)this_fp->status_id)
#define RMX_IP_TECH() gmRemixToggle(tech_chase_combo_meter)
#define RMX_IP_PREFIX() table = srdIPCombo(joined, table)
#define RMX_IP_KB() this_fp->damage_knockback_stack
#define RMX_IP_HITSTUN() ((u16)this_fp->status_vars.common.damage.hitstun_tics)
#define RMX_IP_LAGEND() this_fp->proc_lagend(fighter_gobj)
#define RMX_IP_PASSIVE() this_fp->proc_passive(fighter_gobj)
#define RMX_IP_INTERRUPT() this_fp->proc_interrupt(fighter_gobj)
#else
#define RMX_IP_MATCH_CLOCK() (*(s16*)((u8*)&gGRCommonStruct + 8))
#define RMX_IP_DONE() at = rmxDpadStickSwapFlag
#define RMX_IP_ARGS() FTPlayerInput *pl, SYController *controller, u16 *hold, u16 *tap
#define RMX_IP_MODE() at = rmxDpadControlsTable[port]
#define RMX_IP_SWAP() rmxDpadStickSwapFlag
#define RMX_IP_TIMER() rmxDpadMoveTimer[port]
#define RMX_IP_FLOOR() RMX_S16(fp, 0xF0)
#define RMX_IP_PASS() RMX_S16(fp, 0xF6)
#define RMX_IP_CLIFF() RMX_U16(fp, 0xF6) = 0x8000
#define RMX_IP_STICK() RMX_U16(fp, 0x1C2) = t4
#define RMX_IP_MAP() rmxDpadMacroTable[port]
#define RMX_IP_SINGLE() rmxToggleEntrySingleButtonMode[1]
#define RMX_IP_DPAD_MENU() rmxTrainingEntryDpadMenu[1]
#define RMX_IP_HELD() s32 t7 = rmxDpadControlsTable[port]
#define RMX_IP_CHARGE() rmxToggleEntryChargedSmashes[1]
#define RMX_IP_SHIELD_MODE() rmxTrainingEntryShieldBreakMode[1]
#define RMX_IP_SHIELD() RMX_S32(fp, 0x34)
#define RMX_IP_SHIELD_STATE() &rmxTrainingPlayerShieldStatus[fp->player]
#define RMX_IP_OOS_TWO() (s16*)((u8*)rmxTrainingOosInputsFrame2 + (rmxTrainingEntryOosOption[1] << 2))
#define RMX_IP_OOS_ONE() (s16*)((u8*)rmxTrainingOosInputsFrame1 + t7)
#define RMX_IP_OOS() rmxTrainingEntryOosOption[1]
#define RMX_IP_BEND() *(f32*)((u8*)fp->attr + 0x34)
#define RMX_IP_OOS_STICK() RMX_U16(pl, 6) = t7p[1]
#define RMX_IP_STUN() *(f32*)((u8*)fp + 0xB34)
#define RMX_IP_STUN_TEST() *(s32*)&stun
#define RMX_IP_SPEED() rmxToggleEntryGameSpeed[1]
#define RMX_IP_EXTRA() rmxSpeedAdditionalAdvance
#define RMX_IP_POISON() rmxPoisonDmgStateTable[(s8)fp->player]
#define RMX_IP_CLOAK_CSS() rmxCloakedPlayers[(s8)fp->player]
#define RMX_IP_HP() rmxStaminaTotalHP
#define RMX_IP_STAMINA() RMX_VS_MODE == 5
#define RMX_IP_DEAD() gSCManagerBattleState->players[(s8)fp->player].stock_count < 0
#define RMX_IP_ROW() &rmxPoisonPoisonedPlayers[fp->player * 4]
#define RMX_IP_CLOAK() rmxCloakedPlayers[fp->player]
#define RMX_IP_OVERRIDE() rmxGfxOverrideTable[fp->player]
#define RMX_IP_ACID() RMX_S32(fp, 0xA28) = (s32)rmxGfxDoomAcid
#define RMX_IP_CONTROLLER() controller = this_fp->input.controller
#define RMX_IP_BUTTONS() button_hold = controller->button_hold
#define RMX_IP_R_MODE() rmxDpadControlsTable[(s8)this_fp->player]
#define RMX_IP_PRESS() rmxHPDpadMacroCheck(this_fp, pl, controller, &button_hold_out, &button_tap_mask)
#define RMX_IP_RELEASE() (button_hold ^ pl->button_hold) & pl->button_hold
#define RMX_IP_DISPLAY() button_hold_com = this_fp->input.cp.button_inputs
#define RMX_IP_TRAINING() rmxHPShieldBreakMode(this_fp, pl, button_hold_com)
#define RMX_IP_COLLISION() rmxCharacterGetHitboxCollisionFlags(this_fp)
#define RMX_IP_CANCEL() rmxHPSonicCallWithA2(fighter_gobj, this_fp, rmxSSonicUSPAirBeginInitial, this_fp->proc_update)
#define RMX_IP_UPDATE() rmxHPSonicCallWithA2(fighter_gobj, this_fp, this_fp->proc_update, this_fp->proc_update)
#define RMX_IP_IMPROVED() rmxToggleEntryImprovedComboMeter[1]
#define RMX_IP_COMBO() u16 *table = rmxComboActionTable
#define RMX_IP_ACTION() RMX_U16(this_fp, 0x26)
#define RMX_IP_TECH() rmxToggleEntryTechChaseComboMeter[1]
#define RMX_IP_PREFIX() table = rmxComboActionTableTechChase
#define RMX_IP_KB() RMX_S32(this_fp, 0x7EC)
#define RMX_IP_HITSTUN() RMX_U16(this_fp, 0xB1A)
#define RMX_IP_LAGEND() rmxHPProcCallWithA2(fighter_gobj, this_fp, this_fp->proc_lagend)
#define RMX_IP_PASSIVE() rmxHPProcCallWithA2(fighter_gobj, this_fp, this_fp->proc_passive)
#define RMX_IP_INTERRUPT() rmxHPProcCallWithA2(fighter_gobj, this_fp, this_fp->proc_interrupt)
#endif
