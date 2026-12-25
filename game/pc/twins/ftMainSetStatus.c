/* SRD twin of src/remix/hook-parents/ftMainSetStatus.c (written by make_twin.py).
 * source-sha256-lf: d98d2aae8ea8aa7b13ae741fd9167d8a05150faa654e0011cfc2fb76883cf373
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainSetStatus -> BSR's ftMainSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftMainSetStatus (vanilla 0x800E6F24, ovl2, ROM 0x062724, 2972 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftmain.c, with all 14 Remix 2.0.1 hooks + inline special status
// table replacement folded in:
//
//   0x800E6F2C  Command.change_action_ (src/Command.asm), fragment 0x8046FE54, 376 bytes.
//   0x800E6F34  Kirby.clone_power_action_swap_ (src/Kirby/Kirby.asm), fragment 0x8058E4F0, 480 bytes.
//   0x800E6F3C  Stamina.stamina_ko_action (src/Stamina.asm), fragment 0x8050D374, 460 bytes.
//   0x800E6F44  Kirby.restore_magic_hat_ (src/Kirby/Kirby.asm), fragment 0x8058E33C, 436 bytes.
//   0x800E6F4C  CrashDSP.dig_ecb_patch_ (src/Crash/CrashSpecial.asm), fragment 0x80581298, 80 bytes.
//   0x800E6F98  Character.action_replace_map.replace_action (src/Character.asm), fragment 0x8049E62C, 108 bytes.
//   0x800E7098  GFXRoutine.action_change_fix_ (src/GFXRoutine.asm), fragment 0x8050A084, 44 bytes.
//   0x800E70EC  Item.FranklinBadge.keep_on_action_change_ (src/items/FranklinBadge.asm), fragment 0x80448E14, 56 bytes.
//   0x800E7220  Piano.extra_part_visibility_ (src/Piano/Piano.asm), fragment 0x80553B34, 424 bytes.
//   0x800E7270  Camera.camera_adjust_ (src/Camera.asm), fragment 0x8048A798, 108 bytes.
//   0x800E73D0/E0  Character.ACTION_ARRAY_TABLE (0x804A05D0), inline replacement of dFTMainSpecialStatusDescs.
//   0x800E7558  TwelveCharBattle.defeated_action_override_ (src/TwelveCharBattle.asm), fragment 0x804FA554, 456 bytes
//               (calls Sonic.classic_sonic_anim_swap_ 0x80563C38, 44 bytes, on Classic Sonic CSS/Results).
//   0x800E7568  Marina.thrown_marina_patch_ (src/Marina/Marina.asm), fragment 0x8056C35C, 216 bytes.
//   0x800E7940  Moveset.get_cmd_address_ (src/Moveset.asm), fragment 0x8046F424, 68 bytes.
//   0x800E7AA4  Character.on_action_changed.on_action_changed_hook (src/Character.asm), fragment 0x8049DE50, 64 bytes.
//
// Remix `j`/`jal` into [0x800E6F24, 0x800E7AC0): only the folded fragments' own returns. Zero external interior jumps.
// Cold/per-hook Remix logic lives in static helpers so rmxHP_ftMainSetStatus keeps vanilla's exact 0x90 stack frame
// (preserving sSYDmaMesg / sSYDmaVpkBuffer stack addresses inside lbRelocGetForceExternHeapFile).
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

#ifdef PORT
#include "rmx_status.h"
#else
extern GMColDesc dGMColScriptsDescs[];
extern FTStatusDesc dFTCommonNullStatusDescs[];
extern FTStatusDesc dFTCommonActionStatusDescs[];
extern FTOpeningDesc D_ovl1_80390BE8;
extern FTOpeningDesc *D_ovl1_80390D20[];
extern s32 sSC1PIntroStage;
extern u8 rmxCurrent1PDifficulty;                   // 0x800A493A

extern f32 rmxCommandTranslationMultiplierTable[];  // Command.translation_multiplier_.multiplier_table
extern u32 rmxCharEnvColorMovesetTable[];           // CharEnvColor.moveset_table
extern void *rmxTrainingActionControlObject;        // Training.action_control_object
extern void rmxItemRespawnWithItem(GObj *fighter_gobj, s32 status_id); // Item.respawn_with_item_
extern s32 rmxStaminaTotalHP;                       // Stamina.TOTAL_HP
extern s32 rmxSinglePlayerModeFlag;                 // SinglePlayerModes.singleplayer_mode_flag
extern u32 rmxKirbyHatsMagicHatOn[];                // KirbyHats.magic_hat_on
extern u16 *rmxCharacterActionReplaceMapTable[];    // Character.action_replace_map.table
extern GMColDesc rmxGfxRoutineTableExtended[];      // GFXRoutine.gfx_routine_table_extended
extern u32 rmxFranklinBadgePlayers[];               // Item.FranklinBadge.players_with_franklin_badge
extern FTSpecialColl rmxFranklinBadgeReflectHitboxStruct; // Item.FranklinBadge.reflect_hitbox_struct
extern FTStatusDesc *rmxCharacterActionArrayTable[]; // Character.ACTION_ARRAY_TABLE
extern u8 rmxSonicClassicTable[];                   // Sonic.classic_table
extern FTMotionDesc rmxSonicClassicAnims[];         // Sonic.sonic_array
extern FTMotionDesc rmxSinglePlayerTeamArray[];     // SinglePlayerModes.team_array
extern FTMotionDesc rmxSinglePlayerDuoArray[];      // SinglePlayerModes.duo_array
extern u32 rmxTwelveCharBattleFlag;                 // TwelveCharBattle.twelve_cb_flag
extern s32 rmxTwelveCharBattleGetStocks(u32 port, s32 fkind); // TwelveCharBattle.get_stocks_remaining_for_char_
extern FTMotionDesc rmxTwelveCharBattleDefeatedArray[]; // TwelveCharBattle.defeated_array
extern void rmxChargeSmashStart(FTStruct *fp);      // ChargeSmashAttacks.smash_attack_start
extern void (*rmxCharacterOnActionChangedTable[])(FTStruct *fp, s32 status_id); // Character.on_action_changed.table
#endif

#define RMX_FTKIND_KIRBY    0x08
#define RMX_FTKIND_JKIRBY   0x30
#define RMX_FTKIND_GBOWSER  0x35
#define RMX_FTKIND_PIANO    0x36
#define RMX_FTKIND_SONIC    0x3B
#define RMX_FTKIND_MARINA   0x3F
#define RMX_FTKIND_CRASH    0x48
#define RMX_FTKIND_JDK      0x2C
#define RMX_NO_SCRIPT_OFF   ((u32)0x80000000)

// Command.change_action_ (0x8046FE54)
static void rmxHP_ftMainSetStatus_Command(GObj *fighter_gobj, FTStruct *fp, s32 status_id)
{
#ifdef PORT
    ftRemixCommandResetStatus(fp);
#else
    rmxCommandTranslationMultiplierTable[fp->player] = 1.0F;
    rmxCharEnvColorMovesetTable[fp->player] = 0;
    if ((gSCManagerSceneData.scene_curr == 0x36) && (rmxTrainingActionControlObject != NULL))
    {
        *(s16 *)((u8 *)rmxTrainingActionControlObject + (fp->player * 4) + 0x30) = -1;
    }
    rmxItemRespawnWithItem(fighter_gobj, status_id);
#endif
}

// Kirby.clone_power_action_swap_ (0x8058E4F0)
static s32 rmxHP_ftMainSetStatus_KirbyCloneSwap(FTStruct *fp, s32 status_id)
{
    if ((fp->fkind == RMX_FTKIND_KIRBY) || (fp->fkind == RMX_FTKIND_JKIRBY))
    {
        s32 copy_id = fp->passive_vars.kirby.copy_id;
        if (copy_id == 0x1E)
        {
            if (status_id == 0x127) status_id = 0x12F;
            else if (status_id == 0x128) status_id = 0x130;
        }
        else if (copy_id == 0x20)
        {
            if (status_id == 0xE9) status_id = 0x131;
            else if (status_id == 0xEA) status_id = 0x132;
        }
        else if (copy_id == 0x4B)
        {
            if (status_id == 0xE9) status_id = 0x1C3;
            else if (status_id == 0xEA) status_id = 0x1C4;
        }
        else if (copy_id == 0x2A)
        {
            if (status_id == 0xE9) status_id = 0xE7;
            else if (status_id == 0xEA) status_id = 0xE8;
        }
        else if (copy_id == 0x22)
        {
            if (status_id == 0xEE) status_id = 0x133;
        }
        else if (copy_id == 0x1F)
        {
            if (status_id == 0x11F) status_id = 0x134;
            else if (status_id == 0x122) status_id = 0x135;
        }
        else if (copy_id == 0x26)
        {
            if (status_id == 0xFE) status_id = 0x136;
            else if (status_id == 0xFF) status_id = 0x137;
        }
        else if (copy_id == 0x1D)
        {
            if (status_id == 0xEB) status_id = 0x13C;
            else if (status_id == 0xEC) status_id = 0x13D;
        }
        else if (copy_id == 0x36)
        {
            if (status_id == 0xE9) status_id = 0x140;
            else if (status_id == 0xEA) status_id = 0x141;
        }
        else if (copy_id == 0x37)
        {
            if (status_id == 0xEB) status_id = 0x142;
            else if (status_id == 0xEC) status_id = 0x143;
        }
        else if (copy_id == 0x4C)
        {
            if (status_id == 0xE9) status_id = 0x1C5;
            else if (status_id == 0xEA) status_id = 0x1C6;
        }
    }
    return status_id;
}

// Stamina.stamina_ko_action (0x8050D374)
static s32 rmxHP_ftMainSetStatus_StaminaKO(FTStruct *fp, s32 status_id, f32 *anim_speed_out)
{
#ifdef PORT
    *anim_speed_out = ftRemixStaminaKOAnimSpeed(fp, status_id, *anim_speed_out);
    return ftRemixStaminaKOStatus(fp, status_id);
#else
    sb32 stamina_force = FALSE;

    if (gSCManagerSceneData.scene_curr == 0x16)
    {
        if ((gSCManagerTransferBattleState.game_rules == 5) && (fp->percent_damage > rmxStaminaTotalHP))
        {
            stamina_force = TRUE;
        }
    }
    else if ((rmxSinglePlayerModeFlag == 4) && (((u8 *)fp)[0x23] != 0) && (fp->fkind == RMX_FTKIND_GBOWSER))
    {
        u8 diff = rmxCurrent1PDifficulty;
        s32 gb_hp;
        if ((s32)diff < 2) gb_hp = 200;
        else if ((s32)diff < 4) gb_hp = 250;
        else gb_hp = 300;
        if (fp->percent_damage > gb_hp)
        {
            stamina_force = TRUE;
        }
    }
    if (stamina_force)
    {
        sb32 allowed = FALSE;
        s32 dmg_lo;
        s32 k60 = 60;
        for (dmg_lo = 1; dmg_lo != 4; dmg_lo++)
        {
            if (status_id == dmg_lo)
            {
                allowed = TRUE;
            }
        }
        dmg_lo += 0x21;
        if ((status_id == 4) || (status_id == 0) ||
            ((status_id >= dmg_lo) && (status_id < 57)) ||
            (status_id == k60) || (status_id == (k60 + 1)) ||
            ((status_id >= 67) && (status_id < 71)) ||
            ((status_id >= 84) && (status_id < 99)) ||
            ((status_id >= 166) && (status_id < 189)))
        {
            allowed = TRUE;
        }
        else if ((fp->fkind == nFTKindDonkey) || (fp->fkind == RMX_FTKIND_JDK))
        {
            if ((status_id >= 235) && (status_id < 246)) allowed = TRUE;
        }
        else if (fp->fkind == RMX_FTKIND_MARINA)
        {
            if ((status_id >= 235) && (status_id < 252)) allowed = TRUE;
        }
        if (!allowed)
        {
            status_id = (fp->ga == nMPKineticsGround) ? 67 : 57;
            *anim_speed_out = 1.0F;
        }
    }
    return status_id;
#endif
}

// Kirby.restore_magic_hat_ (0x8058E33C)
static void rmxHP_ftMainSetStatus_KirbyMagicHat(GObj *fighter_gobj, FTStruct *fp, s32 status_id)
{
    if (((fp->fkind == RMX_FTKIND_KIRBY) || (fp->fkind == RMX_FTKIND_JKIRBY)) &&
#ifdef PORT
        ftRemixKirbyMagicHatIsOn(fp) &&
        (fp->modelpart_status[2].modelpart_id_base != 0x25))
#else
        (rmxKirbyHatsMagicHatOn[fp->player] != 0) &&
        (((u8 *)fp)[0x980] != 0x25))
#endif
    {
        u32 usid = (u32)status_id;
        if ((usid < 303) && ((usid < 231) || ((usid >= 250) && (usid < 252)) || ((usid >= 256) && (usid < 260))))
        {
            Vec3f sparkle_pos;
            ftParamSetModelPartDefaultID(fighter_gobj, 6, 0x25);
            ftParamResetModelPartAll(fighter_gobj);
            sparkle_pos.x = 0.0F;
            sparkle_pos.y = 128.0F;
            sparkle_pos.z = 0.0F;
            gmCollisionGetFighterPartsWorldPosition(fp->joints[6], &sparkle_pos);
            efManagerSparkleWhiteScaleMakeEffect(&sparkle_pos, 1.25F);
        }
    }
}

// CrashDSP.dig_ecb_patch_ (0x80581298)
static void rmxHP_ftMainSetStatus_CrashDigEcb(FTStruct *fp, FTAttributes *attr, s32 status_id)
{
    if (fp->fkind == RMX_FTKIND_CRASH)
    {
        if ((status_id == 0xE6) || (status_id == 0xE7))
        {
#ifdef PORT
            attr->map_coll.top = 150.0F;
#else
            *(f32 *)((u8 *)attr + 0x9C) = 150.0F;
#endif
#ifdef PORT
            attr->map_coll.center = 80.0F;
#else
            *(f32 *)((u8 *)attr + 0xA0) = 80.0F;
#endif
        }
        else
        {
#ifdef PORT
            attr->map_coll.top = 320.0F;
#else
            *(f32 *)((u8 *)attr + 0x9C) = 320.0F;
#endif
#ifdef PORT
            attr->map_coll.center = 190.0F;
#else
            *(f32 *)((u8 *)attr + 0xA0) = 190.0F;
#endif
        }
    }
}

// Character.action_replace_map.replace_action (0x8049E62C): updates local status_id only
static s32 rmxHP_ftMainSetStatus_ActionReplace(FTStruct *fp, s32 status_id)
{
#ifdef PORT
    /* The registry already holds the replacement descriptors. */
#else
    u16 *rep_map = rmxCharacterActionReplaceMapTable[fp->fkind];
    if (rep_map != NULL)
    {
        while (rep_map[0] != 0xFFFF)
        {
            if (rep_map[0] == (u32)status_id)
            {
                status_id = rep_map[1];
                break;
            }
            rep_map += 2;
        }
    }
#endif
    return status_id;
}

// GFXRoutine.action_change_fix_ (0x8050A084)
static sb32 rmxHP_ftMainSetStatus_GfxColAnimUnlocked(FTStruct *fp)
{
    u32 col_id = fp->colanim.colanim_id;
#ifdef PORT
    GMColDesc *tbl = dGMColScriptsDescs;
#else
    GMColDesc *tbl;
    if (col_id < 86)
    {
        tbl = dGMColScriptsDescs;
    }
    else
    {
        tbl = (GMColDesc *)((u8 *)rmxGfxRoutineTableExtended - 688);
    }
#endif
    return tbl[col_id].is_unlocked != FALSE;
}

// Piano.extra_part_visibility_ (0x80553B34)
static void rmxHP_ftMainSetStatus_PianoVisibility(FTStruct *fp)
{
    if ((fp->fkind == RMX_FTKIND_PIANO) &&
        (fp->status_id != 0xA6) && (fp->status_id != 0xA7) &&
        ((fp->status_id < 100) || (fp->status_id >= 152)))
    {
        volatile s32 pi = 0xE;
        fp->is_item_show = FALSE;
        for (;;)
        {
            s32 idx = pi;
#ifdef PORT
            fp->modelpart_status[idx - nFTPartsJointCommonStart].modelpart_id_curr = -1;
#else
            ((s8 *)fp + (idx * 2))[0x975] = -1;
#endif
            gcRemoveMObjAll(fp->joints[idx]);
            fp->joints[idx]->dl = NULL;
            if (idx == 0x10)
            {
                break;
            }
            pi = idx + 1;
        }
        fp->is_modelpart_modify = TRUE;
    }
}

// Camera.camera_adjust_ (0x8048A798)
static f32 rmxHP_ftMainSetStatus_CameraZoom(void)
{
    u8 screen = gSCManagerSceneData.scene_curr;
    u8 stage;
    if (((screen == 0x16) || (screen == 0x36) || (screen == 0x77) || (screen == 0x01)) &&
        (((stage = gSCManagerBattleState->gkind) == 136) || (stage == 126)))
    {
        return 1.75F;
    }
    return 1.0F;
}

// TwelveCharBattle.defeated_action_override_ (0x804FA554) + Sonic.classic_sonic_anim_swap_ (0x80563C38)
static FTMotionDesc *rmxHP_ftMainSetStatus_DefeatedOverride(FTStruct *fp, FTMotionDesc *motion_desc)
{
#ifdef PORT
    motion_desc = ftRemixSonicClassicSwapMenuMotion(fp, motion_desc);
    motion_desc = ftRemixTwelveCBDefeatedSwapMotion(fp, motion_desc);
#else
    s8 sscreen = (s8)gSCManagerSceneData.scene_curr;
    if (((sscreen == 0x0E) || (sscreen == 0x18)) &&
        (fp->fkind == RMX_FTKIND_SONIC) &&
        (rmxSonicClassicTable[fp->player] != 0))
    {
        FTMotionDesc * volatile sonic_tbl = rmxSonicClassicAnims;
        if (motion_desc->anim_file_id == 0xDD1)
        {
            motion_desc = sonic_tbl;
        }
        else if (motion_desc->anim_file_id == 0xDD7)
        {
            motion_desc = sonic_tbl + 1;
        }
    }
    else if (rmxSinglePlayerModeFlag == 4)
    {
        if (sscreen == 0x0E)
        {
            if (sSC1PIntroStage == 1)
            {
                if (((u8 *)fp)[0x1B] != 1)
                {
                    motion_desc = &rmxSinglePlayerTeamArray[fp->fkind];
                }
            }
            else if (sSC1PIntroStage == 4)
            {
                if (((u8 *)fp)[0x1B] >= 3)
                {
                    motion_desc = &rmxSinglePlayerDuoArray[fp->fkind];
                }
            }
        }
    }
    else if ((sscreen == 0x10) && (rmxTwelveCharBattleFlag != 0))
    {
        if (rmxTwelveCharBattleGetStocks(fp->player, fp->fkind) == 0)
        {
            motion_desc = &rmxTwelveCharBattleDefeatedArray[fp->fkind];
        }
    }
#endif
    return motion_desc;
}

// Marina.thrown_marina_patch_ (0x8056C35C)
static u32 rmxHP_ftMainSetStatus_MarinaThrown(FTStruct *fp, u32 anim_file_id)
{
#ifdef PORT
    if ((fp->status_id == 0xB8) && (fp->capture_gobj != NULL))
#else
    if (fp->status_id == 0xB8)
#endif
    {
        s32 cap_fkind = ftGetStruct(fp->capture_gobj)->fkind;
        if (cap_fkind == RMX_FTKIND_MARINA)
        {
            s32 fk = fp->fkind;
            if ((fk == 0x02) || (fk == 0x10) || (fk == 0x1A) || (fk == 0x2C))
            {
                anim_file_id = 0x10B4;
            }
            else if ((fk == 0x07) || (fk == 0x15) || (fk == 0x1E) || (fk == 0x56) ||
                     (fk == 0x3E) || (fk == 0x53) || (fk == 0x47) || (fk == 0x28) ||
                     (fk == 0x3C))
            {
                anim_file_id = 0x10B5;
            }
        }
    }
#ifdef PORT
    return srdStatusMarinaThrownFile(anim_file_id);
#else
    return anim_file_id;
#endif
}

// Character.on_action_changed.on_action_changed_hook (0x8049DE50)
static void rmxHP_ftMainSetStatus_OnActionChanged(FTStruct *fp, s32 status_id)
{
#ifdef PORT
    srdStatusCharge(fp);
#else
    void (*on_changed)(FTStruct *, s32);
    rmxChargeSmashStart(fp);
    on_changed = rmxCharacterOnActionChangedTable[fp->fkind];
    if (on_changed != NULL)
    {
        on_changed(fp, status_id);
    }
#endif
}

// 0x800E6F24
void rmxHP_ftMainSetStatus(GObj *fighter_gobj, s32 status_id, f32 frame_begin, f32 anim_speed, u32 flags)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    intptr_t event_file_head;
    FTAttributes *attr;
    FTStatusDesc *status_struct;
    FTOpeningDesc *opening_struct;
    f32 anim_frame;
    s32 status_struct_id;
    s32 anim_desc_update;
    s32 anim_desc_bak;
    GMStatFlags status_flags;
    GMStatFlags attack_flags;
    s32 unused2;
    s32 motion_id;
    void *event_script_ptr;
    DObjDesc *dobjdesc;
    FTStatusDesc *status_desc;
    FTMotionDescArray *script_array;
    FTMotionDesc *motion_desc;
    DObj *joint;
    DObj *transn_parent;
    DObj *transn_child;
    s32 i;
    s32 status_arg;

#ifdef PORT
    status_id = ftRemixDededeMapKirbyInhaleStatus(fp, status_id);
#else
    rmxHP_ftMainSetStatus_Command(fighter_gobj, fp, status_id);
#endif
    status_id = rmxHP_ftMainSetStatus_KirbyCloneSwap(fp, status_id);
    status_id = rmxHP_ftMainSetStatus_StaminaKO(fp, status_id, &anim_speed);
    rmxHP_ftMainSetStatus_KirbyMagicHat(fighter_gobj, fp, status_id);

    attr = fp->attr;
#ifdef PORT
    ftRemixTestLogStatus(fp, status_id);
    rmxHP_ftMainSetStatus_Command(fighter_gobj, fp, status_id);
    if (attr != NULL)
    {
        if (fp->fkind == RMX_FTKIND_CRASH)
            rmxHP_ftMainSetStatus_CrashDigEcb(fp, attr, status_id);
        else
            srdStatusRegisteredBounds(fp, attr, status_id);
    }
#else
    rmxHP_ftMainSetStatus_CrashDigEcb(fp, attr, status_id);
#endif

    status_struct = NULL;
    opening_struct = NULL;

    status_flags = fp->stat_flags;

    if (fp->is_events_forward)
    {
        ftMainUpdateMotionEventsForwardEffect(fighter_gobj);

        if (fp->proc_accessory != NULL)
        {
            fp->proc_accessory(fighter_gobj);
        }
    }
    fp->status_id = status_id;
    status_id = rmxHP_ftMainSetStatus_ActionReplace(fp, status_id);

    if (fp->detail_curr != fp->detail_base)
    {
        ftParamSetModelPartDetailAll(fighter_gobj, fp->detail_base);

        fp->detail_curr = fp->detail_base;
    }
    if (!(flags & FTSTATUS_PRESERVE_HIT) && (fp->is_attack_active))
    {
        ftParamClearAttackCollAll(fighter_gobj);
    }
    if (!(flags & FTSTATUS_PRESERVE_THROWPOINTER))
    {
        fp->throw_gobj = NULL;
    }
    if (!(flags & FTSTATUS_PRESERVE_HITSTATUS))
    {
        if (fp->is_hitstatus_nodamage)
        {
            ftParamSetHitStatusPartAll(fighter_gobj, nGMHitStatusNormal);
        }
        if (fp->hitstatus != nGMHitStatusNormal)
        {
            ftParamSetHitStatusAll(fighter_gobj, nGMHitStatusNormal);
        }
    }
    if (fp->is_damage_coll_modify)
    {
        ftParamResetFighterDamageCollsAll(fighter_gobj);
    }
    if (!(flags & FTSTATUS_PRESERVE_MODELPART) && (fp->is_modelpart_modify))
    {
        ftParamResetModelPartAll(fighter_gobj);
    }
    if (!(flags & FTSTATUS_PRESERVE_TEXTUREPART) && (fp->is_texturepart_modify))
    {
        ftParamResetTexturePartAll(fighter_gobj);
    }
    if (!(flags & FTSTATUS_PRESERVE_COLANIM) && rmxHP_ftMainSetStatus_GfxColAnimUnlocked(fp))
    {
        ftParamResetStatUpdateColAnim(fighter_gobj);
    }
    if (!(flags & FTSTATUS_PRESERVE_EFFECT) && (fp->is_effect_attach))
    {
        ftParamProcStopEffect(fighter_gobj);
    }

    // Item.FranklinBadge.keep_on_action_change_ (0x80448E14)
#ifdef PORT
    if (!itRemixFranklinBadgeKeepsReflect(fp))
#else
    if (!((rmxFranklinBadgePlayers[fp->player] != 0) && (fp->special_coll == &rmxFranklinBadgeReflectHitboxStruct)))
#endif
    {
        fp->is_reflect = FALSE;
    }
    fp->is_absorb = FALSE;
    fp->is_shield = FALSE;

    if (!(flags & FTSTATUS_PRESERVE_FASTFALL))
    {
        fp->is_fastfall = FALSE;
    }

    fp->is_invisible = FALSE;
    fp->is_shadow_hide = FALSE;
    fp->is_rebirth = FALSE;
    fp->is_playertag_hide = FALSE;
    fp->is_effect_skip = FALSE;

    if (fp->pkind != nFTPlayerKindDemo)
    {
        gmRumbleStopRumbleID(fp->player, 2);
        gmRumbleStopRumbleID(fp->player, 3);

        if (!(flags & FTSTATUS_PRESERVE_RUMBLE))
        {
            gmRumbleStopRumbleID(fp->player, 7);
        }
        fp->joints[nFTPartsJointTopN]->rotate.vec.f.y = fp->lr * F_CLC_DTOR32(90.0F);

        DObjGetStruct(fighter_gobj)->rotate.vec.f.z = 0.0F;

        fp->joints[nFTPartsJointTopN]->rotate.vec.f.x = DObjGetStruct(fighter_gobj)->rotate.vec.f.z;

        fp->physics.vel_air.z = 0.0F;
        fp->physics.vel_ground.z = 0.0F;
    }

    fp->is_jostle_ignore = FALSE;
    fp->is_hitstun = FALSE;

    fp->damage_mul = 1.0F;

    if ((fp->ga == nMPKineticsGround) && !(flags & FTSTATUS_PRESERVE_DAMAGEPLAYER))
    {
        fp->damage_player = -1;
    }
    if (!(flags & FTSTATUS_PRESERVE_SLOPECONTOUR))
    {
        fp->slope_contour = 0;
    }
    fp->coll_data.ignore_line_id = -1;

    fp->is_item_show = TRUE;
    rmxHP_ftMainSetStatus_PianoVisibility(fp);

    fp->is_cliff_hold = FALSE;

    ftParamSetCaptureImmuneMask(fp, FTCATCHKIND_MASK_NONE);

    fp->is_ghost = FALSE;
    fp->is_damage_resist = FALSE;
    fp->is_menu_ignore = FALSE;

    if (fp->camera_mode != nFTCameraModeEntry)
    {
        fp->camera_mode = nFTCameraModeDefault;
    }
    fp->camera_zoom_range = rmxHP_ftMainSetStatus_CameraZoom();

    if (!(flags & FTSTATUS_PRESERVE_PLAYERTAG))
    {
        fp->playertag_wait = 0;
    }
    fp->is_special_interrupt = FALSE;
    fp->is_catchstatus = FALSE;
    fp->is_ignore_dead = FALSE;

    if (!(flags & FTSTATUS_PRESERVE_SHUFFLETIME))
    {
        fp->shuffle_tics = 0;
    }
    if (!(flags & FTSTATUS_PRESERVE_LOOPSFX))
    {
        ftParamStopLoopSFX(fp);
    }
    fp->knockback_resist_status = 0.0F;
    fp->damage_knockback_stack = 0.0F;

    if (!(flags & FTSTATUS_PRESERVE_AFTERIMAGE))
    {
        fp->afterimage.drawstatus = -1;
    }
    if ((status_id != nFTCommonStatusWait) && (status_id != nFTCommonStatusWalkSlow) && (status_id != nFTCommonStatusWalkMiddle) && (status_id != nFTCommonStatusWalkFast))
    {
        fp->attack1_followup_frames = 0.0F;
    }
    if ((fp->pkind != nFTPlayerKindDemo) && (fp->dl_link != FTDISPLAY_DLLINK_DEFAULT))
    {
        ftParamMoveDLLink(fighter_gobj, 9);
    }
    fp->status_total_tics = 0;

    // 0x800E7338 `sw v0, 0x94(sp)`: the stack slot keeps the replaced status_id WITHOUT the CHARDATA/opening
    // normalisation below (IDO keeps that in v0 only); on_action_changed_hook reloads the slot as its a1.
    status_arg = status_id;

    if (status_id >= FTSTAT_CHARDATA_START)
    {
        status_id -= FTSTAT_CHARDATA_START;
    }
    if (status_id >= FTSTAT_OPENING1_START)
    {
#ifdef PORT
        opening_struct = port_fighter_opening_descs(fp->fkind);
#else
        opening_struct = D_ovl1_80390D20[fp->fkind];
#endif
        status_struct_id = status_id - FTSTAT_OPENING1_START;
    }
    else if (status_id >= FTSTAT_OPENING2_START)
    {
        opening_struct = &D_ovl1_80390BE8;
        status_struct_id = status_id - FTSTAT_OPENING2_START;
    }
    else if (status_id >= nFTCommonStatusSpecialStart)
    {
        // Inline patch 0x800E73D0/E0: Character.ACTION_ARRAY_TABLE
#ifdef PORT
        status_struct = srdStatusSpecialTable(fp, status_id);
#else
        status_struct = rmxCharacterActionArrayTable[fp->fkind];
#endif
        status_struct_id = status_id - nFTCommonStatusSpecialStart;
    }
    else if (status_id >= nFTCommonStatusActionStart)
    {
        status_struct = dFTCommonActionStatusDescs;
        status_struct_id = status_id - nFTCommonStatusActionStart;
    }
    else
    {
        status_struct = dFTCommonNullStatusDescs;
        status_struct_id = status_id;
    }
#ifdef PORT
    status_desc = status_struct ? &status_struct[status_struct_id] : NULL;
#else
    status_desc = &status_struct[status_struct_id];
#endif

    if (fp->pkind != nFTPlayerKindDemo)
    {
        if ((status_struct[status_struct_id].mflags.attack_id == nFTMotionAttackIDNone) || (status_struct[status_struct_id].mflags.attack_id != fp->motion_attack_id))
        {
            ftParamSetMotionID(fp, status_struct[status_struct_id].mflags.attack_id);
        }
        attack_flags = status_desc->sflags;

        if ((attack_flags.attack_id == nFTStatusAttackIDNone) || (attack_flags.attack_id != fp->stat_flags.attack_id))
        {
            ftParamSetStatUpdate(fp, status_struct[status_struct_id].sflags.halfword);
        }
    }
    if (fp->proc_status != NULL)
    {
        fp->proc_status(fighter_gobj);
        fp->proc_status = NULL;
    }
    ftParamUpdate1PGameAttackStats(fp, status_flags.halfword);

    if (status_struct != NULL)
    {
        motion_id = status_struct[status_struct_id].mflags.motion_id;
        fp->motion_id = motion_id;
        script_array = fp->data->mainmotion;
    }
    else
    {
        motion_id = opening_struct[status_struct_id].motion_id - 0x10000;
        fp->motion_id = motion_id;
        script_array = fp->data->submotion;
    }
    if ((motion_id != -1) && (motion_id != -2))
    {
        motion_desc = &script_array->motion_desc[motion_id];
        motion_desc = rmxHP_ftMainSetStatus_DefeatedOverride(fp, motion_desc);

        if (motion_desc->anim_desc.flags.is_use_shieldpose)
        {
            fp->figatree = (void*) ((intptr_t)motion_desc->anim_file_id + (uintptr_t)fp->data->p_file_shieldpose);
        }
        else
        {
            u32 anim_file_id = rmxHP_ftMainSetStatus_MarinaThrown(fp, motion_desc->anim_file_id);

            if (anim_file_id != 0)
            {
                lbRelocGetForceExternHeapFile(anim_file_id, (void*) fp->figatree_heap);
                fp->figatree = fp->figatree_heap;
            }
            else fp->figatree = NULL;
        }

        if (fp->figatree != NULL)
        {
            anim_desc_bak =
            fp->anim_desc.word & ~(FTANIM_FLAG_SUBMOTION_SCRIPT | FTANIM_FLAG_ANIMJOINT | FTANIM_FLAG_TRANSLATE_SCALES | FTANIM_FLAG_SHIELDPOSE | FTANIM_FLAG_ANIMLOCKS);

#ifdef PORT
            fp->anim_desc.word = motion_desc->anim_desc.word;
            srdStatusHiddenJoints(fp, status_desc, script_array, motion_id);
#else
            fp->anim_desc.word = motion_desc->anim_desc.word;
#endif

            anim_desc_update =
            fp->anim_desc.word & ~(FTANIM_FLAG_SUBMOTION_SCRIPT | FTANIM_FLAG_ANIMJOINT | FTANIM_FLAG_TRANSLATE_SCALES | FTANIM_FLAG_SHIELDPOSE | FTANIM_FLAG_ANIMLOCKS);

            for (i = 0; ((anim_desc_bak != 0) || (anim_desc_update != 0)); i++, anim_desc_update <<= 1, anim_desc_bak <<= 1)
            {
                if (!(anim_desc_bak & (1 << 31)))
                {
                    if (anim_desc_update & (1 << 31))
                    {
                        ftMainUpdateHiddenPartID(fp, i);
                    }
                }
                else if (anim_desc_update & (1 << 31))
                {
                    ftMainAddHiddenPartID(fp, i);
                }
                else ftMainEjectHiddenPartID(fp, i);
            }
#ifdef PORT
            FTCommonPartContainer *parts = RMX_RT(FTCommonPartContainer *, attr->commonparts_container);
            dobjdesc = parts ? FTPARTS_GET_DOBJDESC(&parts->commonparts[fp->detail_curr - nFTPartsDetailStart]) : NULL;
#else
            dobjdesc = attr->commonparts_container->commonparts[fp->detail_curr - nFTPartsDetailStart].dobjdesc;
#endif

#ifdef PORT
            for (i = nFTPartsJointCommonStart; dobjdesc && dobjdesc->id != DOBJ_ARRAY_MAX; i++, dobjdesc++)
#else
            for (i = nFTPartsJointCommonStart; dobjdesc->id != DOBJ_ARRAY_MAX; i++, dobjdesc++)
#endif
            {
                joint = fp->joints[i];

                if (joint != NULL)
                {
                    joint->translate.vec.f = dobjdesc->translate;

                    joint->rotate.vec.f = dobjdesc->rotate;

                    joint->scale.vec.f = dobjdesc->scale;

                    joint->flags = DOBJ_FLAG_NONE;
                }
            }
#ifdef PORT
            if (fp->anim_desc.flags.is_use_transn_joint && fp->joints[nFTPartsJointTransN])
#else
            if (fp->anim_desc.flags.is_use_transn_joint)
#endif
            {
                joint = fp->joints[nFTPartsJointTransN];

                joint->translate.vec.f.x = joint->translate.vec.f.y = joint->translate.vec.f.z = 0.0F;

                joint->rotate.vec.f.z = 0.0F;

                joint->flags = DOBJ_FLAG_NONE;
            }
#ifdef PORT
            if (fp->anim_desc.flags.is_use_xrotn_joint && fp->joints[nFTPartsJointXRotN])
#else
            if (fp->anim_desc.flags.is_use_xrotn_joint)
#endif
            {
                joint = fp->joints[nFTPartsJointXRotN];

                joint->translate.vec.f.x = joint->translate.vec.f.y = joint->translate.vec.f.z = 0.0F;

                joint->rotate.vec.f.x = joint->rotate.vec.f.y = joint->rotate.vec.f.z = 0.0F;

                joint->scale.vec.f.x = joint->scale.vec.f.y = joint->scale.vec.f.z = 1.0F;

                joint->flags = DOBJ_FLAG_NONE;
            }
#ifdef PORT
            if (fp->anim_desc.flags.is_use_yrotn_joint && fp->joints[nFTPartsJointYRotN])
#else
            if (fp->anim_desc.flags.is_use_yrotn_joint)
#endif
            {
                joint = fp->joints[nFTPartsJointYRotN];

                joint->translate.vec.f.x = joint->translate.vec.f.y = joint->translate.vec.f.z = 0.0F;

                joint->rotate.vec.f.x = joint->rotate.vec.f.y = joint->rotate.vec.f.z = 0.0F;

                joint->scale.vec.f.x = joint->scale.vec.f.y = joint->scale.vec.f.z = 1.0F;

                joint->flags = DOBJ_FLAG_NONE;
            }
            lbCommonAddFighterPartsFigatree(fp->joints[nFTPartsJointTopN]->child, fp->figatree, frame_begin);

            if (anim_speed != DObjGetStruct(fighter_gobj)->anim_speed)
            {
                gcSetAnimSpeed(fighter_gobj, anim_speed);
            }
#ifdef PORT
            if (fp->anim_desc.flags.is_use_transn_joint && fp->joints[nFTPartsJointTransN])
#else
            if (fp->anim_desc.flags.is_use_transn_joint)
#endif
            {
                joint = fp->joints[nFTPartsJointTransN];

                transn_parent = joint->parent;
                transn_child = joint->child;
                transn_parent->child = transn_child;
                transn_child->parent = transn_parent;
                transn_child->sib_next = joint;
                joint->sib_prev = transn_child;
                joint->parent = transn_child->parent;
                joint->child = NULL;
            }

            if (fp->is_use_animlocks)
            {
                if (!(fp->anim_desc.flags.is_use_animlocks))
                {
                    ftParamSetAnimLocks(fp);
                }
            }
            else if (fp->anim_desc.flags.is_use_animlocks)
            {
                ftParamClearAnimLocks(fp);
            }
            fp->is_use_animlocks = fp->anim_desc.flags.is_use_animlocks;

#ifdef PORT
            if (RMX_RT(Vec3f *, attr->translate_scales) != NULL)
#else
            if (attr->translate_scales != NULL)
#endif
            {
                if (fp->anim_desc.flags.is_have_translate_scale)
                {
                    fp->is_have_translate_scale = FALSE;
                }
                else fp->is_have_translate_scale = TRUE;
            }
        }
        if (status_struct != NULL)
        {
            if (motion_desc->offset != RMX_NO_SCRIPT_OFF)
            {
                // Moveset.get_cmd_address_ (0x8046F424): negative offset (other than 0x80000000) is direct RAM address
#ifdef PORT
                if (!fp->anim_desc.flags.is_use_submotion_script && (uintptr_t)motion_desc->offset > 0x100000u)
#else
                if ((s32)motion_desc->offset < 0)
#endif
                {
#ifdef PORT
                    event_script_ptr = (void *)(intptr_t)motion_desc->offset;
#else
                    event_script_ptr = (void *)motion_desc->offset;
#endif
                }
                else if (fp->anim_desc.flags.is_use_submotion_script)
                {
#ifdef PORT
                    event_file_head = fp->data->p_file_submotion ? (intptr_t)*fp->data->p_file_submotion : 0;
#else
                    event_file_head = *fp->data->p_file_submotion;
#endif

                    event_script_ptr = (void*) ((intptr_t)motion_desc->offset + (intptr_t)event_file_head);
                }
                else
                {
#ifdef PORT
                    event_file_head = fp->data->p_file_mainmotion ? (intptr_t)*fp->data->p_file_mainmotion : 0;
#else
                    event_file_head = *fp->data->p_file_mainmotion;
#endif

                    event_script_ptr = (void*) ((intptr_t)motion_desc->offset + (intptr_t)event_file_head);
                }
            }
            else event_script_ptr = NULL;

            fp->motion_scripts[0][0].p_script = fp->motion_scripts[1][0].p_script = event_script_ptr;
        }
        else
        {
            if (motion_desc->offset != RMX_NO_SCRIPT_OFF)
            {
#ifdef PORT
                event_file_head = fp->data->p_file_submotion ? (intptr_t)*fp->data->p_file_submotion : 0;
                event_script_ptr = (void *)((intptr_t)motion_desc->offset +
                    ((uintptr_t)motion_desc->offset > 0x100000u ? 0 : event_file_head));
#else
                event_script_ptr = (void*) motion_desc->offset;
#endif
            }
            else event_script_ptr = NULL;

            fp->motion_scripts[0][0].p_script = fp->motion_scripts[1][0].p_script = event_script_ptr;
        }
        anim_frame = DObjGetStruct(fighter_gobj)->anim_speed - frame_begin;

        fp->motion_scripts[0][0].script_wait = fp->motion_scripts[1][0].script_wait = anim_frame;
        fp->motion_scripts[0][0].script_id = fp->motion_scripts[1][0].script_id = 0;

        for (i = 1; i < ARRAY_COUNT(fp->motion_scripts[0]); i++)
        {
            fp->motion_scripts[0][i].p_script = fp->motion_scripts[1][i].p_script = NULL;
        }
        if (frame_begin != 0.0F)
        {
            ftMainPlayAnimEventsForward(fighter_gobj);
        }
        else
        {
            ftMainPlayAnimEventsAll(fighter_gobj);
            ftMainRunUpdateColAnim(fighter_gobj);
        }
    }
    else for (i = 0; i < ARRAY_COUNT(fp->motion_scripts[0]); i++)
    {
        fp->motion_scripts[0][i].p_script = fp->motion_scripts[1][i].p_script = NULL;
    }
    if (fp->pkind != nFTPlayerKindDemo)
    {
        fp->proc_update = status_struct[status_struct_id].proc_update;
        fp->proc_interrupt = status_struct[status_struct_id].proc_interrupt;
        fp->proc_physics = status_struct[status_struct_id].proc_physics;
#ifdef PORT
        if (status_struct == dFTCommonActionStatusDescs)
            ftRemixAerialFastFallSetPhysics(fp, status_id);
        fp->proc_map = status_struct[status_struct_id].proc_map;
#else
        fp->proc_map = status_struct[status_struct_id].proc_map;
#endif
        fp->proc_slope = mpCommonUpdateFighterSlopeContour;
        fp->proc_accessory = NULL;
        fp->proc_damage = NULL;
        fp->proc_trap = NULL;
        fp->proc_hit = NULL;
        fp->proc_shield = NULL;
        fp->proc_passive = NULL;
        fp->proc_lagupdate = NULL;
        fp->proc_lagstart = NULL;
        fp->proc_lagend = NULL;
    }
    else if (opening_struct != NULL)
    {
        fp->proc_update = opening_struct[status_struct_id].proc_update;
    }
    else fp->proc_update = NULL;

    rmxHP_ftMainSetStatus_OnActionChanged(fp, status_arg);
}
