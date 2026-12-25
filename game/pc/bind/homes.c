/* Generated from pc/bind/homes.csv by homes.py gen; do not edit. Built into BSR with the twins.
 * Accessors return untyped pointers: each twin declares the accessor with the type its source gives the label. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "remix/remix_ram_image.h"
#include "remix/remix_toggles.h"
#include "remix/remix_player_panel.h"

static inline float srd_u32_bits_to_f32(uint32_t u)
{
    union { uint32_t u; float f; } bits = { u };
    return bits.f;
}

/* rmxToggleEntryHazardMode: Toggles.entry_hazard_mode src/Toggles.asm:2553; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryHazardMode(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80466f0cU + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80466f0cU);   /* Menu.entry value word */
    return v;
}

/* rmxToggleDragonKingHudEntry: Toggles.entry_dragon_king_hud src/Toggles.asm:2557; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleDragonKingHudEntry(void)
{
    static uint32_t v[14];
    int i;
    for (i = 0; i < 14; i++) v[i] = remix_ram_image_read_word(0x80466ff0U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80466ff0U);   /* Menu.entry value word */
    return v;
}

/* rmxEntryHazardMode: Toggles.entry_hazard_mode src/Toggles.asm:2553; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxEntryHazardMode(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80466f0cU + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80466f0cU);   /* Menu.entry value word */
    return v;
}

/* rmxStaminaTotalHP: Stamina.TOTAL_HP src/Stamina.asm:11; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxStaminaTotalHP(void) { return remix_ram_image_resolve(0x8050ce6cU); }

/* rmxToggleTripping: Toggles.entry_tripping src/Toggles.asm:2429; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleTripping(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80462608U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462608U);   /* Menu.entry value word */
    return v;
}

/* rmxFixedPokefloats: Camera.fixed_pokefloats src/Camera.asm:1315; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxFixedPokefloats(void) { return remix_ram_image_resolve(0x8048a778U); }

/* rmxFrozenFlatZone: Camera.frozen_flat_zone src/Camera.asm:1068; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxFrozenFlatZone(void) { return remix_ram_image_resolve(0x8048a478U); }

/* rmxFrozenFlatZone2: Camera.frozen_flat_zone_2 src/Camera.asm:1056; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxFrozenFlatZone2(void) { return remix_ram_image_resolve(0x8048a458U); }

/* rmxFrozenWorld1: Camera.frozen_world1 src/Camera.asm:1044; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxFrozenWorld1(void) { return remix_ram_image_resolve(0x8048a438U); }

/* rmxGbLand: Camera.gb_land src/Camera.asm:1080; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxGbLand(void) { return remix_ram_image_resolve(0x8048a498U); }

/* rmxHrc: Camera.hrc src/Camera.asm:1092. Sample sGMRemixCameraHRC X once for both vectors. Keep the other image words.  */
extern float gmRemixCameraGetHrcX(void);
void *srd_home_rmxHrc(void)
{
    static uint32_t v[8];
    int i;
    for (i = 0; i < 8; i++) v[i] = (uint32_t)(i == 0 ? ((union { float x; uint32_t bits; }){ .x = gmRemixCameraGetHrcX() }).bits : i == 3 ? v[0] : remix_ram_image_read_word(0x8048a4b8U + 4 * i));
    return v;
}

/* rmxToggleHazardMode: Toggles.entry_hazard_mode src/Toggles.asm:2553; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleHazardMode(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80466f0cU + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80466f0cU);   /* Menu.entry value word */
    return v;
}

/* rmxCharacterSoundTypeTable: Character.sound_type.table src/Character.asm:2428; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCharacterSoundTypeTable(void)
{
    static uint8_t v[97];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 97; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x8049c890U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxEntryPlayMusic: Toggles.entry_play_music src/Toggles.asm:2459; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxEntryPlayMusic(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80462ab0U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462ab0U);   /* Menu.entry value word */
    return v;
}

/* rmxEntryShowMusicTitle: Toggles.entry_show_music_title src/Toggles.asm:2463; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxEntryShowMusicTitle(void)
{
    static uint32_t v[16];
    int i;
    for (i = 0; i < 16; i++) v[i] = remix_ram_image_read_word(0x80462b98U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462b98U);   /* Menu.entry value word */
    return v;
}

/* rmxEntrySingleButtonMode: Toggles.entry_single_button_mode src/Toggles.asm:2446; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxEntrySingleButtonMode(void)
{
    static uint32_t v[15];
    int i;
    for (i = 0; i < 15; i++) v[i] = remix_ram_image_read_word(0x804629c0U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x804629c0U);   /* Menu.entry value word */
    return v;
}

/* rmxKirbyHatsExtendedSpecialParts: KirbyHats.extended_special_parts src/KirbyHats.asm:61; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxKirbyHatsExtendedSpecialParts(void) { return remix_ram_image_resolve(0x8058e6f4U); }

/* rmxSizeBaseJumpingHeightMultiplier: Size.base_jumping_height_multiplier src/Size.asm:54; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSizeBaseJumpingHeightMultiplier(void) { return remix_ram_image_resolve(0x80504facU); }

/* rmxSizeJumpingHeightMultiplier: Size.jumping_height_multiplier src/Size.asm:53; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSizeJumpingHeightMultiplier(void) { return remix_ram_image_resolve(0x80504fa8U); }

/* rmxSizeWeightMultiplier: Size.weight_multiplier src/Size.asm:56; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSizeWeightMultiplier(void) { return remix_ram_image_resolve(0x80504fb4U); }

/* rmxSpawnWithHatTable: KirbyHats.spawn_with_table_ src/KirbyHats.asm:464; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSpawnWithHatTable(void)
{
    static uint8_t v[44];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 44; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x8058eee4U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxStagesFunctionTable: Stages.function_table src/Stages.asm:3185; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxStagesFunctionTable(void) { return remix_ram_image_resolve(0x8045693cU); }

/* rmxSurfaceConveyorSpeed: Surface.conveyor_speed src/Surface.asm:387; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSurfaceConveyorSpeed(void) { return remix_ram_image_resolve(0x804ea694U); }

/* rmxToggleEntryBlastzoneWarp: Toggles.entry_blastzone_warp src/Toggles.asm:2445; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryBlastzoneWarp(void)
{
    static uint32_t v[16];
    int i;
    for (i = 0; i < 16; i++) v[i] = remix_ram_image_read_word(0x80462980U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462980U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryChargedSmashes: Toggles.entry_charged_smashes src/Toggles.asm:2441; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryChargedSmashes(void)
{
    static uint32_t v[14];
    int i;
    for (i = 0; i < 14; i++) v[i] = remix_ram_image_read_word(0x804628a0U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x804628a0U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryJapaneseSounds: Toggles.entry_japanese_sounds src/Toggles.asm:2422; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryJapaneseSounds(void)
{
    static uint32_t v[14];
    int i;
    for (i = 0; i < 14; i++) v[i] = remix_ram_image_read_word(0x80462480U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462480U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryMenuMusic: Toggles.entry_menu_music src/Toggles.asm:2462; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryMenuMusic(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80462b64U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462b64U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryPlayMusic: Toggles.entry_play_music src/Toggles.asm:2459; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryPlayMusic(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80462ab0U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462ab0U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryRage: Toggles.entry_rage src/Toggles.asm:2430; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryRage(void)
{
    static uint32_t v[12];
    int i;
    for (i = 0; i < 12; i++) v[i] = remix_ram_image_read_word(0x8046263cU + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x8046263cU);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntrySingleButtonMode: Toggles.entry_single_button_mode src/Toggles.asm:2446; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntrySingleButtonMode(void)
{
    static uint32_t v[15];
    int i;
    for (i = 0; i < 15; i++) v[i] = remix_ram_image_read_word(0x804629c0U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x804629c0U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntrySpecialModel: Toggles.entry_special_model src/Toggles.asm:2387; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntrySpecialModel(void)
{
    static uint32_t v[16];
    int i;
    for (i = 0; i < 16; i++) v[i] = remix_ram_image_read_word(0x80461e38U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80461e38U);   /* Menu.entry value word */
    return v;
}

/* rmxTogglePunishZCancel: Toggles.entry_punish_on_failed_z_cancel src/Toggles.asm:2427; Menu.entry node, value word [1] = remix_toggle_g */
void *srd_home_rmxTogglePunishZCancel(void)
{
    static uint32_t v[16];
    int i;
    for (i = 0; i < 16; i++) v[i] = remix_ram_image_read_word(0x80462594U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462594U);   /* Menu.entry value word */
    return v;
}

/* rmxAllstarHighScoreBlock: Character.ALLSTAR_HIGH_SCORE_TABLE_BLOCK src/Character.asm:3392; read from BSR's Remix RAM image (remix_ram_im */
void *srd_home_rmxAllstarHighScoreBlock(void)
{
    static uint8_t v[3120];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 3120; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x804a4520U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxBonus3HighScoreBlock: Character.BONUS3_HIGH_SCORE_TABLE_BLOCK src/Character.asm:3548; read from BSR's Remix RAM image (remix_ram_ima */
void *srd_home_rmxBonus3HighScoreBlock(void)
{
    static uint8_t v[416];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 416; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x804a5650U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxCamFixedDefault: Camera.fixed_default src/Camera.asm:1103; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedDefault(void) { return remix_ram_image_resolve(0x8048a4d8U); }

/* rmxCamFixedFrostyVillage: Camera.fixed_frosty_village src/Camera.asm:1213; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedFrostyVillage(void) { return remix_ram_image_resolve(0x8048a638U); }

/* rmxCamFixedGreatBay: Camera.fixed_great_bay src/Camera.asm:1273; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedGreatBay(void) { return remix_ram_image_resolve(0x8048a6f8U); }

/* rmxCamFixedHyruleCastle: Camera.fixed_hyrule_castle src/Camera.asm:1193; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedHyruleCastle(void) { return remix_ram_image_resolve(0x8048a5f8U); }

/* rmxCamFixedHyruleTemple: Camera.fixed_hyrule_temple src/Camera.asm:1203; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedHyruleTemple(void) { return remix_ram_image_resolve(0x8048a618U); }

/* rmxCamFixedIncreaseY: Camera.fixed_increase_y src/Camera.asm:1113; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedIncreaseY(void) { return remix_ram_image_resolve(0x8048a4f8U); }

/* rmxCamFixedIncreaseYAndZ: Camera.fixed_increase_y_and_z src/Camera.asm:1133; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedIncreaseYAndZ(void) { return remix_ram_image_resolve(0x8048a538U); }

/* rmxCamFixedIncreaseYMore: Camera.fixed_increase_y_more src/Camera.asm:1123; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedIncreaseYMore(void) { return remix_ram_image_resolve(0x8048a518U); }

/* rmxCamFixedMushroomKingdomSr: Camera.fixed_mushroom_kingdom_sr src/Camera.asm:1243; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedMushroomKingdomSr(void) { return remix_ram_image_resolve(0x8048a698U); }

/* rmxCamFixedN64: Camera.fixed_n64 src/Camera.asm:1223; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedN64(void) { return remix_ram_image_resolve(0x8048a658U); }

/* rmxCamFixedPeach2: Camera.fixed_peach_2 src/Camera.asm:1263; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedPeach2(void) { return remix_ram_image_resolve(0x8048a6d8U); }

/* rmxCamFixedPokefloats: Camera.fixed_pokefloats src/Camera.asm:1315; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedPokefloats(void) { return remix_ram_image_resolve(0x8048a778U); }

/* rmxCamFixedRemixRttf: Camera.fixed_remix_rttf src/Camera.asm:1293; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedRemixRttf(void) { return remix_ram_image_resolve(0x8048a738U); }

/* rmxCamFixedRest: Camera.fixed_rest src/Camera.asm:1303; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedRest(void) { return remix_ram_image_resolve(0x8048a758U); }

/* rmxCamFixedRttf: Camera.fixed_rttf src/Camera.asm:1283; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedRttf(void) { return remix_ram_image_resolve(0x8048a718U); }

/* rmxCamFixedSaffronCity: Camera.fixed_saffron_city src/Camera.asm:1233; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedSaffronCity(void) { return remix_ram_image_resolve(0x8048a678U); }

/* rmxCamFixedSectorZ: Camera.fixed_sector_z src/Camera.asm:1153; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedSectorZ(void) { return remix_ram_image_resolve(0x8048a578U); }

/* rmxCamFixedSectorZDlO: Camera.fixed_sector_z_dl_o src/Camera.asm:1173; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedSectorZDlO(void) { return remix_ram_image_resolve(0x8048a5b8U); }

/* rmxCamFixedSectorZSr: Camera.fixed_sector_z_sr src/Camera.asm:1163; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedSectorZSr(void) { return remix_ram_image_resolve(0x8048a598U); }

/* rmxCamFixedShowdown: Camera.fixed_showdown src/Camera.asm:1143; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedShowdown(void) { return remix_ram_image_resolve(0x8048a558U); }

/* rmxCamFixedSmashketball: Camera.fixed_smashketball src/Camera.asm:1253; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedSmashketball(void) { return remix_ram_image_resolve(0x8048a6b8U); }

/* rmxCamFixedYoshisIsland: Camera.fixed_yoshis_island src/Camera.asm:1183; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFixedYoshisIsland(void) { return remix_ram_image_resolve(0x8048a5d8U); }

/* rmxCamFrozenFlatZone: Camera.frozen_flat_zone src/Camera.asm:1068; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFrozenFlatZone(void) { return remix_ram_image_resolve(0x8048a478U); }

/* rmxCamFrozenFlatZone2: Camera.frozen_flat_zone_2 src/Camera.asm:1056; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFrozenFlatZone2(void) { return remix_ram_image_resolve(0x8048a458U); }

/* rmxCamFrozenWorld1: Camera.frozen_world1 src/Camera.asm:1044; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamFrozenWorld1(void) { return remix_ram_image_resolve(0x8048a438U); }

/* rmxCamGbLand: Camera.gb_land src/Camera.asm:1080; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCamGbLand(void) { return remix_ram_image_resolve(0x8048a498U); }

/* rmxCharSoundTypeTable: Character.sound_type.table src/Character.asm:2428; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCharSoundTypeTable(void)
{
    static uint8_t v[97];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 97; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x8049c890U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxCharYoshiEggColorTable: Character.yoshi_egg_color.table src/Character.asm:3091; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCharYoshiEggColorTable(void)
{
    static uint16_t v[98];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 98; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x8049e3e4U + i * 2);
        done = 1;
    }
    return v;
}

/* rmxCharacterFighterDKModeTable: Character.fighter_DK_mode.table src/Character.asm:3216; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCharacterFighterDKModeTable(void)
{
    static uint8_t v[388];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 388; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x8049e6fcU + i * 1);
        done = 1;
    }
    return v;
}

/* rmxCharacterGfxRoutineEndTable: Character.gfx_routine_end.table src/Character.asm:2184; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCharacterGfxRoutineEndTable(void) { return remix_ram_image_resolve(0x804992f0U); }

/* rmxCharacterSoundTypeJTable: Character.sound_type_J.table src/Character.asm:2466; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCharacterSoundTypeJTable(void)
{
    static uint16_t v[24];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 24; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x8049c900U + i * 2);
        done = 1;
    }
    return v;
}

/* rmxComboActionTable: Combo.improve_meter_.action_table src/Combo.asm:91; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxComboActionTable(void)
{
    static uint16_t v[23];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 23; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x8048aa1eU + i * 2);
        done = 1;
    }
    return v;
}

/* rmxComboActionTableTechChase: Combo.improve_meter_.action_table_tech_chase src/Combo.asm:84; read from BSR's Remix RAM image (remix_ram_imag */
void *srd_home_rmxComboActionTableTechChase(void)
{
    static uint16_t v[5];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 5; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x8048aa14U + i * 2);
        done = 1;
    }
    return v;
}

/* rmxCommandTable: Command.command_table src/Command.asm:1051; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCommandTable(void) { return remix_ram_image_resolve(0x80470820U); }

/* rmxCommandTable2: Command.command_table_2 src/Command.asm:1101; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCommandTable2(void) { return remix_ram_image_resolve(0x804708e0U); }

/* rmxCostumesModelDisplayForPort: Costumes.model_display_for_port src/Costumes.asm:1188; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCostumesModelDisplayForPort(void) { return remix_ram_image_resolve(0x80528334U); }

/* rmxCruelHighScoreBlock: Character.CRUEL_HIGH_SCORE_TABLE_BLOCK src/Character.asm:3543; read from BSR's Remix RAM image (remix_ram_imag */
void *srd_home_rmxCruelHighScoreBlock(void)
{
    static uint8_t v[416];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 416; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x804a54b0U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxCruelJumpTable: ZCancel._cruel_z_cancel.jump_table src/ZCancel.asm:64; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCruelJumpTable(void) { return remix_ram_image_resolve(0x8050f7a4U); }

/* rmxCssIdTable: CharacterSelect.id_table src/CharacterSelect.asm:3920; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCssIdTable(void)
{
    static uint8_t v[32];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 32; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x80520e18U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxCssPortraitIdTable: CharacterSelect.portrait_id_table src/CharacterSelect.asm:3988; read from BSR's Remix RAM image (remix_ram_ima */
void *srd_home_rmxCssPortraitIdTable(void)
{
    static uint8_t v[100];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 100; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x80521044U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxCssPortraitOffsetTable: CharacterSelect.portrait_offset_table src/CharacterSelect.asm:3935; read from BSR's Remix RAM image (remix_ram */
void *srd_home_rmxCssPortraitOffsetTable(void)
{
    static uint8_t v[128];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 128; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x80520e3cU + i * 1);
        done = 1;
    }
    return v;
}

/* rmxCssPortraitXPos: CharacterSelect.portrait_x_position src/CharacterSelect.asm:3884; read from BSR's Remix RAM image (remix_ram_i */
void *srd_home_rmxCssPortraitXPos(void)
{
    static uint8_t v[48];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 48; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x80520db4U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxCustomCaptureDkInterruptTable: Character.custom_capture_dk_interrupt.table src/Character.asm:3046; read from BSR's Remix RAM image (remix_ram */
void *srd_home_rmxCustomCaptureDkInterruptTable(void) { return remix_ram_image_resolve(0x8049e014U); }

/* rmxCustomLighting1: SinglePlayer.custom_lighting_1 src/SinglePlayer.asm:2535; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCustomLighting1(void) { return remix_ram_image_resolve(0x804e9fe4U); }

/* rmxCustomLighting2: SinglePlayer.custom_lighting_2 src/SinglePlayer.asm:2540; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxCustomLighting2(void) { return remix_ram_image_resolve(0x804e9ff4U); }

/* rmxCustomVictoryFileTable: SinglePlayer.custom_victory_file_table src/SinglePlayer.asm:2304; read from BSR's Remix RAM image (remix_ram_i */
void *srd_home_rmxCustomVictoryFileTable(void)
{
    static uint16_t v[86];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 86; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x804e9e00U + i * 2);
        done = 1;
    }
    return v;
}

/* rmxDamageOnHitGfxTable: Damage.on_hit_gfx.table src/Damage.asm:116; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxDamageOnHitGfxTable(void) { return remix_ram_image_resolve(0x8050a150U); }

/* rmxDededeJumpMultiplierTable: Dedede.jump_multiplier_table src/Dedede/Dedede.asm:735; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxDededeJumpMultiplierTable(void) { return remix_ram_image_resolve(0x8056ffb4U); }

/* rmxDragonKingColorFfa: DragonKingHUD.set_damage_color_.table_ffa src/DragonKingHUD.asm:261; read from BSR's Remix RAM image (remix_ra */
void *srd_home_rmxDragonKingColorFfa(void)
{
    static uint8_t v[16];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 16; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x80516c10U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxDragonKingColorTeam: DragonKingHUD.set_damage_color_.table_team src/DragonKingHUD.asm:268; read from BSR's Remix RAM image (remix_r */
void *srd_home_rmxDragonKingColorTeam(void)
{
    static uint8_t v[16];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 16; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x80516c20U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxEntryCameraMode: Toggles.entry_camera_mode src/Toggles.asm:2558; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxEntryCameraMode(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80467028U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80467028U);   /* Menu.entry value word */
    return v;
}

/* rmxEntryDiModifiers: Toggles.entry_di src/Toggles.asm:2421; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxEntryDiModifiers(void)
{
    static uint32_t v[11];
    int i;
    for (i = 0; i < 11; i++) v[i] = remix_ram_image_read_word(0x80462454U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462454U);   /* Menu.entry value word */
    return v;
}

/* rmxEntryImprovedAi: Toggles.entry_improved_ai src/Toggles.asm:2428; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxEntryImprovedAi(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x804625d4U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x804625d4U);   /* Menu.entry value word */
    return v;
}

/* rmxEntryModelDisplay: Toggles.entry_model_display src/Toggles.asm:2386; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxEntryModelDisplay(void)
{
    static uint32_t v[14];
    int i;
    for (i = 0; i < 14; i++) v[i] = remix_ram_image_read_word(0x80461e00U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80461e00U);   /* Menu.entry value word */
    return v;
}

/* rmxEntrySpecialZoom: Toggles.entry_special_zoom src/Toggles.asm:2444; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxEntrySpecialZoom(void)
{
    static uint32_t v[15];
    int i;
    for (i = 0; i < 15; i++) v[i] = remix_ram_image_read_word(0x80462944U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462944U);   /* Menu.entry value word */
    return v;
}

/* rmxEntryTripping: Toggles.entry_tripping src/Toggles.asm:2429; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxEntryTripping(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80462608U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462608U);   /* Menu.entry value word */
    return v;
}

/* rmxEntryWhispyMode: Toggles.entry_whispy_mode src/Toggles.asm:2554; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxEntryWhispyMode(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80466f40U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80466f40U);   /* Menu.entry value word */
    return v;
}

/* rmxEntryWidescreen: Toggles.entry_widescreen src/Toggles.asm:2396; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxEntryWidescreen(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80462060U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462060U);   /* Menu.entry value word */
    return v;
}

/* rmxExtHighScoreBlock: Character.EXTENDED_HIGH_SCORE_TABLE_BLOCK src/Character.asm:3384; read from BSR's Remix RAM image (remix_ram_i */
void *srd_home_rmxExtHighScoreBlock(void)
{
    static uint8_t v[2736];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 2736; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x804a2e40U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxHrcHighScoreBlock: Character.HRC_HIGH_SCORE_TABLE_BLOCK src/Character.asm:3553; read from BSR's Remix RAM image (remix_ram_image_ */
void *srd_home_rmxHrcHighScoreBlock(void)
{
    static uint8_t v[416];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 416; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x804a57f0U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxInitialPreviousStockCountTable: StockMode.initial_previous_stock_count_table src/StockMode.asm:35; read from BSR's Remix RAM image (remix_ram_ */
void *srd_home_rmxInitialPreviousStockCountTable(void)
{
    static uint8_t v[4];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 4; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x8050cd5cU + i * 1);
        done = 1;
    }
    return v;
}

/* rmxItemSpawnGfxTable: Item.spawn_gfx_table src/Item.asm:69; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxItemSpawnGfxTable(void)
{
    static uint8_t v[32];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 32; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x80444e90U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxJLinkUSPLandingFSM: YoungLink.jlink_usp_landing_fsm src/YoungLink/YoungLink.asm:179; read from BSR's Remix RAM image (remix_ram_im */
void *srd_home_rmxJLinkUSPLandingFSM(void) { return remix_ram_image_resolve(0x80543a84U); }

/* rmxJoypadTauntMaskPerPort: Joypad.taunt_mask_per_port src/Joypad.asm:384; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxJoypadTauntMaskPerPort(void) { return remix_ram_image_resolve(0x80443424U); }

/* rmxJoypadTauntMaskTable: Joypad.set_taunt_mask_.mask_table src/Joypad.asm:415; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxJoypadTauntMaskTable(void)
{
    static uint16_t v[8];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 8; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x80443484U + i * 2);
        done = 1;
    }
    return v;
}

/* rmxMarinaJumpHeightTable: Marina.jump_height_table src/Marina/Marina.asm:875; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxMarinaJumpHeightTable(void)
{
    static uint8_t v[8];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 8; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x8056c4bcU + i * 1);
        done = 1;
    }
    return v;
}

/* rmxMidiMasterVolumeOverrideTable: MIDI.master_volume_override_table src/MIDI.asm:1467; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxMidiMasterVolumeOverrideTable(void)
{
    static uint8_t v[384];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 384; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x80412040U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxMultimanHighScoreBlock: Character.MULTIMAN_HIGH_SCORE_TABLE_BLOCK src/Character.asm:3538; read from BSR's Remix RAM image (remix_ram_i */
void *srd_home_rmxMultimanHighScoreBlock(void)
{
    static uint8_t v[416];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 416; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x804a5310U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxNessJumpTable: Character.ness_jump.table src/Character.asm:3070; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxNessJumpTable(void)
{
    static uint8_t v[100];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 100; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x8049e31cU + i * 1);
        done = 1;
    }
    return v;
}

/* rmxNumCostumes: Costumes.select_.num_costumes src/Costumes.asm:939; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxNumCostumes(void)
{
    static uint8_t v[100];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 100; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x805281d0U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxOverlayFlagPerfectLand: Practice.overlay_colour_.flag_perfect_land src/Practice.asm:178; read from BSR's Remix RAM image (remix_ram_im */
void *srd_home_rmxOverlayFlagPerfectLand(void)
{
    static uint8_t v[4];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 4; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x804933f8U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxPerfectShieldReflectHitbox: PerfectShield.reflect_hitbox_struct src/PerfectShield.asm:9; FTSpecialColl has nine native words */
void *srd_home_rmxPerfectShieldReflectHitbox(void) { return remix_ram_image_resolve(0x80512b58U); }

/* rmxRemix1pHighScoreBlock: Character.REMIX_1P_HIGH_SCORE_TABLE_BLOCK src/Character.asm:3388; read from BSR's Remix RAM image (remix_ram_i */
void *srd_home_rmxRemix1pHighScoreBlock(void)
{
    static uint8_t v[3120];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 3120; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x804a38f0U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxRemixBonus3HighScoreBlock: Bonus.REMIX_BONUS3_HIGH_SCORE_TABLE_BLOCK src/Bonus.asm:890; read from BSR's Remix RAM image (remix_ram_image_ */
void *srd_home_rmxRemixBonus3HighScoreBlock(void)
{
    static uint8_t v[404];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 404; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x804f73d0U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxRemixBonusHighScoreBlock: Bonus.REMIX_BONUS_HIGH_SCORE_TABLE_BLOCK src/Bonus.asm:864; read from BSR's Remix RAM image (remix_ram_image_* */
void *srd_home_rmxRemixBonusHighScoreBlock(void)
{
    static uint8_t v[16];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 16; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x804f28b0U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxRenderCharacterOffsetsCustom: Render.character_offsets_custom src/Render.asm:182; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxRenderCharacterOffsetsCustom(void)
{
    static uint8_t v[776];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 776; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x804002dcU + i * 1);
        done = 1;
    }
    return v;
}

/* rmxSeriesLogoColorTable: ResultsScreen.series_logo_color_table src/ResultsScreen.asm:589; read from BSR's Remix RAM image (remix_ram_im */
void *srd_home_rmxSeriesLogoColorTable(void) { return remix_ram_image_resolve(0x8053732cU); }

/* rmxSeriesLogoOffsetTable: ResultsScreen.series_logo_offset_table src/ResultsScreen.asm:553; read from BSR's Remix RAM image (remix_ram_i */
void *srd_home_rmxSeriesLogoOffsetTable(void) { return remix_ram_image_resolve(0x805371a8U); }

/* rmxSeriesLogoZoomTable: ResultsScreen.series_logo_zoom_table src/ResultsScreen.asm:625; read from BSR's Remix RAM image (remix_ram_ima */
void *srd_home_rmxSeriesLogoZoomTable(void) { return remix_ram_image_resolve(0x805374b0U); }

/* rmxSfxReplaceHardlandTable: SFXReplace.HARDLAND_SOUND_TABLE src/SFXReplace.asm:50; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSfxReplaceHardlandTable(void) { return remix_ram_image_resolve(0x8051810cU); }

/* rmxSfxReplaceLandTable: SFXReplace.LAND_SOUND_TABLE src/SFXReplace.asm:35; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSfxReplaceLandTable(void) { return remix_ram_image_resolve(0x805180d8U); }

/* rmxSfxReplaceStepTable: SFXReplace.STEP_SOUND_TABLE src/SFXReplace.asm:9; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSfxReplaceStepTable(void) { return remix_ram_image_resolve(0x80518078U); }

/* rmxShieldEggDefaultTable: Character.yoshi_egg_color.table src/Character.asm:3091; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxShieldEggDefaultTable(void)
{
    static uint16_t v[98];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 98; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x8049e3e4U + i * 2);
        done = 1;
    }
    return v;
}

/* rmxShieldEntryPalettes: Shield.alter_yoshi_egg_color_.table_entry_palettes src/Shield.asm:621; read from BSR's Remix RAM image (remix_ */
void *srd_home_rmxShieldEntryPalettes(void)
{
    static uint8_t v[64];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 64; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x804e0d04U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxShieldTableCustom: Shield.color_fix_.table_custom src/Shield.asm:159; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxShieldTableCustom(void) { return remix_ram_image_resolve(0x804e07c8U); }

/* rmxShieldTableFfa: Shield.color_fix_.table_ffa src/Shield.asm:146; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxShieldTableFfa(void) { return remix_ram_image_resolve(0x804e07a8U); }

/* rmxShieldTableTeam: Shield.color_fix_.table_team src/Shield.asm:153; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxShieldTableTeam(void) { return remix_ram_image_resolve(0x804e07b8U); }

/* rmxSizeBaseJumpHeightMultiplier: Size.base_jumping_height_multiplier src/Size.asm:54; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSizeBaseJumpHeightMultiplier(void) { return remix_ram_image_resolve(0x80504facU); }

/* rmxSizeBrakeForceMultiplier: Size.brake_force_multiplier src/Size.asm:49; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSizeBrakeForceMultiplier(void) { return remix_ram_image_resolve(0x80504f98U); }

/* rmxSizeDashMultiplier: Size.dashing_speed_multiplier src/Size.asm:50; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSizeDashMultiplier(void) { return remix_ram_image_resolve(0x80504f9cU); }

/* rmxSizeJumpHeightMultiplier: Size.jumping_height_multiplier src/Size.asm:53; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSizeJumpHeightMultiplier(void) { return remix_ram_image_resolve(0x80504fa8U); }

/* rmxSizeSecondJumpHeightMultiplier: Size.second_jumping_height_multiplier src/Size.asm:55; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSizeSecondJumpHeightMultiplier(void) { return remix_ram_image_resolve(0x80504fb0U); }

/* rmxSizeSecondJumpingHeightMultiplier: Size.second_jumping_height_multiplier src/Size.asm:55; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSizeSecondJumpingHeightMultiplier(void) { return remix_ram_image_resolve(0x80504fb0U); }

/* rmxSizeWalkingSpeedMultiplier: Size.walking_speed_multiplier src/Size.asm:48; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSizeWalkingSpeedMultiplier(void) { return remix_ram_image_resolve(0x80504f94U); }

/* rmxSizeWeightMult: Size.weight_multiplier src/Size.asm:56; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSizeWeightMult(void) { return remix_ram_image_resolve(0x80504fb4U); }

/* rmxSlippyHipTranslationMenuTable: Slippy.hip_translation_menu_table src/Slippy/SlippyHipTranslation.asm:32; read from BSR's Remix RAM image (rem */
void *srd_home_rmxSlippyHipTranslationMenuTable(void) { return remix_ram_image_resolve(0x80576780U); }

/* rmxSlippyHipTranslationTable: Slippy.hip_translation_table src/Slippy/SlippyHipTranslation.asm:21; read from BSR's Remix RAM image (remix_ra */
void *srd_home_rmxSlippyHipTranslationTable(void) { return remix_ram_image_resolve(0x805763a0U); }

/* rmxSmashketballPlayerSpawns: Smashketball.player_spawns src/Smashketball.asm:134; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSmashketballPlayerSpawns(void)
{
    static uint8_t v[4];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 4; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x80503898U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxSpawnNeutralTable: Spawn.neutral_table src/Spawn.asm:1714; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSpawnNeutralTable(void) { return remix_ram_image_resolve(0x80495438U); }

/* rmxSpawnOriginalTable: Spawn.original_table src/Spawn.asm:420; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSpawnOriginalTable(void) { return remix_ram_image_resolve(0x80493938U); }

/* rmxSpeedWaitingTimeTable: Speed.waiting_time_table src/Speed.asm:274; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxSpeedWaitingTimeTable(void)
{
    static uint8_t v[24];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 24; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x80517e68U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxStagesClassTable: Stages.class_table src/Stages.asm:4333; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxStagesClassTable(void)
{
    static uint8_t v[216];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 216; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x80457e6cU + i * 1);
        done = 1;
    }
    return v;
}

/* rmxStartWithItem: Item.start_with_item src/Item.asm:1722; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxStartWithItem(void) { return remix_ram_image_resolve(0x80453a48U); }

/* rmxStartWithTable: Item.start_with_table_ src/Item.asm:1698; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxStartWithTable(void) { return remix_ram_image_resolve(0x804539f8U); }

/* rmxTeamPanelTable: Teams.team_panel_table src/Teams.asm:30; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxTeamPanelTable(void) { return remix_ram_image_resolve(0x805151f0U); }

/* rmxTechOptionTable: AI.random_teching_.tech_option_table src/AI.asm:652; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxTechOptionTable(void) { return remix_ram_image_resolve(0x80518ae4U); }

/* rmxToggleBlastzoneGfx: Toggles.entry_blastzone_gfx src/Toggles.asm:2410; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleBlastzoneGfx(void)
{
    static uint32_t v[14];
    int i;
    for (i = 0; i < 14; i++) v[i] = remix_ram_image_read_word(0x804623bcU + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x804623bcU);   /* Menu.entry value word */
    return v;
}

/* rmxToggleCameraMode: Toggles.entry_camera_mode src/Toggles.asm:2558; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleCameraMode(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80467028U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80467028U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleDisableHud: Toggles.entry_disable_hud src/Toggles.asm:2399; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleDisableHud(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x8046210cU + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x8046210cU);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryAirDodge: Toggles.entry_air_dodge src/Toggles.asm:2432; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryAirDodge(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x804626a8U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x804626a8U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryBgmVolume: Toggles.entry_bgm_volume src/Toggles.asm:2464; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryBgmVolume(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80462bdcU + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462bdcU);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryFgmVolume: Toggles.entry_fgm_volume src/Toggles.asm:2465; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryFgmVolume(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80462c10U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462c10U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryFlashGuard: Toggles.entry_flash_guard src/Toggles.asm:2408; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryFlashGuard(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80462354U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462354U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryFps: Toggles.entry_fps src/Toggles.asm:2385; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryFps(void)
{
    static uint32_t v[15];
    int i;
    for (i = 0; i < 15; i++) v[i] = remix_ram_image_read_word(0x80461dc4U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80461dc4U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryFullResults: Toggles.entry_full_results src/Toggles.asm:2401; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryFullResults(void)
{
    static uint32_t v[16];
    int i;
    for (i = 0; i < 16; i++) v[i] = remix_ram_image_read_word(0x80462180U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462180U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryGameSpeed: Toggles.entry_game_speed src/Toggles.asm:2443; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryGameSpeed(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80462910U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462910U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryHitlag: Toggles.entry_hitlag src/Toggles.asm:2420; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryHitlag(void)
{
    static uint32_t v[12];
    int i;
    for (i = 0; i < 12; i++) v[i] = remix_ram_image_read_word(0x80462424U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462424U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryImprovedAI: Toggles.entry_improved_ai src/Toggles.asm:2428; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryImprovedAI(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x804625d4U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x804625d4U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryImprovedComboMeter: Toggles.entry_improved_combo_meter src/Toggles.asm:2390; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryImprovedComboMeter(void)
{
    static uint32_t v[16];
    int i;
    for (i = 0; i < 16; i++) v[i] = remix_ram_image_read_word(0x80461efcU + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80461efcU);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryMomentumSlide: Toggles.entry_momentum_slide src/Toggles.asm:2424; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryMomentumSlide(void)
{
    static uint32_t v[14];
    int i;
    for (i = 0; i < 14; i++) v[i] = remix_ram_image_read_word(0x804624f4U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x804624f4U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryParry: Toggles.entry_parry src/Toggles.asm:2436; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryParry(void)
{
    static uint32_t v[14];
    int i;
    for (i = 0; i < 14; i++) v[i] = remix_ram_image_read_word(0x80462784U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462784U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryPerfectShield: Toggles.entry_perfect_shield src/Toggles.asm:2435; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryPerfectShield(void)
{
    static uint32_t v[15];
    int i;
    for (i = 0; i < 15; i++) v[i] = remix_ram_image_read_word(0x80462748U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462748U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntrySaffronPokeRate: Toggles.entry_saffron_poke_rate src/Toggles.asm:2555; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntrySaffronPokeRate(void)
{
    static uint32_t v[16];
    int i;
    for (i = 0; i < 16; i++) v[i] = remix_ram_image_read_word(0x80466f74U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80466f74U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryShieldStun: Toggles.entry_shieldstun src/Toggles.asm:2425; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryShieldStun(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x8046252cU + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x8046252cU);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryTechChaseComboMeter: Toggles.entry_tech_chase_combo_meter src/Toggles.asm:2391; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryTechChaseComboMeter(void)
{
    static uint32_t v[16];
    int i;
    for (i = 0; i < 16; i++) v[i] = remix_ram_image_read_word(0x80461f3cU + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80461f3cU);   /* Menu.entry value word */
    return v;
}

/* rmxToggleEntryWhispyMode: Toggles.entry_whispy_mode src/Toggles.asm:2554; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleEntryWhispyMode(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80466f40U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80466f40U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleFlashZCancel: Toggles.entry_flash_on_z_cancel src/Toggles.asm:2384; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleFlashZCancel(void)
{
    static uint32_t v[15];
    int i;
    for (i = 0; i < 15; i++) v[i] = remix_ram_image_read_word(0x80461d88U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80461d88U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleGameSpeed: Toggles.entry_game_speed src/Toggles.asm:2443; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleGameSpeed(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80462910U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462910U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleImprovedAI: Toggles.entry_improved_ai src/Toggles.asm:2428; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleImprovedAI(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x804625d4U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x804625d4U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleJabLock: Toggles.entry_jab_lock src/Toggles.asm:2433; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleJabLock(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x804626dcU + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x804626dcU);   /* Menu.entry value word */
    return v;
}

/* rmxToggleModelDisplay: Toggles.entry_model_display src/Toggles.asm:2386; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleModelDisplay(void)
{
    static uint32_t v[14];
    int i;
    for (i = 0; i < 14; i++) v[i] = remix_ram_image_read_word(0x80461e00U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80461e00U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleNeutralSpawnsArr: Toggles.entry_neutral_spawns src/Toggles.asm:2394; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleNeutralSpawnsArr(void)
{
    static uint32_t v[14];
    int i;
    for (i = 0; i < 14; i++) v[i] = remix_ram_image_read_word(0x80461ff0U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80461ff0U);   /* Menu.entry value word */
    return v;
}

/* rmxTogglePKReflectCrashFix: Toggles.entry_pk_thunder_reflect_crash_fix src/Toggles.asm:2407; Menu.entry node, value word [1] = remix_toggl */
void *srd_home_rmxTogglePKReflectCrashFix(void)
{
    static uint32_t v[16];
    int i;
    for (i = 0; i < 16; i++) v[i] = remix_ram_image_read_word(0x8046230cU + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x8046230cU);   /* Menu.entry value word */
    return v;
}

/* rmxToggleParryArr: Toggles.entry_parry src/Toggles.asm:2436; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleParryArr(void)
{
    static uint32_t v[14];
    int i;
    for (i = 0; i < 14; i++) v[i] = remix_ram_image_read_word(0x80462784U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462784U);   /* Menu.entry value word */
    return v;
}

/* rmxTogglePerfectShieldArr: Toggles.entry_perfect_shield src/Toggles.asm:2435; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxTogglePerfectShieldArr(void)
{
    static uint32_t v[15];
    int i;
    for (i = 0; i < 15; i++) v[i] = remix_ram_image_read_word(0x80462748U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462748U);   /* Menu.entry value word */
    return v;
}

/* rmxTogglePracticeOverlay: Toggles.entry_practice_overlay src/Toggles.asm:2382; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxTogglePracticeOverlay(void)
{
    static uint32_t v[14];
    int i;
    for (i = 0; i < 14; i++) v[i] = remix_ram_image_read_word(0x80461d18U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80461d18U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleRage: Toggles.entry_rage src/Toggles.asm:2430; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleRage(void)
{
    static uint32_t v[12];
    int i;
    for (i = 0; i < 12; i++) v[i] = remix_ram_image_read_word(0x8046263cU + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x8046263cU);   /* Menu.entry value word */
    return v;
}

/* rmxToggleSingleButton: Toggles.entry_single_button_mode src/Toggles.asm:2446; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleSingleButton(void)
{
    static uint32_t v[15];
    int i;
    for (i = 0; i < 15; i++) v[i] = remix_ram_image_read_word(0x804629c0U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x804629c0U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleWhispyMode: Toggles.entry_whispy_mode src/Toggles.asm:2554; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleWhispyMode(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80466f40U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80466f40U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleWidescreen: Toggles.entry_widescreen src/Toggles.asm:2396; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleWidescreen(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80462060U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462060U);   /* Menu.entry value word */
    return v;
}

/* rmxToggleZCancelOpts: Toggles.entry_z_cancel_opts src/Toggles.asm:2426; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxToggleZCancelOpts(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80462560U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462560U);   /* Menu.entry value word */
    return v;
}

/* rmxTogglesEntryItemDropping: Toggles.entry_item_dropping src/Toggles.asm:2447; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxTogglesEntryItemDropping(void)
{
    static uint32_t v[16];
    int i;
    for (i = 0; i < 16; i++) v[i] = remix_ram_image_read_word(0x804629fcU + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x804629fcU);   /* Menu.entry value word */
    return v;
}

/* rmxTogglesEntryScreenshake: Toggles.entry_screenshake src/Toggles.asm:2409; Menu.entry node, value word [1] = remix_toggle_get */
void *srd_home_rmxTogglesEntryScreenshake(void)
{
    static uint32_t v[13];
    int i;
    for (i = 0; i < 13; i++) v[i] = remix_ram_image_read_word(0x80462388U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462388U);   /* Menu.entry value word */
    return v;
}

/* rmxTrainingOosInputsFrame1: Training.oos_inputs_frame_1 src/Training.asm:3014; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxTrainingOosInputsFrame1(void)
{
    static uint16_t v[24];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 24; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x804e3ab8U + i * 2);
        done = 1;
    }
    return v;
}

/* rmxTrainingOosInputsFrame2: Training.oos_inputs_frame_2 src/Training.asm:3029; read from BSR's Remix RAM image (remix_ram_image_*) */
void *srd_home_rmxTrainingOosInputsFrame2(void)
{
    static uint16_t v[24];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 24; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x804e3ae8U + i * 2);
        done = 1;
    }
    return v;
}

/* rmxTwelveCbCurrGame: TwelveCharBattle.config.current_game src/TwelveCharBattle.asm:45; read from BSR's Remix RAM image (remix_ram_i */
void *srd_home_rmxTwelveCbCurrGame(void) { return remix_ram_image_resolve(0x804f7f64U); }

/* rmxTwelveCbCurrentGame: TwelveCharBattle.config.current_game src/TwelveCharBattle.asm:45; read from BSR's Remix RAM image (remix_ram_i */
void *srd_home_rmxTwelveCbCurrentGame(void) { return remix_ram_image_resolve(0x804f7f64U); }

/* rmxTwelveCharBattleCurrentGame: TwelveCharBattle.config.current_game src/TwelveCharBattle.asm:45; read from BSR's Remix RAM image (remix_ram_i */
void *srd_home_rmxTwelveCharBattleCurrentGame(void) { return remix_ram_image_resolve(0x804f7f64U); }

/* rmxYLinkUSPLandingFSM: YoungLink.ylink_usp_landing_fsm src/YoungLink/YoungLink.asm:176; read from BSR's Remix RAM image (remix_ram_im */
void *srd_home_rmxYLinkUSPLandingFSM(void) { return remix_ram_image_resolve(0x80543a80U); }

/* rmxSizeMultiplierTable: Size.multiplier_table src/Size.asm:13. BSR keeps it static: accessor srdBsrSizeMultiplierTable from pc/patches */
extern void *srdBsrSizeMultiplierTable(void);
void *srd_home_rmxSizeMultiplierTable(void) { return srdBsrSizeMultiplierTable(); }

/* rmxSizeBaseMultiplierTable: Size.base_multiplier_table src/Size.asm:16. BSR keeps it static: accessor srdBsrSizeBaseMultiplierTable from p */
extern void *srdBsrSizeBaseMultiplierTable(void);
void *srd_home_rmxSizeBaseMultiplierTable(void) { return srdBsrSizeBaseMultiplierTable(); }

/* rmxSizeMatchStateTable: Size.match_state_table src/Size.asm:29 (0 NORMAL, 1 GIANT, 2 TINY, FTREMIX_SIZE_STATE_* in BSR ftremixhooks.h: */
extern void *srdBsrSizeMatchStateTable(void);
void *srd_home_rmxSizeMatchStateTable(void) { return srdBsrSizeMatchStateTable(); }

/* rmxSizeMultiplier: alias of rmxSizeMultiplierTable (same Remix symbol): Size.multiplier_table src/Size.asm:13. BSR keeps it stati */
extern void *srdBsrSizeMultiplierTable(void);
void *srd_home_rmxSizeMultiplier(void) { return srdBsrSizeMultiplierTable(); }

/* rmxSizeRunningSpeedMultiplier: Size.running_speed_multiplier src/Size.asm:52 (float32 0.36664); read from BSR's Remix RAM image (remix_ram_im */
void *srd_home_rmxSizeRunningSpeedMultiplier(void) { return remix_ram_image_resolve(0x80504fa4U); }

/* rmxTripFlag: Tripping.asm tripping.player_trip_flag (src/Tripping.asm:106, 0x8050fcb4, u8 per port); BSR keeps it in static */
extern void *srdBsrTrippingFlagTable(void);
void *srd_home_rmxTripFlag(void) { return srdBsrTrippingFlagTable(); }

/* rmxPlayerTripFlag: alias of rmxTripFlag (same Remix symbol): Tripping.asm tripping.player_trip_flag (src/Tripping.asm:106, 0x8050 */
extern void *srdBsrTrippingFlagTable(void);
void *srd_home_rmxPlayerTripFlag(void) { return srdBsrTrippingFlagTable(); }

/* rmxBgmSafeID: BGM.asm safe_id (src/BGM.asm:1445, 0x80489848, s32 per BGM player); BSR keeps it in static sSYAudioRemixSafeBG */
extern void *srdBsrBgmSafeIDTable(void);
void *srd_home_rmxBgmSafeID(void) { return srdBsrBgmSafeIDTable(); }

/* rmxBgmSafeId: alias of rmxBgmSafeID (same Remix symbol): BGM.asm safe_id (src/BGM.asm:1445, 0x80489848, s32 per BGM player); */
extern void *srdBsrBgmSafeIDTable(void);
void *srd_home_rmxBgmSafeId(void) { return srdBsrBgmSafeIDTable(); }

/* rmxFGMPlay: FGM.asm play_ requests the low 16 bits of the ID and discards the handle. */
extern void rmxFGMPlaySound(unsigned short);
void srd_fn_rmxFGMPlay(int32_t fgm_id) { rmxFGMPlaySound((unsigned short)fgm_id); }

/* rmxTranslationMultiplier: command.asm translation_multiplier_.multiplier_table (f32 per port, read by the TransN physics); BSR keeps it  */
extern void *srdBsrTranslationMultiplierTable(void);
void *srd_home_rmxTranslationMultiplier(void) { return srdBsrTranslationMultiplierTable(); }

/* rmxAnnouncerToggle: PokemonAnnouncer.asm toggle_announcer_ (0x80511104): v0 = 1 when Toggles.entry_announcer_mode is OFF (2), 0 wh */
extern int ifRemixAnnouncerIsActive(void);
int32_t srd_fn_rmxAnnouncerToggle(void) { return !ifRemixAnnouncerIsActive(); }

/* rmxPokemonAnnouncerToggle: PokemonAnnouncer.asm toggle_announcer_ (0x80511104): v0 = 1 when Toggles.entry_announcer_mode is OFF (2), 0 wh */
extern int ifRemixAnnouncerIsActive(void);
int32_t srd_fn_rmxPokemonAnnouncerToggle(void) { return !ifRemixAnnouncerIsActive(); }

#ifndef SRD_OVERRIDE_srdAnnouncerSilent
/* rmxPokemonAnnouncerToggleAnnouncer: PokemonAnnouncer.asm toggle_announcer_ (0x80511104): v0 = 1 when Toggles.entry_announcer_mode is OFF (2), 0 wh */
extern int ifRemixAnnouncerIsActive(void);
int32_t srd_fn_rmxPokemonAnnouncerToggleAnnouncer(void) { return !ifRemixAnnouncerIsActive(); }
#endif

/* rmxToggleHitlag: Toggles.entry_hitlag (0x80462424); the parent reads its value word 0x80462428 = remix_toggle_get */
void *srd_home_rmxToggleHitlag(void)
{
    static int32_t v;
    v = (int32_t)remix_toggle_get(0x80462424U);   /* Menu.entry value word */
    return &v;
}

/* rmxToggleShieldStun: Toggles.entry_shieldstun (0x8046252c); the parent reads its value word 0x80462530 = remix_toggle_get */
void *srd_home_rmxToggleShieldStun(void)
{
    static int32_t v;
    v = (int32_t)remix_toggle_get(0x8046252cU);   /* Menu.entry value word */
    return &v;
}

/* rmxAirDodgeAirDashPortArray: AirDodge.air_dash_player_port_array src/AirDodge.asm (one byte per port). BSR keeps it static: accessor srdBsr */
extern void *srdBsrAirDodgeAirDashPortArray(void);
void *srd_home_rmxAirDodgeAirDashPortArray(void) { return srdBsrAirDodgeAirDashPortArray(); }

/* rmxKirbyHatsSpawnWithHat: KirbyHats.spawn_with_hat src/KirbyHats.asm (per port; 0x29 = the magic hat, BSR FTREMIX_KIRBYSPAWN_PANEL_MAGIC */
extern void *srdBsrKirbyHatsSpawnWithHat(void);
void *srd_home_rmxKirbyHatsSpawnWithHat(void) { return srdBsrKirbyHatsSpawnWithHat(); }

/* rmxKirbyHatsMagicHatOn: KirbyHats.magic_hat_on src/KirbyHats.asm (word per port). Accessor srdBsrKirbyHatsMagicHatOn from pc/patches/d */
extern void *srdBsrKirbyHatsMagicHatOn(void);
void *srd_home_rmxKirbyHatsMagicHatOn(void) { return srdBsrKirbyHatsMagicHatOn(); }

/* rmxKirbyHatsTauntLosesPower: KirbyHats.taunt_loses_power src/KirbyHats.asm (word per port). Accessor srdBsrKirbyHatsTauntLosesPower from pc */
extern void *srdBsrKirbyHatsTauntLosesPower(void);
void *srd_home_rmxKirbyHatsTauntLosesPower(void) { return srdBsrKirbyHatsTauntLosesPower(); }

/* rmxCharEnvColorOverrideTable: CharEnvColor.override_table src/CharEnvColor.asm (word per port). Accessor srdBsrCharEnvColorOverrideTable fro */
extern void *srdBsrCharEnvColorOverrideTable(void);
void *srd_home_rmxCharEnvColorOverrideTable(void) { return srdBsrCharEnvColorOverrideTable(); }

/* rmxCharEnvColorStateTable: CharEnvColor.state_table src/CharEnvColor.asm (override_table + 0x20; 0 NORMAL, 1 CLOAKED, 2 NONE, 3 DARK, the */
extern void *srdBsrCharEnvColorStateTable(void);
void *srd_home_rmxCharEnvColorStateTable(void) { return srdBsrCharEnvColorStateTable(); }

/* rmxVsRemixModeFlag: VsRemixMenu.vs_mode_flag src/VsRemixMenu.asm (0 default, 1 12CB, 2 Tag Team, 3 King of the Hill, 4 Smashketbal */
extern void *srdBsrVsRemixModeFlag(void);
void *srd_home_rmxVsRemixModeFlag(void) { return srdBsrVsRemixModeFlag(); }

/* rmxBGMSafeId: alias of rmxBgmSafeID (same Remix symbol, the M6 seam's spelling): BGM.asm safe_id (src/BGM.asm:1445, 0x804898 */
extern void *srdBsrBgmSafeIDTable(void);
void *srd_home_rmxBGMSafeId(void) { return srdBsrBgmSafeIDTable(); }

/* rmxEggEffectOffset: 0x801886C0 is the vanilla Vec3f initialiser of ftCommonGuardUpdateShieldVars (decomp src/ft/ftcommon/ftcommong */
static const float srd_rodata_rmxEggEffectOffset[] = { 0.0F,0.0F,0.0F };
void *srd_home_rmxEggEffectOffset(void) { return (void *)srd_rodata_rmxEggEffectOffset; }

/* rmxRageAttackerDamage: Rage.asm attacker_damage_percent (src/Rage.asm:2, s32): set at the hit points (Rage.asm:33/72/96), read at :13 */
extern void *srdBsrRageAttackerPercent(void);
void *srd_home_rmxRageAttackerDamage(void) { return srdBsrRageAttackerPercent(); }

/* rmxItemPokemonSlots: Item.POKEMON_SLOTS (0x80454028); BSR keeps it in static sITRemixPokemonSlots, reached through srdBsrPokemonSlo */
extern void *srdBsrPokemonSlots(void);
void *srd_home_rmxItemPokemonSlots(void) { return srdBsrPokemonSlots(); }

/* rmxLucasPsiMagnetStruct: Lucas.psi_magnet_struct_lucas (0x8054B860): BSR ft/ftremix/lucas/ftremixlucasdsp.c sFTRemixLucasPsiMagnetColl, */
extern void *srdBsrLucasPsiMagnetColl(void);
void *srd_home_rmxLucasPsiMagnetStruct(void) { return srdBsrLucasPsiMagnetColl(); }

/* rmxYLinkBombDesc: YoungLinkDSP.item_info_array. Use the port's file 1 via ftRemixLinkSharedBombFile for Young Link or fall back  */
extern void *srdBsrYLinkBombDesc(void);
void *srd_home_rmxYLinkBombDesc(void) { return srdBsrYLinkBombDesc(); }

/* rmxELinkBombDesc: LinkShared.bomb_struct_elink. Use the port's file 1 via ftRemixLinkSharedBombFile for E Link or fall back to t */
extern void *srdBsrELinkBombDesc(void);
void *srd_home_rmxELinkBombDesc(void) { return srdBsrELinkBombDesc(); }

/* rmxJLinkBombDesc: LinkShared.bomb_struct_jlink. Use the port's file 1 via ftRemixLinkSharedBombFile for J Link or fall back to t */
extern void *srdBsrJLinkBombDesc(void);
void *srd_home_rmxJLinkBombDesc(void) { return srdBsrJLinkBombDesc(); }

/* rmxYLinkBombchuStatusDescs: YoungLinkDSP.item_state_table: BSR ft/ftremix/younglink/ftremixyounglink.c dFTRemixYoungLinkBombchuStatusDescs */
extern void *srdBsrYLinkBombchuStatusDescs(void);
void *srd_home_rmxYLinkBombchuStatusDescs(void) { return srdBsrYLinkBombchuStatusDescs(); }

/* rmxChargeSmashLogic: ChargeSmashAttacks.asm smash_attack_logic = BSR ft/ftremix/ftremixchargesmash.c ftRemixChargeSmashLogic (BSR's */
extern void ftRemixChargeSmashLogic(void *); typedef struct GObj GObj;
void srd_fn_rmxChargeSmashLogic(GObj *fighter_gobj) { ftRemixChargeSmashLogic(fighter_gobj); }

/* rmxSlippyAnimatePartYMultiplier: Slippy.asm animate_part_y_multiplier_(joint, mult): mult is the f32 bit pattern from the hip translation table */
extern void gcRemixPlayDObjAnimJointScaledY(void *, float); typedef struct DObj DObj;
void srd_fn_rmxSlippyAnimatePartYMultiplier(DObj *dobj, uint32_t mult) { gcRemixPlayDObjAnimJointScaledY(dobj, srd_u32_bits_to_f32(mult)); }

/* rmxWarioCheckBodySlamInvincible: Wario.asm check_body_slam_invincible_ (Wario.asm:557) = BSR ft/ftremix/ftremixhitrecoil.c ftRemixHitRecoilIsBo */
extern int ftRemixHitRecoilIsBodySlamInvincible(void *); typedef struct FTStruct FTStruct;
int32_t srd_fn_rmxWarioCheckBodySlamInvincible(FTStruct *fp) { return ftRemixHitRecoilIsBodySlamInvincible(fp); }

/* rmxDSamusSetAerialCharge: DSamusNSP.set_aerial_charge = BSR ft/ftremix/dsamus/ftremixdsamushooks.c static ftRemixDSamusNSPAirChargeSetSt */
extern void *srdBsrDSamusAirChargeSetStatus(void);
void srd_fn_rmxDSamusSetAerialCharge(GObj *fighter_gobj) { ((void (*)(GObj *))srdBsrDSamusAirChargeSetStatus())(fighter_gobj); }

/* rmxJNessPKFireWeaponDesc: NessShared.pkfire1_struct / pkfire1_struct_lucas: the vanilla PK Fire WPDesc with the clone's own file. BSR bu */
extern void *srdAdaptPKFireDesc(void);
void *srd_home_rmxJNessPKFireWeaponDesc(void) { return srdAdaptPKFireDesc(); }

/* rmxLucasPKFireWeaponDesc: NessShared.pkfire1_struct / pkfire1_struct_lucas: the vanilla PK Fire WPDesc with the clone's own file. BSR bu */
extern void *srdAdaptPKFireDesc(void);
void *srd_home_rmxLucasPKFireWeaponDesc(void) { return srdAdaptPKFireDesc(); }

/* rmxKirbyCutterWeaponDescJKirby: JigglypuffKirbyShared.upspecial_struct_jkirby: the vanilla cutter WPDesc with J Kirby's main file; BSR builds  */
extern void *srdAdaptKirbyCutterDesc(void);
void *srd_home_rmxKirbyCutterWeaponDescJKirby(void) { return srdAdaptKirbyCutterDesc(); }

/* rmxYoshiStarJYoshiDesc: YoshiShared.downspecial_struct_jyoshi / downspecial_struct_dedede: the vanilla star WPDesc with the clone's ow */
extern void *srdAdaptYoshiStarDesc(void);
void *srd_home_rmxYoshiStarJYoshiDesc(void) { return srdAdaptYoshiStarDesc(); }

/* rmxYoshiStarDededeDesc: YoshiShared.downspecial_struct_jyoshi / downspecial_struct_dedede: the vanilla star WPDesc with the clone's ow */
extern void *srdAdaptYoshiStarDesc(void);
void *srd_home_rmxYoshiStarDededeDesc(void) { return srdAdaptYoshiStarDesc(); }

/* rmxPikaThunderDesc2D: PikaShared.thunder_special_struct_1 src/pikashared.asm:577: the vanilla WPDesc with the clone's own file; BSR  */
extern void *srdAdaptPikaThunderDesc(void);
void *srd_home_rmxPikaThunderDesc2D(void) { return srdAdaptPikaThunderDesc(); }

/* rmxPikaThunderDescJPika: PikaShared.thunder_special_struct_1_jpika src/pikashared.asm:599: the vanilla WPDesc with the clone's own file */
extern void *srdAdaptPikaThunderDesc(void);
void *srd_home_rmxPikaThunderDescJPika(void) { return srdAdaptPikaThunderDesc(); }

/* rmxPikaJoltAirDescJPika: PikaShared.thunder_jolt_special_struct_1_jpika src/pikashared.asm:619: the vanilla WPDesc with the clone's own */
extern void *srdAdaptPikaJoltAirDesc(void);
void *srd_home_rmxPikaJoltAirDescJPika(void) { return srdAdaptPikaJoltAirDesc(); }

/* rmxPikaJoltGroundDescJPika: PikaShared.thunder_jolt_special_struct_2_jpika src/pikashared.asm:626: the vanilla WPDesc with the clone's own */
extern void *srdAdaptPikaJoltGroundDesc(void);
void *srd_home_rmxPikaJoltGroundDescJPika(void) { return srdAdaptPikaJoltGroundDesc(); }

/* rmxYLinkBoomerangDesc: LinkShared.boomerang_struct(_elink/_jlink): the vanilla boomerang WPDesc with the clone's own file; BSR builds */
extern void *srdAdaptLinkBoomerangDesc(void);
void *srd_home_rmxYLinkBoomerangDesc(void) { return srdAdaptLinkBoomerangDesc(); }

/* rmxELinkBoomerangDesc: LinkShared.boomerang_struct(_elink/_jlink): the vanilla boomerang WPDesc with the clone's own file; BSR builds */
extern void *srdAdaptLinkBoomerangDesc(void);
void *srd_home_rmxELinkBoomerangDesc(void) { return srdAdaptLinkBoomerangDesc(); }

/* rmxJLinkBoomerangDesc: LinkShared.boomerang_struct(_elink/_jlink): the vanilla boomerang WPDesc with the clone's own file; BSR builds */
extern void *srdAdaptLinkBoomerangDesc(void);
void *srd_home_rmxJLinkBoomerangDesc(void) { return srdAdaptLinkBoomerangDesc(); }

/* rmxYLinkSpinAttackWeaponDesc: LinkShared up special WPDesc per clone: the vanilla spin attack WPDesc with the clone's own file; BSR builds i */
extern void *srdAdaptLinkSpinAttackDesc(void);
void *srd_home_rmxYLinkSpinAttackWeaponDesc(void) { return srdAdaptLinkSpinAttackDesc(); }

/* rmxELinkSpinAttackWeaponDesc: LinkShared up special WPDesc per clone: the vanilla spin attack WPDesc with the clone's own file; BSR builds i */
extern void *srdAdaptLinkSpinAttackDesc(void);
void *srd_home_rmxELinkSpinAttackWeaponDesc(void) { return srdAdaptLinkSpinAttackDesc(); }

/* rmxJLinkSpinAttackWeaponDesc: LinkShared up special WPDesc per clone: the vanilla spin attack WPDesc with the clone's own file; BSR builds i */
extern void *srdAdaptLinkSpinAttackDesc(void);
void *srd_home_rmxJLinkSpinAttackWeaponDesc(void) { return srdAdaptLinkSpinAttackDesc(); }

/* rmxSamusBombDescDSamus: SamusShared bomb WPDesc per clone: the vanilla bomb WPDesc with the clone's own file; BSR builds it per call ( */
extern void *srdAdaptSamusBombDesc(void);
void *srd_home_rmxSamusBombDescDSamus(void) { return srdAdaptSamusBombDesc(); }

/* rmxSamusBombDescJSamus: SamusShared bomb WPDesc per clone: the vanilla bomb WPDesc with the clone's own file; BSR builds it per call ( */
extern void *srdAdaptSamusBombDesc(void);
void *srd_home_rmxSamusBombDescJSamus(void) { return srdAdaptSamusBombDesc(); }

/* rmxSamusBombDescESamus: SamusShared bomb WPDesc per clone: the vanilla bomb WPDesc with the clone's own file; BSR builds it per call ( */
extern void *srdAdaptSamusBombDesc(void);
void *srd_home_rmxSamusBombDescESamus(void) { return srdAdaptSamusBombDesc(); }

/* rmxDSamusGrappleDesc: SamusShared.dsamus_grapple_anim_gfx_struct: the vanilla grapple glow EFDesc with Dark Samus's file; BSR builds */
extern void *srdAdaptDSamusGrappleDesc(void);
void *srd_home_rmxDSamusGrappleDesc(void) { return srdAdaptDSamusGrappleDesc(); }

/* rmxNessTrailDescJNess: NessShared PK Thunder trail EFDesc per clone: the vanilla trail EFDesc with the clone's own file; BSR builds i */
extern void *srdAdaptNessTrailDesc(void);
void *srd_home_rmxNessTrailDescJNess(void) { return srdAdaptNessTrailDesc(); }

/* rmxNessTrailDescLucas: NessShared PK Thunder trail EFDesc per clone: the vanilla trail EFDesc with the clone's own file; BSR builds i */
extern void *srdAdaptNessTrailDesc(void);
void *srd_home_rmxNessTrailDescLucas(void) { return srdAdaptNessTrailDesc(); }

/* rmxYoshiEggThrowJYoshiDesc: YoshiShared.upspecial_struct_jyoshi: the vanilla egg throw WPDesc with J Yoshi's file; BSR builds it per call  */
extern void *srdAdaptYoshiEggDesc(void);
void *srd_home_rmxYoshiEggThrowJYoshiDesc(void) { return srdAdaptYoshiEggDesc(); }

/* rmxWolfReflectorDesc: Wolf.wolf_reflect_graphic_struct src/Wolf/Wolf.asm:473: the vanilla reflector EFDesc with the clone's own file */
extern void *srdAdaptReflectorDesc(void);
void *srd_home_rmxWolfReflectorDesc(void) { return srdAdaptReflectorDesc(); }

/* rmxSlippyReflectorDesc: Wolf.slippy_reflect_graphic_struct src/Wolf/Wolf.asm:514: the vanilla reflector EFDesc with the clone's own fi */
extern void *srdAdaptReflectorDesc(void);
void *srd_home_rmxSlippyReflectorDesc(void) { return srdAdaptReflectorDesc(); }

/* rmxSceneCurrByte: 0x800A4AD0 = gSCManagerSceneData.scene_curr (Global.current_screen); accessor in pc/patches/decomp/m6-0009-rmx */
extern void *srdBsrSceneCurrByte(void);
void *srd_home_rmxSceneCurrByte(void) { return srdBsrSceneCurrByte(); }

/* rmxVSBattleByte: 0x800A4D0B = gSCManagerTransferBattleState.game_rules (+3); accessor in pc/patches/decomp/m6-0009-rmxStaminaEg */
extern void *srdBsrTransferBattleRulesByte(void);
void *srd_home_rmxVSBattleByte(void) { return srdBsrTransferBattleRulesByte(); }

/* rmxKirbyHatIdTable: 0x8058EF10 = KirbyHats.spawn_with_hat, the same storage as rmxKirbyHatsSpawnWithHat (panel numbering: 41 = "?? */
extern void *srdBsrKirbyHatsSpawnWithHat(void);
void *srd_home_rmxKirbyHatIdTable(void) { return srdBsrKirbyHatsSpawnWithHat(); }

/* rmxKirbyInhaleTable: Character.kirby_inhale_struct.table (0xC-byte rows); BSR's FTKirbyCopy copy of it, accessor in pc/patches/deco */
extern void *srdBsrKirbyCopyTable(void);
void *srd_home_rmxKirbyInhaleTable(void) { return srdBsrKirbyCopyTable(); }

/* rmxSPModeFlag: SinglePlayerModes src/SinglePlayerModes.asm:31 starts at SinglePlayerModes.singleplayer_mode_flag (5 = All-Sta */
extern void *srdBsrSPModeFlag(void);
void *srd_home_rmxSPModeFlag(void) { return srdBsrSPModeFlag(); }

/* rmxSPEnemyPort: SinglePlayerEnemy.enemy_port (0 = none, 1..4 = port + 1); accessor in pc/patches/decomp/m6-0014 */
extern void *srdBsrSPEnemyPort(void);
void *srd_home_rmxSPEnemyPort(void) { return srdBsrSPEnemyPort(); }

/* rmxSPAllstarPercent: SinglePlayerModes.allstar_percent (carried between All-Star rounds); accessor in pc/patches/decomp/m6-0014 */
extern void *srdBsrSPAllstarPercent(void);
void *srd_home_rmxSPAllstarPercent(void) { return srdBsrSPAllstarPercent(); }

/* rmxSceneByte13: 0x800A4AE3 = gSCManagerSceneData + 0x13 = player (u8); accessor in pc/patches/decomp/m6-0014 */
extern void *srdBsrSceneByte13(void);
void *srd_home_rmxSceneByte13(void) { return srdBsrSceneByte13(); }

/* rmxTrainingEntryTable: 0x804E11D4 = Training entry pointers by port (u32 words [3] percent, [4] spawn, [7] facing, [8] ledge); word i */
extern void *srdBsrTrainingEntryTable(void);
void *srd_home_rmxTrainingEntryTable(void) { return srdBsrTrainingEntryTable(); }

/* rmxTrainingPortTable: 0x804E4884 = Training record pointers by port (word [1] Reset Sets Percent); word images in pc/patches/decomp/ */
extern void *srdBsrTrainingPortTable(void);
void *srd_home_rmxTrainingPortTable(void) { return srdBsrTrainingPortTable(); }

/* rmxVsModeFlag: alias of rmxVsRemixModeFlag (same Remix symbol): VsRemixMenu.vs_mode_flag src/VsRemixMenu.asm (0 default, 1 12 */
extern void *srdBsrVsRemixModeFlag(void);
void *srd_home_rmxVsModeFlag(void) { return srdBsrVsRemixModeFlag(); }

/* rmxBGMSceneData: 0x800A50E8 = gSCManagerBattleState (a pointer; byte 1 = gkind); accessor in pc/patches/decomp/m6-0021-rmxCasin */
extern void *srdBsrBattleStatePtr(void);
void *srd_home_rmxBGMSceneData(void) { return srdBsrBattleStatePtr(); }

/* rmxBGMBattleState: *0x80131300 = the stage file; +0x7C the song: a native image filled per call; accessor in pc/patches/decomp/m6 */
extern void *srdBsrBgmStageFile(void);
void *srd_home_rmxBGMBattleState(void) { return srdBsrBgmStageFile(); }

/* rmxStagesDefaultMusic: Stages.default_music_track_table as native s16; accessor in pc/patches/decomp/m6-0023-rmxBGMAlternateMusic.pat */
extern void *srdBsrBgmDefaultMusic(void);
void *srd_home_rmxStagesDefaultMusic(void) { return srdBsrBgmDefaultMusic(); }

/* rmxStagesAltMusic: Stages.alternate_music_table as native s16[4] per stage; accessor in pc/patches/decomp/m6-0023-rmxBGMAlternate */
extern void *srdBsrBgmAltMusic(void);
void *srd_home_rmxStagesAltMusic(void) { return srdBsrBgmAltMusic(); }

/* rmxBGMDefaultTrack: BGM.default_track; accessor in pc/patches/decomp/m6-0023-rmxBGMAlternateMusic.patch */
extern void *srdBsrBgmDefaultTrack(void);
void *srd_home_rmxBGMDefaultTrack(void) { return srdBsrBgmDefaultTrack(); }

/* rmxBGMRandomDisabled: BGM.random_disabled; accessor in pc/patches/decomp/m6-0023-rmxBGMAlternateMusic.patch */
extern void *srdBsrBgmRandomDisabled(void);
void *srd_home_rmxBGMRandomDisabled(void) { return srdBsrBgmRandomDisabled(); }

/* rmxBGMCurrentTrack: BGM.current_track = BSR's previous stage pick (Salty Runback); accessor in pc/patches/decomp/m6-0023-rmxBGMAlt */
extern void *srdBsrBgmCurrentTrack(void);
void *srd_home_rmxBGMCurrentTrack(void) { return srdBsrBgmCurrentTrack(); }

/* rmxTogglesPreserveSalty: Toggles.entry_preserve_salty_song as a word image; accessor in pc/patches/decomp/m6-0023-rmxBGMAlternateMusic. */
extern void *srdBsrBgmPreserveSalty(void);
void *srd_home_rmxTogglesPreserveSalty(void) { return srdBsrBgmPreserveSalty(); }

/* rmxGameEndIsSaltyRunback: GameEnd.is_salty_runback (copy per call); accessor in pc/patches/decomp/m6-0023-rmxBGMAlternateMusic.patch */
extern void *srdBsrBgmIsSaltyRunback(void);
void *srd_home_rmxGameEndIsSaltyRunback(void) { return srdBsrBgmIsSaltyRunback(); }

/* rmxPKThunderHeadJNessDesc: NessShared.pkthunder_special_struct1: the vanilla WPDesc with the clone's own file; BSR builds it per call (ft */
extern void *srdAdaptPKThunderHeadDesc(void);
void *srd_home_rmxPKThunderHeadJNessDesc(void) { return srdAdaptPKThunderHeadDesc(); }

/* rmxPKThunderHeadLucasDesc: NessShared.pkthunder_special_struct1_lucas: the vanilla WPDesc with the clone's own file; BSR builds it per ca */
extern void *srdAdaptPKThunderHeadDesc(void);
void *srd_home_rmxPKThunderHeadLucasDesc(void) { return srdAdaptPKThunderHeadDesc(); }

/* rmxPKThunderTrailJNessDesc: NessShared.pkthunder_special_struct2: the vanilla WPDesc with the clone's own file; BSR builds it per call (ft */
extern void *srdAdaptPKThunderTrailDesc(void);
void *srd_home_rmxPKThunderTrailJNessDesc(void) { return srdAdaptPKThunderTrailDesc(); }

/* rmxPKThunderTrailLucasDesc: NessShared.pkthunder_special_struct2_lucas: the vanilla WPDesc with the clone's own file; BSR builds it per ca */
extern void *srdAdaptPKThunderTrailDesc(void);
void *srd_home_rmxPKThunderTrailLucasDesc(void) { return srdAdaptPKThunderTrailDesc(); }

/* rmxCrashNSPShieldHitRoutine: Remix routine CrashNSP.shield_hit_routine_ (0x8057FB20), void(GObj *), is BSR's static ftRemixCrashNSPShieldHi */
extern void srd_bsr_ftRemixCrashNSPShieldHit(void *);
void srd_fn_rmxCrashNSPShieldHitRoutine(GObj *gobj) { srd_bsr_ftRemixCrashNSPShieldHit(gobj); }

/* rmxConkerNSPGroundEndInitial: Remix routine ConkerNSP.ground_end_initial_ (0x80556930), void(GObj *), is BSR's static ftRemixConkerNSPGround */
extern void srd_bsr_ftRemixConkerNSPGroundEndInitial(void *);
void srd_fn_rmxConkerNSPGroundEndInitial(GObj *gobj) { srd_bsr_ftRemixConkerNSPGroundEndInitial(gobj); }

/* rmxCommandHitboxDirTable: Command.hitbox_direction_.apply_direction_.hitbox_dir_table src/Command.asm: per-port pointers to 4-word rows; */
extern void *srdBsrCommandHitboxDirs(void);
void *srd_home_rmxCommandHitboxDirTable(void)
{
    static int32_t *rows[4];
    int32_t (*b)[4] = (int32_t (*)[4])srdBsrCommandHitboxDirs();
    int i;
    for (i = 0; i < 4; i++) rows[i] = b[i];
    return rows;
}

/* rmxCommandHitboxFGMTable: Command.set_hitbox_fgm_.apply_fgm_.hitbox_fgm_table: per-port pointers to 4 halfword rows (-1 = none, BSR's FT */
extern void *srdBsrCommandHitboxFGMs(void);
void *srd_home_rmxCommandHitboxFGMTable(void)
{
    static uint16_t *rows[4];
    uint16_t (*b)[4] = (uint16_t (*)[4])srdBsrCommandHitboxFGMs();
    int i;
    for (i = 0; i < 4; i++) rows[i] = b[i];
    return rows;
}

/* rmxKnockbackRandomTable: Knockback.random_table: per-port pointers to u16 angle rows indexed by action id */
extern void *srdBsrKnockbackAngles(void);
void *srd_home_rmxKnockbackRandomTable(void)
{
    static uint16_t *rows[4];
    uint16_t (*b)[512] = (uint16_t (*)[512])srdBsrKnockbackAngles();
    int i;
    for (i = 0; i < 4; i++) rows[i] = b[i];
    return rows;
}

/* rmxKnockbackStateTable: Knockback.state_table: one word per port, nonzero when the CSS panel's random knockback is on */
extern int gmRemixPanelGet(int option, int player);
void *srd_home_rmxKnockbackStateTable(void)
{
    static uint32_t v[4];
    int i;
    for (i = 0; i < 4; i++) v[i] = (uint32_t)(gmRemixPanelGet(REMIX_PANEL_KNOCKBACK, i) != 0);
    return v;
}

/* rmxSonicClassicTable: Sonic.classic_table: one byte per port, nonzero for Classic Sonic */
extern int ftRemixSonicIsClassic(int player);
void *srd_home_rmxSonicClassicTable(void)
{
    static uint8_t v[4];
    int i;
    for (i = 0; i < 4; i++) v[i] = (uint8_t)(ftRemixSonicIsClassic(i) != 0);
    return v;
}

/* rmxChargeSmashFighterArray: ChargeSmashAttacks.charged_smash_fighter_array: [port*2] = charge frames, same layout as BSR's state */
extern void *srdBsrChargeStates(void);
void *srd_home_rmxChargeSmashFighterArray(void) { return srdBsrChargeStates(); }

/* rmxCharacterThrownHitboxTable: Character.thrown_hitbox.table src/Character.asm:1907: s32 per fighter id, the id whose thrown hitbox script ap */
void *srd_home_rmxCharacterThrownHitboxTable(void) { return remix_ram_image_resolve(0x8049c0c0U); }

/* rmxZoomTimer: Zoom.zoom_timer: s32 frames left of the special zoom; BSR keeps the same word */
extern void *srdBsrSpecialZoomTimer(void);
void *srd_home_rmxZoomTimer(void) { return srdBsrSpecialZoomTimer(); }

/* rmxZoomOffset: Zoom.zoomed_in_camera_offset x, y: two f32, the same layout as BSR's Vec2f */
extern void *srdBsrSpecialZoomOffset(void);
void *srd_home_rmxZoomOffset(void) { return srdBsrSpecialZoomOffset(); }

/* rmxCameraPanOffsets: Camera.vs_pause_pan_ offsets: four f32 (x, y, dist, fov), the same order as BSR's struct */
extern void *srdBsrCameraPanOffsets(void);
void *srd_home_rmxCameraPanOffsets(void) { return srdBsrCameraPanOffsets(); }

/* rmxCameraFovy: Camera.vs_pause_pan_ writes gGMCameraStruct.fovy (vanilla 0x80131460 + fovy) */
extern char gGMCameraStruct[];
void *srd_home_rmxCameraFovy(void) { return gGMCameraStruct + 72; }   /* &gGMCameraStruct.fovy */

/* rmxSwordTrailTable: SwordTrail.sword_trail_table: per trail id pointers to 0x14-byte entries (start/end/colours read here) */
extern void *srdAdaptSwordTrailTable(void);
void *srd_home_rmxSwordTrailTable(void) { return srdAdaptSwordTrailTable(); }

/* rmxSizeDashDecelMultiplier: Size.dash_decel_multiplier src/Size.asm:51; read from BSR's Remix RAM image */
void *srd_home_rmxSizeDashDecelMultiplier(void) { return remix_ram_image_resolve(0x80504fa0U); }

/* rmxChargeDescDSamus: SamusShared.charge_anim_struct / MewtwoNSP.projectile_struct: the clone WPDesc */
extern void *srdAdaptChargeShotDesc(void);
void *srd_home_rmxChargeDescDSamus(void) { return srdAdaptChargeShotDesc(); }

/* rmxChargeDescJSamus: SamusShared.charge_anim_struct / MewtwoNSP.projectile_struct: the clone WPDesc */
extern void *srdAdaptChargeShotDesc(void);
void *srd_home_rmxChargeDescJSamus(void) { return srdAdaptChargeShotDesc(); }

/* rmxChargeDescESamus: SamusShared.charge_anim_struct / MewtwoNSP.projectile_struct: the clone WPDesc */
extern void *srdAdaptChargeShotDesc(void);
void *srd_home_rmxChargeDescESamus(void) { return srdAdaptChargeShotDesc(); }

/* rmxChargeDescMewtwo: SamusShared.charge_anim_struct / MewtwoNSP.projectile_struct: the clone WPDesc */
extern void *srdAdaptChargeShotDesc(void);
void *srd_home_rmxChargeDescMewtwo(void) { return srdAdaptChargeShotDesc(); }

/* rmxDSamusApplyChargeLevel: DSamusNSP.apply_charge_level_: launch with charge_level_array */
extern void wpSamusChargeShotLaunch(void *);
void srd_fn_rmxDSamusApplyChargeLevel(GObj *weapon_gobj) { wpSamusChargeShotLaunch(weapon_gobj); }

/* rmxAnnouncerMain: PokemonAnnouncer.announcer_main_(3, 1, &charge_call) for the charge call */
extern int ifRemixAnnouncerPlayCall(int); typedef unsigned long long u64; typedef unsigned int u32;
u64 srd_fn_rmxAnnouncerMain(int group, int count, u32 *call) { return (ifRemixAnnouncerPlayCall(13), 1ULL); }

/* rmxChargeCall: PokemonAnnouncer.charge_call */
static const uint32_t srd_rodata_rmxChargeCall[] = { 0 };
void *srd_home_rmxChargeCall(void) { return (void *)srd_rodata_rmxChargeCall; }

/* rmxCharJab3TimerTable: Character.jab_3_timer.table in the supplied image. The port reads these words in ftRemixJabSetFollowupFrames. */
void *srd_home_rmxCharJab3TimerTable(void) { return remix_ram_image_resolve(0x80497230U); }

/* rmxLankySetJab3Timer: RMX_JAB_TAG compares the numeric address of Lanky.set_jab_3_timer_ against the native table. Only kind 76 sele */
static const uint32_t srd_rodata_rmxLankySetJab3Timer[] = { 0x8058C0D0 };
void *srd_home_rmxLankySetJab3Timer(void) { return (void *)srd_rodata_rmxLankySetJab3Timer; }

/* rmxAttack12Return: RMX_JAB_TAG compares the N64 return label in ftCommonAttack12SetStatus.inject.json. Same word as FTREMIX_JAB_3 */
static const uint32_t srd_rodata_rmxAttack12Return[] = { 0x8014EBA4 };
void *srd_home_rmxAttack12Return(void) { return (void *)srd_rodata_rmxAttack12Return; }

/* rmxHitboxDirTable: Same four native direction slots per port as rmxCommandHitboxDirTable. */
extern void *srdBsrCommandHitboxDirs(void);
void *srd_home_rmxHitboxDirTable(void)
{
    static int32_t *rows[4];
    int32_t (*b)[4] = (int32_t (*)[4])srdBsrCommandHitboxDirs();
    int i;
    for (i = 0; i < 4; i++) rows[i] = b[i];
    return rows;
}

/* rmxHitboxFgmTable: Same native halfwords as rmxCommandHitboxFGMTable. Each original word sets two sound IDs to 0xFFFF. */
extern void *srdBsrCommandHitboxFGMs(void);
void *srd_home_rmxHitboxFgmTable(void)
{
    static uint16_t *rows[4];
    uint16_t (*b)[4] = (uint16_t (*)[4])srdBsrCommandHitboxFGMs();
    int i;
    for (i = 0; i < 4; i++) rows[i] = b[i];
    return rows;
}

/* rmxPokemonAnnouncerRecoveryCall: PokemonAnnouncer.recovery_call at 0x80511B60. The BSR recovery table has one matching entry (0x46, FGM 0x4B1,  */
extern void *srdBsrMagnetRecovery(void);
void *srd_home_rmxPokemonAnnouncerRecoveryCall(void) { return srdBsrMagnetRecovery(); }

/* rmxRecoveryCall: PokemonAnnouncer.recovery_call at 0x80511B60. The item-heal site passes this address to the same picker as the */
extern void *srdBsrMagnetRecovery(void);
void *srd_home_rmxRecoveryCall(void) { return srdBsrMagnetRecovery(); }

/* rmxMewtwoChargeLevelArray: MewtwoNSP.charge_level_array (0x24-byte entries) */
static const uint8_t srd_rodata_rmxMewtwoChargeLevelArray[] = { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 };
void *srd_home_rmxMewtwoChargeLevelArray(void) { return (void *)srd_rodata_rmxMewtwoChargeLevelArray; }

/* dRmxEbiNSPKirbyGroundToAirTable: EbiNSP.kirby_ground_to_air_table (0x8057B568, 16 B to the next symbol); read from BSR's Remix RAM image (remix */
void *srd_home_dRmxEbiNSPKirbyGroundToAirTable(void)
{
    static uint16_t v[8];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 8; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x8057b568U + i * 2);
        done = 1;
    }
    return v;
}

/* dRmxCharEnvColorMovesetTable: CharEnvColor.moveset_table at 0x805068F4. The teleport transitions write 0xFFFFFF00 to sFTRemixEnvColorMoveset */
extern void *srdBsrCharEnvColorMovesetTable(void);
void *srd_home_dRmxCharEnvColorMovesetTable(void) { return srdBsrCharEnvColorMovesetTable(); }

/* dRmxEbiNSPKirbyAirToGroundTable: EbiNSP.kirby_air_to_ground_table (0x8057B578, 8 B to the next symbol); read from BSR's Remix RAM image (remix_ */
void *srd_home_dRmxEbiNSPKirbyAirToGroundTable(void)
{
    static uint16_t v[4];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 4; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x8057b578U + i * 2);
        done = 1;
    }
    return v;
}

/* rmxPeachNSPShieldClangHit: Remix routine PeachNSP.shield_clang_hit_ (0x80583D00), void(GObj *), is BSR's static ftRemixPeachNSPShieldClan */
extern void srd_bsr_ftRemixPeachNSPShieldClangHit(void *);
void srd_fn_rmxPeachNSPShieldClangHit(GObj *gobj) { srd_bsr_ftRemixPeachNSPShieldClangHit(gobj); }

/* dRmxGoemonNSPAirToGroundTable: GoemonNSP.air_to_ground_table (0x80570D14, 8 B to the next symbol); read from BSR's Remix RAM image (remix_ram */
void *srd_home_dRmxGoemonNSPAirToGroundTable(void)
{
    static uint16_t v[4];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 4; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x80570d14U + i * 2);
        done = 1;
    }
    return v;
}

/* dRmxGoemonNSPGroundToAirTable: GoemonNSP.ground_to_air_table (0x80570D04, 16 B to the next symbol); read from BSR's Remix RAM image (remix_ra */
void *srd_home_dRmxGoemonNSPGroundToAirTable(void)
{
    static uint16_t v[8];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 8; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x80570d04U + i * 2);
        done = 1;
    }
    return v;
}

/* dRmxEbiNSPAirToGroundTable: EbiNSP.air_to_ground_table (0x8057B54C, 8 B to the next symbol); read from BSR's Remix RAM image (remix_ram_im */
void *srd_home_dRmxEbiNSPAirToGroundTable(void)
{
    static uint16_t v[4];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 4; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x8057b54cU + i * 2);
        done = 1;
    }
    return v;
}

/* rmxDragonKingNSPDragonBall: Remix routine DragonKingNSP.dragon_ball_ (0x8057D8D8), void(GObj *), is BSR's static ftRemixDragonKingNSPDrago */
extern void srd_bsr_ftRemixDragonKingNSPDragonBall(void *);
void srd_fn_rmxDragonKingNSPDragonBall(GObj *gobj) { srd_bsr_ftRemixDragonKingNSPDragonBall(gobj); }

/* dRmxMarinaDSPAirToGroundTable: MarinaDSP.air_to_ground_table (0x8056A178, 56 B to the next symbol); read from BSR's Remix RAM image (remix_ra */
void *srd_home_dRmxMarinaDSPAirToGroundTable(void)
{
    static uint16_t v[28];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 28; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x8056a178U + i * 2);
        done = 1;
    }
    return v;
}

/* dRmxMarinaDSPGroundToAirTable: MarinaDSP.ground_to_air_table (0x8056A1B0, 64 B to the next symbol); read from BSR's Remix RAM image (remix_ra */
void *srd_home_dRmxMarinaDSPGroundToAirTable(void)
{
    static uint16_t v[32];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 32; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x8056a1b0U + i * 2);
        done = 1;
    }
    return v;
}

/* rmxPeppyDSPDetonateCheck: Remix routine PeppyDSP.detonate_check (0x80574DE8), void(GObj *), is BSR's static ftRemixPeppyDSPDetonateCheck */
extern void srd_bsr_ftRemixPeppyDSPDetonateCheck(void *);
void srd_fn_rmxPeppyDSPDetonateCheck(GObj *gobj) { srd_bsr_ftRemixPeppyDSPDetonateCheck(gobj); }

#ifndef SRD_OVERRIDE_ftRemixCrashDSPWaitInitial
/* rmxCrashDSPWaitInitial: Remix routine CrashDSP.wait_initial_ (0x80580A04), void(GObj *), is BSR's static ftRemixCrashDSPWaitInitial (s */
extern void srd_bsr_ftRemixCrashDSPWaitInitial(void *);
void srd_fn_rmxCrashDSPWaitInitial(GObj *gobj) { srd_bsr_ftRemixCrashDSPWaitInitial(gobj); }
#endif

#ifndef SRD_OVERRIDE_ftRemixSonicNSPCheckForTargets
/* rmxSonicNSPCheckForTargets: Remix routine SonicNSP.check_for_targets_ (0x8055F6EC), void(GObj *), is BSR's static ftRemixSonicNSPCheckForT */
extern void srd_bsr_ftRemixSonicNSPCheckForTargets(void *);
void srd_fn_rmxSonicNSPCheckForTargets(GObj *gobj) { srd_bsr_ftRemixSonicNSPCheckForTargets(gobj); }
#endif

#ifndef SRD_OVERRIDE_ftRemixCrashDSPDigGraphicUpdate
/* rmxCrashDSPDigGraphicUpdate: Remix routine CrashDSP.dig_graphic_update_ (0x805810A4), void(GObj *), is BSR's static ftRemixCrashDSPDigGraph */
extern void srd_bsr_ftRemixCrashDSPDigGraphicUpdate(void *);
void srd_fn_rmxCrashDSPDigGraphicUpdate(GObj *gobj) { srd_bsr_ftRemixCrashDSPDigGraphicUpdate(gobj); }
#endif

#ifndef SRD_OVERRIDE_ftRemixCrashDSPDigUpdate
/* rmxCrashDSPDigUpdate: Remix routine CrashDSP.dig_update_ (0x80581108), void(GObj *), is BSR's static ftRemixCrashDSPDigUpdate (src/f */
extern void srd_bsr_ftRemixCrashDSPDigUpdate(void *);
void srd_fn_rmxCrashDSPDigUpdate(GObj *gobj) { srd_bsr_ftRemixCrashDSPDigUpdate(gobj); }
#endif

#ifndef SRD_OVERRIDE_ftRemixDededeDSPAttachMinion
/* rmxDededeDSPAttachMinion: Remix routine DededeDSP.attach_minion_ (0x8056E3A0), void(GObj *), is BSR's static ftRemixDededeDSPAttachMinio */
extern void srd_bsr_ftRemixDededeDSPAttachMinion(void *);
void srd_fn_rmxDededeDSPAttachMinion(GObj *gobj) { srd_bsr_ftRemixDededeDSPAttachMinion(gobj); }
#endif

/* item_lightning_shrink_timer_table: Item.Lightning.shrink_timer_table (0x80448324) matches sITRemixLightningShrinkTimers[4] in itremixlightning.c. */
extern void *srdBsrLightningTimers(void);
void *srd_home_item_lightning_shrink_timer_table(void) { return srdBsrLightningTimers(); }

/* item_lightning_routine_: Item.Lightning.lightning_routine_ (0x80447F24) matches sITRemixLightningShrinkGObj (native pointer) in itremix */
extern void *srdBsrLightningRoutine(void);
void *srd_home_item_lightning_routine_(void) { return srdBsrLightningRoutine(); }

/* rmxFranklinBadgeStates: Item.FranklinBadge.players_with_franklin_badge (0x80448F24) matches sITRemixFranklinBadgeStates with is_active */
extern void *srdBsrFranklinBadgeStates(void);
void *srd_home_rmxFranklinBadgeStates(void) { return srdBsrFranklinBadgeStates(); }

/* rmxTugLastHit: TugOfWar.last_hit_by_port (0x80504780) matches sGMRemixTugOfWarLastHit (one s32 per player) in gmremixtugofwar */
extern void *srdBsrTugLastHit(void);
void *srd_home_rmxTugLastHit(void) { return srdBsrTugLastHit(); }

/* rmxTugTeam: TugOfWar.team_by_port (0x80504784) matches sGMRemixTugOfWarTeam (one s32 per player) in gmremixtugofwar.c. Pat */
extern void *srdBsrTugTeam(void);
void *srd_home_rmxTugTeam(void) { return srdBsrTugTeam(); }

/* rmxTug1v1: TugOfWar.is_1v1 (0x80504788) matches sGMRemixTugOfWarIs1v1 in gmremixtugofwar.c. Patch m6-0023h exposes the ho */
extern void *srdBsrTug1v1(void);
void *srd_home_rmxTug1v1(void) { return srdBsrTug1v1(); }

/* rmxGfxOverrideTable: GFXRoutine.port_override.override_table (0x8050A0B0) matches sGMRemixColScriptsOverrides (four s32 color overr */
extern void *srdBsrGfxOverrideTable(void);
void *srd_home_rmxGfxOverrideTable(void) { return srdBsrGfxOverrideTable(); }

/* rmxCrashSpinColors: CrashNSP.spin_gfx_table (0x805804E0) matches sFTRemixCrashNSPSpinColours[7][4] in ftremixcrashnsp.c. Read as n */
void *srd_home_rmxCrashSpinColors(void) { return remix_ram_image_resolve(0x805804e0U); }

/* rmxKirbySpinColors: CrashNSP.kirby_spin_gfx_table (0x80580550) matches sFTRemixCrashNSPKirbySpinColours[7][4] in ftremixcrashnsp.c */
void *srd_home_rmxKirbySpinColors(void) { return remix_ram_image_resolve(0x80580550U); }

/* rmxDededeNSPWalkSpeed: DededeNSP.walk_speed_table (0x8056D530) matches sFTRemixDededeNSPWalkSpeed[3] in ftremixdededensp.c. Read as n */
void *srd_home_rmxDededeNSPWalkSpeed(void) { return remix_ram_image_resolve(0x8056d530U); }

/* poisoned_players: Poison.poisoned_players (0x805166E0) maps to sFTRemixPoisoned at decomp/src/ft/ftremix/ftremixpoison.c:58. Cle */
extern void *srdBsrPoisonedPlayers(void);
void *srd_home_poisoned_players(void) { return srdBsrPoisonedPlayers(); }

/* Item_Pwing_players_with_pwing: Item.Pwing.players_with_pwing (0x80450A88) maps to sITRemixPwingPlayers at decomp/src/it/itremix/itremixpwing. */
extern void *srdBsrPwingPlayers(void);
void *srd_home_Item_Pwing_players_with_pwing(void) { return srdBsrPwingPlayers(); }

/* Item_Pwing_pwing_jump_flag: Item.Pwing.pwing_jump_flag (0x80450A98) maps to sITRemixPwingPlayers at decomp/src/it/itremix/itremixpwing.c:8 */
extern void *srdBsrPwingPlayers(void);
void *srd_home_Item_Pwing_pwing_jump_flag(void) { return srdBsrPwingPlayers(); }

/* rmxItemCloakingDeviceCloakedPlayers: Item.CloakingDevice.cloaked_players (0x80445B90) maps to sITRemixCloakingDeviceStates at decomp/src/it/itremix */
extern void *srdBsrCloakingDeviceStates(void);
void *srd_home_rmxItemCloakingDeviceCloakedPlayers(void) { return srdBsrCloakingDeviceStates(); }

/* rmxTransferTimeRemain: 0x800A4D1C is gSCManagerTransferBattleState (0x800A4D08) + 20. SCBattleState.time_remain is a u32 in both layo */
extern char gSCManagerTransferBattleState[];
void *srd_home_rmxTransferTimeRemain(void) { return gSCManagerTransferBattleState + 20; }   /* &gSCManagerTransferBattleState.time_remain */

/* rmxFThrownActionTable: Character.f_thrown_action.table in analysis/remix-2.0.1.sym. All 97 victim IDs select rows 0..26 of the resolv */
void *srd_home_rmxFThrownActionTable(void) { return remix_ram_image_resolve(0x8049c250U); }

/* rmxBThrownActionTable: Character.b_thrown_action.table in analysis/remix-2.0.1.sym. All 97 victim IDs select rows 0..26 of the resolv */
void *srd_home_rmxBThrownActionTable(void) { return remix_ram_image_resolve(0x8049c3e0U); }

/* rmxMewtwoChargeGfxRoutine: Mewtwo.charge_gfx_routine_ at index 0x39 of Character.gfx_routine_end.table in ftParamResetStatUpdateColAnim.i */
static const uint32_t srd_rodata_rmxMewtwoChargeGfxRoutine[] = { 0x8055C660 };
void *srd_home_rmxMewtwoChargeGfxRoutine(void) { return (void *)srd_rodata_rmxMewtwoChargeGfxRoutine; }

/* rmxSheikChargeGfxRoutine: Sheik.charge_gfx_routine_ at index 0x3e of Character.gfx_routine_end.table in ftParamResetStatUpdateColAnim.in */
static const uint32_t srd_rodata_rmxSheikChargeGfxRoutine[] = { 0x80568514 };
void *srd_home_rmxSheikChargeGfxRoutine(void) { return (void *)srd_rodata_rmxSheikChargeGfxRoutine; }

/* rmxMarinaChargeGfxRoutine: Marina.charge_gfx_routine_ at index 0x3f of Character.gfx_routine_end.table in ftParamResetStatUpdateColAnim.i */
static const uint32_t srd_rodata_rmxMarinaChargeGfxRoutine[] = { 0x8056C31C };
void *srd_home_rmxMarinaChargeGfxRoutine(void) { return (void *)srd_rodata_rmxMarinaChargeGfxRoutine; }

/* rmxDededeChargeGfxRoutine: Dedede.charge_gfx_routine_ at index 0x40 of Character.gfx_routine_end.table in ftParamResetStatUpdateColAnim.i */
static const uint32_t srd_rodata_rmxDededeChargeGfxRoutine[] = { 0x8056FF80 };
void *srd_home_rmxDededeChargeGfxRoutine(void) { return (void *)srd_rodata_rmxDededeChargeGfxRoutine; }

/* rmxPeppyChargeGfxRoutine: Peppy.charge_gfx_routine_ at index 0x42 of Character.gfx_routine_end.table in ftParamResetStatUpdateColAnim.in */
static const uint32_t srd_rodata_rmxPeppyChargeGfxRoutine[] = { 0x80575F30 };
void *srd_home_rmxPeppyChargeGfxRoutine(void) { return (void *)srd_rodata_rmxPeppyChargeGfxRoutine; }

/* rmxFdTimerStart: FD.music_fix_.timer_start src/FD.asm:131. The frame-zero reset and intro check use the host song start tick ex */
extern void *rb_expose_addr__gm_gmremixbgmswap__sGMRemixBgmSwapTimerStart(void);
void *srd_home_rmxFdTimerStart(void) { return rb_expose_addr__gm_gmremixbgmswap__sGMRemixBgmSwapTimerStart(); }

/* rmxDragonKingWidths: DragonKingHUD.dragon_king_widths src/DragonKingHUD.asm:32. Twelve native words up to set_damage_number_offsets */
void *srd_home_rmxDragonKingWidths(void) { return remix_ram_image_resolve(0x805169dcU); }

/* rmxSinglePlayerEnemyPort: SinglePlayerEnemy.enemy_port. Same live port as rmxSPEnemyPort via m6-0014, zero when no enemy is controlled. */
extern void *srdBsrSPEnemyPort(void);
void *srd_home_rmxSinglePlayerEnemyPort(void) { return srdBsrSPEnemyPort(); }

/* rmxAccessibilityParamGObj: Accessibility.ParamMakeEffect.gobj is the current FTStruct pointer in gm/gmremixaccessibility.c. Read the slot */
extern void *rb_expose_addr__gm_gmremixaccessibility__sGMRemixAccessibilityEffectFighter(void);
void *srd_home_rmxAccessibilityParamGObj(void) { return rb_expose_addr__gm_gmremixaccessibility__sGMRemixAccessibilityEffectFighter(); }

/* rmxAirDashPortArray: AirDodge.air_dash_player_port_array. Same four bytes as rmxAirDodgeAirDashPortArray after patch m6-0001. */
extern void *srdBsrAirDodgeAirDashPortArray(void);
void *srd_home_rmxAirDashPortArray(void) { return srdBsrAirDodgeAirDashPortArray(); }

struct FTStruct;
typedef void (*SrdOnHit)(struct FTStruct *);
extern void ftRemixRunOnHit(struct FTStruct *);
void *srd_home_rmxOnHitTable(void)
{
    static const SrdOnHit table[97] = {
        [59] = ftRemixRunOnHit, [61] = ftRemixRunOnHit, [70] = ftRemixRunOnHit
    };
    return (void *)table;
}

/* rmxDragonKingNumbers: DragonKingHUD.dragon_king_numbers src/DragonKingHUD.asm:15. File offsets of the digits, widened to the PC's po */
void *srd_home_rmxDragonKingNumbers(void)
{
    static intptr_t v[12];
    int i;
    for (i = 0; i < 12; i++) v[i] = (intptr_t)remix_ram_image_read_word(0x805169acU + i * 4);
    return v;
}

unsigned int srd_read_rmxToggleHoldToPauseValue(void) { return (unsigned int)remix_toggle_get(0x80461ca8U); }

unsigned int srd_read_rmxToggleCameraModeValue(void) { return (unsigned int)remix_toggle_get(0x80467028U); }

/* rmxPauseHoldInputTable: Pause.hold_ increments one counter per port. BSR keeps an s32 for each 0..30 value. Live storage exposed by zz */
extern void *rb_expose_addr__ft_ftremix_ftremixpause__sFTRemixPauseHoldFrames(void);
void *srd_home_rmxPauseHoldInputTable(void) { return rb_expose_addr__ft_ftremix_ftremixpause__sFTRemixPauseHoldFrames(); }

/* rmxWatchSpeedFlag: Stopwatch watch speed byte, zero when inactive. Live storage exposed by zz-netplay-all. */
extern void *rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchWatchSpeed(void);
void *srd_home_rmxWatchSpeedFlag(void) { return rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchWatchSpeed(); }

/* rmxSpeedWaitingTimer: Speed.waiting_timer shared with training frame advance. Live storage exposed by zz-netplay-all. */
extern void *rb_expose_addr__ft_ftremix_ftremixspeed__sFTRemixSpeedWaitingTimer(void);
void *srd_home_rmxSpeedWaitingTimer(void) { return rb_expose_addr__ft_ftremix_ftremixspeed__sFTRemixSpeedWaitingTimer(); }

/* rmxSpeedAdditionalAdvance: Speed.additional_advance read by the poison damage handler. Live storage exposed by zz-netplay-all. */
extern void *rb_expose_addr__ft_ftremix_ftremixspeed__sFTRemixSpeedAdditionalAdvance(void);
void *srd_home_rmxSpeedAdditionalAdvance(void) { return rb_expose_addr__ft_ftremix_ftremixspeed__sFTRemixSpeedAdditionalAdvance(); }

/* rmxSceneCurr: Global.current_screen src/Global.asm:42, read by Stamina.asm:1183. All scene changes use the same scene_curr b */
extern void *srdBsrSceneCurrByte(void);
void *srd_home_rmxSceneCurr(void) { return srdBsrSceneCurrByte(); }

/* rmxTransferGameRules: Stamina.VS_MODE src/Stamina.asm:15-16, transfer game_rules byte. BSR saves timed stock for both modes. Transla */
extern int gmRemixStaminaIsActive(void); extern void *srdBsrTransferBattleRulesByte(void);
void *srd_home_rmxTransferGameRules(void)
{
    static uint8_t v[1];
    int i;
    for (i = 0; i < 1; i++) v[i] = (uint8_t)(gmRemixStaminaIsActive() ? 5 : *(uint8_t *)srdBsrTransferBattleRulesByte());
    return v;
}

/* rmxStaminaTotalHp: Stamina.TOTAL_HP src/Stamina.asm:11. VS menu and CSS stores at 1897, 1956 and 2046. gmRemixStaminaGetTotalHP r */
extern int gmRemixStaminaGetTotalHP(void);
void *srd_home_rmxStaminaTotalHp(void)
{
    static int32_t v[1];
    int i;
    for (i = 0; i < 1; i++) v[i] = (int32_t)(gmRemixStaminaGetTotalHP());
    return v;
}

/* rmxJFalconDiveAirAccelMul: JFalcon.FALCONDIVE_AIR_ACCEL_MUL src/JFalcon/JFalcon.asm:40 float32 1.2. Only read by up_special_aerial_drift_ */
void *srd_home_rmxJFalconDiveAirAccelMul(void) { return remix_ram_image_resolve(0x8054bd8cU); }

/* rmxJFalconDiveAirSpeedMaxMul: JFalcon.FALCONDIVE_AIR_SPEED_MAX_MUL src/JFalcon/JFalcon.asm:42 float32 0.84. Only read by up_special_aerial_d */
void *srd_home_rmxJFalconDiveAirSpeedMaxMul(void) { return remix_ram_image_resolve(0x8054bd90U); }

/* rmxToggleEntrySpotDodge: Toggles.entry_spot_dodge src/Toggles.asm:2437. Menu.asm:95 value [1], edits at 1235/1270 and restore at 1696.  */
void *srd_home_rmxToggleEntrySpotDodge(void)
{
    static uint32_t v[14];
    int i;
    for (i = 0; i < 14; i++) v[i] = remix_ram_image_read_word(0x804627bcU + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x804627bcU);   /* Menu.entry value word */
    return v;
}

/* rmxSpotDodgeMoveset: SpotDodge.moveset src/SpotDodge.asm:89-94. WAIT 2, intangible, WAIT 16, normal, end. Native RAM image words ma */
void *srd_home_rmxSpotDodgeMoveset(void) { return remix_ram_image_resolve(0x80512f8cU); }

/* rmxDpadControlsTable: CharacterSelectDebugMenu.DpadControl.dpad_controls_table src/css/DpadControl.asm:680. VALUE_ARRAY_POINTER at 1 */
extern int gmRemixPanelGet(int option, int player);
void *srd_home_rmxDpadControlsTable(void)
{
    static int32_t v[4];
    int i;
    for (i = 0; i < 4; i++) v[i] = (int32_t)(gmRemixPanelGet(REMIX_PANEL_DPAD_CONTROL, i));
    return v;
}

/* rmxToggleEntryCameraMode: Toggles.entry_camera_mode, same Menu.entry at 0x80467028 as rmxEntryCameraMode. Read word 1 live. */
extern void *srd_home_rmxEntryCameraMode(void);
void *srd_home_rmxToggleEntryCameraMode(void) { return srd_home_rmxEntryCameraMode(); }

/* rmxToggleEntryDisableHud: Toggles.entry_disable_hud, same Menu.entry at 0x8046210C as rmxToggleDisableHud. Read word 1 live. */
extern void *srd_home_rmxToggleDisableHud(void);
void *srd_home_rmxToggleEntryDisableHud(void) { return srd_home_rmxToggleDisableHud(); }

/* rmxVSModeFlag: VsRemixMenu.vs_mode_flag. Same mode as rmxVsModeFlag via patch m6-0004. */
extern void *srdBsrVsRemixModeFlag(void);
void *srd_home_rmxVSModeFlag(void) { return srdBsrVsRemixModeFlag(); }

/* rmxCameraPlayerOverflow: 0x80130BD0 in gmCameraUpdateInterests.inject.json. Read-only copy of the diagnostic in gm/gmcamera.c. */
static const char srd_rodata_rmxCameraPlayerOverflow[] = { "Player Num is Over for Camera!\n" };
void *srd_home_rmxCameraPlayerOverflow(void) { return (void *)srd_rodata_rmxCameraPlayerOverflow; }

/* rmxCurrentGfxId: GFX.current_gfx_id at src/GFX.asm:28. Stores at :61,87,317, src/Damage.asm:97 and src/Mewtwo/MewtwoSpecial.asm */
extern void *rb_expose_addr__lb_lbremixgfx__sLBRemixGfxScriptOverride(void);
void *srd_home_rmxCurrentGfxId(void) { return rb_expose_addr__lb_lbremixgfx__sLBRemixGfxScriptOverride(); }

/* rmxGfxIdToInstructionsId: GFX.gfx_id_to_gfx_instructions_id_map src/GFX.asm:374-379 emits 33 words from :264 and :359. Slot 8 has no scr */
void *srd_home_rmxGfxIdToInstructionsId(void) { return remix_ram_image_resolve(0x80485f64U); }

/* rmxGfxInstructionsIdMap: GFX.gfx_id_to_gfx_instructions_id_map src/GFX.asm:374-379 emits 33 words from :264 and :359. Slot 8 has no scr */
void *srd_home_rmxGfxInstructionsIdMap(void) { return remix_ram_image_resolve(0x80485f64U); }

/* rmxVSRecordTable: Character.vs_record.table src/Character.asm:2289 id_table_12 (:1002) extended by :280 and :847. No stores. Res */
void *srd_home_rmxVSRecordTable(void) { return remix_ram_image_resolve(0x8049af90U); }

/* rmxStagesDontFreezeStage: Stages.dont_freeze_stage src/Stages.asm:5490. Both stores invert the MOVEMENT bit of Stages.stage_hazard_table */
extern void *srdBsrBattleStatePtr(void);
void *srd_home_rmxStagesDontFreezeStage(void)
{
    static uint32_t v[1];
    int i;
    for (i = 0; i < 1; i++) v[i] = (uint32_t)((*(uint8_t **)srdBsrBattleStatePtr())[1] > 0xD7 ? 1 : !(remix_ram_image_read_byte(0x8045b4a8U + (*(uint8_t **)srdBsrBattleStatePtr())[1]) & 2U));
    return v;
}

/* rmxToggleDragonKingHud: Toggles.entry_dragon_king_hud src/Toggles.asm:2557. Scalar extern at entry +4. Read the live remix_toggle_get  */
void *srd_home_rmxToggleDragonKingHud(void)
{
    static int32_t v;
    v = (int32_t)remix_toggle_get(0x80466ff0U);   /* Menu.entry value word */
    return &v;
}

/* rmxInputDisplayStateTable: InputDisplay.state_table src/InputDisplay.asm:15-19. CSS panel value array at src/css/InputDisplay.asm:12, cle */
extern int gmRemixPanelGet(int option, int player);
void *srd_home_rmxInputDisplayStateTable(void)
{
    static int32_t v[4];
    int i;
    for (i = 0; i < 4; i++) v[i] = (int32_t)(gmRemixPanelGet(REMIX_PANEL_INPUT_DISPLAY, i));
    return v;
}

/* rmxStagesBgAnimationTable: Stages.bg_animation_.table src/Stages.asm:2761-2769 and add_bg_animation at :4996-5005. Lines 38 and 52 index  */
extern struct EFGroundData *efRemixGroundGetData(int32_t);
void *srd_home_rmxStagesBgAnimationTable(void)
{
    static struct EFGroundData * v[256];
    int i;
    for (i = 0; i < 256; i++) v[i] = (struct EFGroundData *)(i == (*(uint8_t **)srdBsrBattleStatePtr())[1] ? efRemixGroundGetData(i) : 0);
    return v;
}

/* rmxSinglePlayerModeFlag: SinglePlayerModes.singleplayer_mode_flag via the same m6-0014 accessor as rmxSPModeFlag. Mode 4 selects Remix  */
extern void *srdBsrSPModeFlag(void);
void *srd_home_rmxSinglePlayerModeFlag(void) { return srdBsrSPModeFlag(); }

/* rmxCustomShuffleTable: ChargeSmashAttacks.CUSTOM_SHUFFLE_TABLE starts at 0x8051576c. The item hook reads row 0 for X and row 2 for Y  */
void *srd_home_rmxCustomShuffleTable(void) { return remix_ram_image_resolve(0x8051576cU); }

/* Item_start_with_item: Item.start_with_item (0x80453A48) per-port CSS Start With item index. Read-only view onto gmRemixPanelGet. */
extern int gmRemixPanelGet(int option, int player);
void *srd_home_Item_start_with_item(void)
{
    static int32_t v[4];
    int i;
    for (i = 0; i < 4; i++) v[i] = (int32_t)(gmRemixPanelGet(REMIX_PANEL_START_WITH, i));
    return v;
}

/* Item_start_with_table: Item.start_with_table_ (0x804539F8) 19-entry item kind table for Start With item. */
void *srd_home_Item_start_with_table(void) { return remix_ram_image_resolve(0x804539f8U); }

/* rmxComboTeamOffsets: ComboMeter.team_offset_table has four native word pairs in red blue green yellow order */
void *srd_home_rmxComboTeamOffsets(void) { return remix_ram_image_resolve(0x804e5618U); }

/* grenade_attributes_struct: ConkerDSP.grenade_attributes.struct (ConkerSpecial.asm:1888-1893). Six native words in the Remix RAM image. */
void *srd_home_grenade_attributes_struct(void) { return remix_ram_image_resolve(0x80557a9cU); }

/* rmxItemFlashbangAttributes: Item.Flashbang.flashbang_attributes.struct src/items/Flashbang.asm:32. Six native-order words in the Remix RAM */
void *srd_home_rmxItemFlashbangAttributes(void) { return remix_ram_image_resolve(0x8044e118U); }

/* rmxItemFlashbangItemStates: Item.Flashbang.flashbang_item_states (0x8044E144). Use the native ITStatusDesc array exposed for rollback. */
extern void *rb_expose_addr__it_itremix_itremixflashbang__sITRemixFlashbangStatusDescs(void);
void *srd_home_rmxItemFlashbangItemStates(void) { return rb_expose_addr__it_itremix_itremixflashbang__sITRemixFlashbangStatusDescs(); }

/* flashbang_item_states: Item.Flashbang.flashbang_item_states (0x8044E144). Use the native ITStatusDesc array exposed for rollback. */
extern void *rb_expose_addr__it_itremix_itremixflashbang__sITRemixFlashbangStatusDescs(void);
void *srd_home_flashbang_item_states(void) { return rb_expose_addr__it_itremix_itremixflashbang__sITRemixFlashbangStatusDescs(); }

/* dItemFlashbangItemStates: Item.Flashbang.flashbang_item_states (0x8044E144). Use the native ITStatusDesc array exposed for rollback. */
extern void *rb_expose_addr__it_itremix_itremixflashbang__sITRemixFlashbangStatusDescs(void);
void *srd_home_dItemFlashbangItemStates(void) { return rb_expose_addr__it_itremix_itremixflashbang__sITRemixFlashbangStatusDescs(); }

/* flashbang_flash_array_: Item.Flashbang.flash_array_ (0x8044E1B0). Flash animation script exposed for rollback. */
extern void *rb_expose_addr__it_itremix_itremixscreenflash__sITRemixScreenFlashFlashbangScript(void);
void *srd_home_flashbang_flash_array_(void) { return rb_expose_addr__it_itremix_itremixscreenflash__sITRemixScreenFlashFlashbangScript(); }

/* multiplier_table: Size.multiplier_table (0x80504F54). Arwing alias of rmxSizeMultiplierTable. */
extern void *srdBsrSizeMultiplierTable(void);
void *srd_home_multiplier_table(void) { return srdBsrSizeMultiplierTable(); }

/* rmxItemGordoAttributes: Item.Gordo.gordo_attributes.struct in items/Gordo.asm. Eight native words in the Remix RAM image. */
void *srd_home_rmxItemGordoAttributes(void) { return remix_ram_image_resolve(0x8044d2e8U); }

/* rmxItemGordoItemStateTable: Item.Gordo.item_state_table at 0x8044D31C. zz-netplay-all exposes the live BSR array shared with resting. */
extern void *rb_expose_addr__it_itremix_itremixgordo__sITRemixGordoStatusDescs(void);
void *srd_home_rmxItemGordoItemStateTable(void) { return rb_expose_addr__it_itremix_itremixgordo__sITRemixGordoStatusDescs(); }

/* rmxBowserNSPFlameOrigin: 0x80188678 is make_flame_offset in ft/ftcommon/ftcommonitemshoot.c. BowserSpecial.asm:390 copies it before rep */
void *srd_home_rmxBowserNSPFlameOrigin(void)
{
    static struct { float x, y, z; } point;
    point.x = 60.0F;
    point.y = 100.0F;
    point.z = 0.0F;
    return &point;
}

/* rmxBowserNSPFlameFile: 0x80189C64 is dITFFlowerItemDesc + 4. Read its live file pointer and use llITCommonDataFFlowerFlameAngles (0x3 */
extern char dITFFlowerItemDesc[];
void *srd_home_rmxBowserNSPFlameFile(void) { return dITFFlowerItemDesc + 8; }   /* &dITFFlowerItemDesc.p_file */

/* rmxSonicUSPSpringProperties: SonicUSP.spring_properties_struct src/Sonic/SonicSpecial.asm:2016. Native words include the attribute offset a */
void *srd_home_rmxSonicUSPSpringProperties(void) { return remix_ram_image_resolve(0x80560af0U); }

/* rmxSonicUSPSpringGObjs: SonicUSP per-player spring pointer replaces the N64 flag2 slot after reading its saved floor bytes. */
extern void *srdBsrSonicUSPSpringGObjs(void);
void *srd_home_rmxSonicUSPSpringGObjs(void) { return srdBsrSonicUSPSpringGObjs(); }

/* track_dig_wait: CrashDSP.track_dig_wait in analysis/remix-2.0.1.sym. Read as native words from BSR Remix RAM. */
void *srd_home_track_dig_wait(void) { return remix_ram_image_resolve(0x80581330U); }

/* track_dig_turn: CrashDSP.track_dig_turn in analysis/remix-2.0.1.sym. Read as native words from BSR Remix RAM. */
void *srd_home_track_dig_turn(void) { return remix_ram_image_resolve(0x80581310U); }

/* track_dig_end: CrashDSP.track_dig_end in analysis/remix-2.0.1.sym. Read as native words from BSR Remix RAM. */
void *srd_home_track_dig_end(void) { return remix_ram_image_resolve(0x80581340U); }

/* nut_properties_struct: ConkerNSP.nut_properties_struct in analysis/remix-2.0.1.sym. Read as native words from BSR Remix RAM. */
void *srd_home_nut_properties_struct(void) { return remix_ram_image_resolve(0x80556f80U); }

/* dRmxGoemonNSPCycleLengthTable: GoemonNSP.cycle_length_table at 0x80570D1C. Five native f32 words indexed from GroundWait. */
void *srd_home_dRmxGoemonNSPCycleLengthTable(void) { return remix_ram_image_resolve(0x80570d1cU); }

/* dRmxGoemonNSPKirbyGroundToAirTable: GoemonNSP.kirby_ground_to_air_table at 0x80570D30. Matches sFTRemixGoemonKirbyGroundToAirStatus. */
void *srd_home_dRmxGoemonNSPKirbyGroundToAirTable(void)
{
    static uint16_t v[7];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 7; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x80570d30U + i * 2);
        done = 1;
    }
    return v;
}

/* dRmxGoemonNSPKirbyAirToGroundTable: GoemonNSP.kirby_air_to_ground_table at 0x80570D40. Matches sFTRemixGoemonKirbyAirToGroundStatus. */
void *srd_home_dRmxGoemonNSPKirbyAirToGroundTable(void)
{
    static uint16_t v[3];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 3; i++) v[i] = (uint16_t)remix_ram_image_read_half(0x80570d40U + i * 2);
        done = 1;
    }
    return v;
}

/* ryo_properties_struct: GoemonNSP.ryo_properties_struct at 0x80571220. Native scalar words in the Remix image. */
void *srd_home_ryo_properties_struct(void) { return remix_ram_image_resolve(0x80571220U); }

/* fire_ryo_properties_struct: GoemonNSP.fire_ryo_properties_struct at 0x80571250. Native scalar words in the Remix image. */
void *srd_home_fire_ryo_properties_struct(void) { return remix_ram_image_resolve(0x80571250U); }

/* rmxBanjoNSPForwardEggProperties: BanjoNSP.forward_egg_properties_struct src/Banjo/BanjoSpecial.asm:974. BSR native-order image words. */
void *srd_home_rmxBanjoNSPForwardEggProperties(void) { return remix_ram_image_resolve(0x805784d0U); }

/* backward_egg_properties_struct: BanjoNSP.backward_egg_properties_struct src/Banjo/BanjoSpecial.asm:1006. BSR native-order image words. */
void *srd_home_backward_egg_properties_struct(void) { return remix_ram_image_resolve(0x80578540U); }

/* rmxItemTurnipItemStateTable: Item.Turnip.item_state_table (items/Turnip.asm:47). BSR status table shared with reflect and drop. */
extern void *rb_expose_addr__it_itremix_itremixturnip__sITRemixTurnipStatusDescs(void);
void *srd_home_rmxItemTurnipItemStateTable(void) { return rb_expose_addr__it_itremix_itremixturnip__sITRemixTurnipStatusDescs(); }

/* charge_level_array: DSamusNSP.charge_level_array const attribute table for Dark Samus charge shot. */
extern void *srdBsrDSamusChargeLevels(void);
void *srd_home_charge_level_array(void) { return srdBsrDSamusChargeLevels(); }

/* rmxSingCall: PokemonAnnouncer.sing_call address passed only to the STANDARD picker with count 1. Uses the live Sing table. */
extern void *srdBsrSingTable(void);
void *srd_home_rmxSingCall(void) { return srdBsrSingTable(); }

/* rmxSheikNSPNeedleProperties: Native-order property table read by rmxSheikNSPNeedleStageSetting in the verified module. */
void *srd_home_rmxSheikNSPNeedleProperties(void) { return remix_ram_image_resolve(0x80566710U); }

/* rmxLankyNSPGrapeProperties: Native-order property table read by rmxLankyNSPGrapeStageSetting in the verified module. */
void *srd_home_rmxLankyNSPGrapeProperties(void) { return remix_ram_image_resolve(0x80589350U); }

/* rmxTauntCall: PokemonAnnouncer.taunt_call passes the native Taunt table to the STANDARD picker. */
extern void *srdBsrTauntTable(void);
void *srd_home_rmxTauntCall(void) { return srdBsrTauntTable(); }

/* rmxZoomBackgroundFile: Zoom.background_file is the background file pointer filled by the host loader. */
extern void *rb_expose_addr__gm_gmremixspecialzoomwallpaper__sFTRemixSpecialZoomBackgroundFile(void);
void *srd_home_rmxZoomBackgroundFile(void) { return rb_expose_addr__gm_gmremixspecialzoomwallpaper__sFTRemixSpecialZoomBackgroundFile(); }

/* rmxZoomBackgroundObject: Zoom.background_object reuses the BSR wallpaper GObj pointer. */
extern void *rb_expose_addr__gm_gmremixspecialzoomwallpaper__sFTRemixSpecialZoomBackgroundObject(void);
void *srd_home_rmxZoomBackgroundObject(void) { return rb_expose_addr__gm_gmremixspecialzoomwallpaper__sFTRemixSpecialZoomBackgroundObject(); }

/* rmxToggleSpecialZoom: Toggles.entry_special_zoom 0x80462944 via the same live menu entry as gmCameraUpdatePlayerZoom. */
extern void *srd_home_rmxEntrySpecialZoom(void);
void *srd_home_rmxToggleSpecialZoom(void) { return srd_home_rmxEntrySpecialZoom(); }

/* rmxDamageBuryInitial: Damage.bury_initial_ on a grounded fighter. BSR ftremixbury.c always starts this action. */
extern void ftRemixDamageBuryInitial(GObj *);
void srd_fn_rmxDamageBuryInitial(GObj *fighter_gobj, int32_t flag) { ftRemixDamageBuryInitial(fighter_gobj); }

/* rmxDreamGreensOffsets: Hazards.dream_greens_hardcoding_animation_1 minus 0x90 holds four arrays of 32-bit map-relative offsets. Conve */
void *srd_home_rmxDreamGreensOffsets(void) { return remix_ram_image_resolve(0x8048d500U); }

/* rmxMagicHatOn: KirbyHats.magic_hat_on. Same rollback flag as rmxKirbyHatsMagicHatOn. */
extern void *srdBsrKirbyHatsMagicHatOn(void);
void *srd_home_rmxMagicHatOn(void) { return srdBsrKirbyHatsMagicHatOn(); }

/* rmxMagicHatHistory: Kirby.magic_kirby_hat_history. Live 4-word array in ftremixmagichat.c. */
extern void *rb_expose_addr__ft_ftremix_ftremixmagichat__sFTRemixMagicHatHistory(void);
void *srd_home_rmxMagicHatHistory(void) { return rb_expose_addr__ft_ftremix_ftremixmagichat__sFTRemixMagicHatHistory(); }

/* rmxMagicHatCharge: Kirby.magic_kirby_hat_charge. Live six-by-four signed bytes; charge metadata from ftremixmagichatrules.c. */
extern void *rb_expose_addr__ft_ftremix_ftremixmagichat__sFTRemixMagicHatCharges(void);
void *srd_home_rmxMagicHatCharge(void) { return rb_expose_addr__ft_ftremix_ftremixmagichat__sFTRemixMagicHatCharges(); }

/* rmxToggleLedgeTrumpArr: Toggles.entry_ledge_trump up to entry_wall_teching at 0x80462868. */
void *srd_home_rmxToggleLedgeTrumpArr(void)
{
    static uint32_t v[14];
    int i;
    for (i = 0; i < 14; i++) v[i] = remix_ram_image_read_word(0x80462830U + i * 4);
    v[1] = (uint32_t)remix_toggle_get(0x80462830U);   /* Menu.entry value word */
    return v;
}

/* rmxPeachLedgeFlag: Share the flag used by ftRemixPeachLandingSetLedgeFlag. */
extern void *rb_expose_addr__ft_ftremix_peach_ftremixpeach__sFTRemixPeachLedgeFlag(void);
void *srd_home_rmxPeachLedgeFlag(void) { return rb_expose_addr__ft_ftremix_peach_ftremixpeach__sFTRemixPeachLedgeFlag(); }

/* rmxLittleDamageCall: The throw announcement uses the native LittleDamage table with 1 possible picks. */
extern void *srdBsrThrowLittleDamage(void);
void *srd_home_rmxLittleDamageCall(void) { return srdBsrThrowLittleDamage(); }

/* rmxDamageCalls: The throw announcement uses the native Damage table with 4 possible picks. */
extern void *srdBsrThrowDamage(void);
void *srd_home_rmxDamageCalls(void) { return srdBsrThrowDamage(); }

/* rmxKnockbackMidCalls: The throw announcement uses the native KnockbackMid table with 6 possible picks. */
extern void *srdBsrThrowKnockbackMid(void);
void *srd_home_rmxKnockbackMidCalls(void) { return srdBsrThrowKnockbackMid(); }

/* rmxKnockbackHighCalls: The throw announcement uses the native KnockbackHigh table with 18 possible picks. */
extern void *srdBsrThrowKnockbackHigh(void);
void *srd_home_rmxKnockbackHighCalls(void) { return srdBsrThrowKnockbackHigh(); }

/* rmxRageAttackerDamagePercent: Rage.attacker_damage_percent shares the same word as rmxRageAttackerDamage. */
extern void *srdBsrRageAttackerPercent(void);
void *srd_home_rmxRageAttackerDamagePercent(void) { return srdBsrRageAttackerPercent(); }

/* rmxSonicSelectAnimFrame: The reset of N64 word zero is a float zero in the existing per-player host array. */
extern void *rb_expose_addr__ft_ftremix_sonic_ftremixsonicclassic__sFTRemixSonicClassicSelectFrame(void);
void *srd_home_rmxSonicSelectAnimFrame(void) { return rb_expose_addr__ft_ftremix_sonic_ftremixsonicclassic__sFTRemixSonicClassicSelectFrame(); }

/* rmxKnockbackScreenTable: Read and update the same per-player scene byte before rolling 512 angles. */
extern void *rb_expose_addr__ft_ftremix_ftremixknockback__sFTRemixKnockbackScreen(void);
void *srd_home_rmxKnockbackScreenTable(void) { return rb_expose_addr__ft_ftremix_ftremixknockback__sFTRemixKnockbackScreen(); }

/* rmxTrainingStructTable: The M6 training view already provides custom spawn at word 4 and ledge at word 8. */
extern void *srdBsrTrainingEntryTable(void);
void *srd_home_rmxTrainingStructTable(void) { return srdBsrTrainingEntryTable(); }

/* rmxDpadMoveTimer: Four native signed timers in ftremixdpad.c. */
extern void *rb_expose_addr__ft_ftremix_ftremixdpad__sFTRemixDpadMoveTimers(void);
void *srd_home_rmxDpadMoveTimer(void) { return rb_expose_addr__ft_ftremix_ftremixdpad__sFTRemixDpadMoveTimers(); }

/* rmxTrainingPlayerShieldStatus: Four native port bytes in ftremixtraining.c. */
extern void *rb_expose_addr__ft_ftremix_ftremixtraining__sFTRemixTrainingShieldStatus(void);
void *srd_home_rmxTrainingPlayerShieldStatus(void) { return rb_expose_addr__ft_ftremix_ftremixtraining__sFTRemixTrainingShieldStatus(); }

/* rmxPoisonPoisonedPlayers: Three native words per port in ftremixpoison.c. Same home as poisoned_players. */
extern void *srdBsrPoisonedPlayers(void);
void *srd_home_rmxPoisonPoisonedPlayers(void) { return srdBsrPoisonedPlayers(); }

/* rmxCommandHitboxFgmTable: Same four halfwords per port as rmxCommandHitboxFGMTable. */
extern void *srdBsrCommandHitboxFGMs(void);
void *srd_home_rmxCommandHitboxFgmTable(void) { return srdBsrCommandHitboxFGMs(); }

/* rmxCommandTranslationMultTable: Same native float array as rmxTranslationMultiplier. */
extern void *srdBsrTranslationMultiplierTable(void);
void *srd_home_rmxCommandTranslationMultTable(void) { return srdBsrTranslationMultiplierTable(); }

/* rmxCharEnvColorMovesetTable: Per-player command color mirrored through ftRemixEnvColorSetMoveset. */
extern void *rb_expose_addr__ft_ftremix_ftremixcommand__sFTRemixCommandEnvColors(void);
void *srd_home_rmxCharEnvColorMovesetTable(void) { return rb_expose_addr__ft_ftremix_ftremixcommand__sFTRemixCommandEnvColors(); }

/* rmxInitialScriptTable: Character.initial_script.table reads 97 native u32 jump tokens from the Remix RAM image. */
void *srd_home_rmxInitialScriptTable(void) { return remix_ram_image_resolve(0x80498fd0U); }

/* rmxSpawnWithTable: KirbyHats.spawn_with_table_ (same as rmxSpawnWithHatTable). */
void *srd_home_rmxSpawnWithTable(void)
{
    static uint8_t v[44];
    static int done;
    int i;
    if (!done) {
        for (i = 0; i < 44; i++) v[i] = (uint8_t)remix_ram_image_read_byte(0x8058eee4U + i * 1);
        done = 1;
    }
    return v;
}

/* rmxMakeFighterReturn: M6 caller marker in ftmanager.c in the existing native state. */
extern void *rb_expose_addr__ft_ftmanager__sFTManagerRemixIsMakeCall(void);
void *srd_home_rmxMakeFighterReturn(void) { return rb_expose_addr__ft_ftmanager__sFTManagerRemixIsMakeCall(); }

/* rmxAllStarPercent: SinglePlayerModes.allstar_percent in the existing native state. */
extern void *srdBsrSPAllstarPercent(void);
void *srd_home_rmxAllStarPercent(void) { return srdBsrSPAllstarPercent(); }

/* rmxAllStarLimbo: SinglePlayerModes.allstar_limbo in the existing native state. */
extern void *srdBsrSPAllstarLimbo(void);
void *srd_home_rmxAllStarLimbo(void) { return srdBsrSPAllstarLimbo(); }

/* rmxTrainingToggleTable: Training.toggle_table in the existing native state. */
extern void *srdBsrTrainingPortTable(void);
void *srd_home_rmxTrainingToggleTable(void) { return srdBsrTrainingPortTable(); }

/* rmxEnvColorOverrideTable: CharEnvColor.override_table in the existing native state. */
extern void *srdBsrCharEnvColorOverrideTable(void);
void *srd_home_rmxEnvColorOverrideTable(void) { return srdBsrCharEnvColorOverrideTable(); }

/* rmxEnvColorStateTable: CharEnvColor.state_table in the existing native state. */
extern void *srdBsrCharEnvColorStateTable(void);
void *srd_home_rmxEnvColorStateTable(void) { return srdBsrCharEnvColorStateTable(); }

/* rmxAirDashPlayerPortArray: AirDodge.air_dash_player_port_array in the existing native state. */
extern void *srdBsrAirDodgeAirDashPortArray(void);
void *srd_home_rmxAirDashPlayerPortArray(void) { return srdBsrAirDodgeAirDashPortArray(); }

/* rmxSpawnWithHat: KirbyHats.spawn_with_hat in the existing native state. */
extern void *srdBsrKirbyHatsSpawnWithHat(void);
void *srd_home_rmxSpawnWithHat(void) { return srdBsrKirbyHatsSpawnWithHat(); }

/* rmxTauntLosesPower: KirbyHats.taunt_loses_power in the existing native state. */
extern void *srdBsrKirbyHatsTauntLosesPower(void);
void *srd_home_rmxTauntLosesPower(void) { return srdBsrKirbyHatsTauntLosesPower(); }

/* rmxSpawnValidTeams: Spawn.load_spawn_ setup rows with a zero terminator. Two image words per entry. */
void *srd_home_rmxSpawnValidTeams(void) { return remix_ram_image_resolve(0x804937d8U); }

/* rmxSpawnValidSingles: Spawn.load_spawn_ setup rows with a zero terminator. Two image words per entry. */
void *srd_home_rmxSpawnValidSingles(void) { return remix_ram_image_resolve(0x80493900U); }

/* rmxParryIsHit: Four signedness-neutral byte counters. The native attacker hitlag code consumes this same array. */
extern void *srdBsrParryHitCounter(void);
void *srd_home_rmxParryIsHit(void) { return srdBsrParryHitCounter(); }

/* The home holding a raw Remix RAM address (RMX_RA); any other address is a port bug: stop loudly. */
void *srd_raw_home(uint32_t addr)
{
    if (addr - 0x80466f0cU < 52U) return (uint8_t *)srd_home_rmxToggleEntryHazardMode() + (addr - 0x80466f0cU);
    if (addr - 0x80466ff0U < 56U) return (uint8_t *)srd_home_rmxToggleDragonKingHudEntry() + (addr - 0x80466ff0U);
    if (addr - 0x80466f0cU < 52U) return (uint8_t *)srd_home_rmxEntryHazardMode() + (addr - 0x80466f0cU);
    if (addr - 0x8050ce6cU < 4U) return (uint8_t *)srd_home_rmxStaminaTotalHP() + (addr - 0x8050ce6cU);
    if (addr - 0x80462608U < 52U) return (uint8_t *)srd_home_rmxToggleTripping() + (addr - 0x80462608U);
    if (addr - 0x8048a778U < 32U) return (uint8_t *)srd_home_rmxFixedPokefloats() + (addr - 0x8048a778U);
    if (addr - 0x8048a478U < 32U) return (uint8_t *)srd_home_rmxFrozenFlatZone() + (addr - 0x8048a478U);
    if (addr - 0x8048a458U < 32U) return (uint8_t *)srd_home_rmxFrozenFlatZone2() + (addr - 0x8048a458U);
    if (addr - 0x8048a438U < 32U) return (uint8_t *)srd_home_rmxFrozenWorld1() + (addr - 0x8048a438U);
    if (addr - 0x8048a498U < 32U) return (uint8_t *)srd_home_rmxGbLand() + (addr - 0x8048a498U);
    if (addr - 0x80466f0cU < 52U) return (uint8_t *)srd_home_rmxToggleHazardMode() + (addr - 0x80466f0cU);
    if (addr - 0x8049c890U < 97U) return (uint8_t *)srd_home_rmxCharacterSoundTypeTable() + (addr - 0x8049c890U);
    if (addr - 0x80462ab0U < 52U) return (uint8_t *)srd_home_rmxEntryPlayMusic() + (addr - 0x80462ab0U);
    if (addr - 0x80462b98U < 64U) return (uint8_t *)srd_home_rmxEntryShowMusicTitle() + (addr - 0x80462b98U);
    if (addr - 0x804629c0U < 60U) return (uint8_t *)srd_home_rmxEntrySingleButtonMode() + (addr - 0x804629c0U);
    if (addr - 0x8058e6f4U < 1056U) return (uint8_t *)srd_home_rmxKirbyHatsExtendedSpecialParts() + (addr - 0x8058e6f4U);
    if (addr - 0x80504facU < 4U) return (uint8_t *)srd_home_rmxSizeBaseJumpingHeightMultiplier() + (addr - 0x80504facU);
    if (addr - 0x80504fa8U < 4U) return (uint8_t *)srd_home_rmxSizeJumpingHeightMultiplier() + (addr - 0x80504fa8U);
    if (addr - 0x80504fb4U < 4U) return (uint8_t *)srd_home_rmxSizeWeightMultiplier() + (addr - 0x80504fb4U);
    if (addr - 0x8058eee4U < 44U) return (uint8_t *)srd_home_rmxSpawnWithHatTable() + (addr - 0x8058eee4U);
    if (addr - 0x8045693cU < 864U) return (uint8_t *)srd_home_rmxStagesFunctionTable() + (addr - 0x8045693cU);
    if (addr - 0x804ea694U < 16U) return (uint8_t *)srd_home_rmxSurfaceConveyorSpeed() + (addr - 0x804ea694U);
    if (addr - 0x80462980U < 64U) return (uint8_t *)srd_home_rmxToggleEntryBlastzoneWarp() + (addr - 0x80462980U);
    if (addr - 0x804628a0U < 56U) return (uint8_t *)srd_home_rmxToggleEntryChargedSmashes() + (addr - 0x804628a0U);
    if (addr - 0x80462480U < 56U) return (uint8_t *)srd_home_rmxToggleEntryJapaneseSounds() + (addr - 0x80462480U);
    if (addr - 0x80462b64U < 52U) return (uint8_t *)srd_home_rmxToggleEntryMenuMusic() + (addr - 0x80462b64U);
    if (addr - 0x80462ab0U < 52U) return (uint8_t *)srd_home_rmxToggleEntryPlayMusic() + (addr - 0x80462ab0U);
    if (addr - 0x8046263cU < 48U) return (uint8_t *)srd_home_rmxToggleEntryRage() + (addr - 0x8046263cU);
    if (addr - 0x804629c0U < 60U) return (uint8_t *)srd_home_rmxToggleEntrySingleButtonMode() + (addr - 0x804629c0U);
    if (addr - 0x80461e38U < 64U) return (uint8_t *)srd_home_rmxToggleEntrySpecialModel() + (addr - 0x80461e38U);
    if (addr - 0x80462594U < 64U) return (uint8_t *)srd_home_rmxTogglePunishZCancel() + (addr - 0x80462594U);
    if (addr - 0x804a4520U < 3120U) return (uint8_t *)srd_home_rmxAllstarHighScoreBlock() + (addr - 0x804a4520U);
    if (addr - 0x804a5650U < 416U) return (uint8_t *)srd_home_rmxBonus3HighScoreBlock() + (addr - 0x804a5650U);
    if (addr - 0x8048a4d8U < 32U) return (uint8_t *)srd_home_rmxCamFixedDefault() + (addr - 0x8048a4d8U);
    if (addr - 0x8048a638U < 32U) return (uint8_t *)srd_home_rmxCamFixedFrostyVillage() + (addr - 0x8048a638U);
    if (addr - 0x8048a6f8U < 32U) return (uint8_t *)srd_home_rmxCamFixedGreatBay() + (addr - 0x8048a6f8U);
    if (addr - 0x8048a5f8U < 32U) return (uint8_t *)srd_home_rmxCamFixedHyruleCastle() + (addr - 0x8048a5f8U);
    if (addr - 0x8048a618U < 32U) return (uint8_t *)srd_home_rmxCamFixedHyruleTemple() + (addr - 0x8048a618U);
    if (addr - 0x8048a4f8U < 32U) return (uint8_t *)srd_home_rmxCamFixedIncreaseY() + (addr - 0x8048a4f8U);
    if (addr - 0x8048a538U < 32U) return (uint8_t *)srd_home_rmxCamFixedIncreaseYAndZ() + (addr - 0x8048a538U);
    if (addr - 0x8048a518U < 32U) return (uint8_t *)srd_home_rmxCamFixedIncreaseYMore() + (addr - 0x8048a518U);
    if (addr - 0x8048a698U < 32U) return (uint8_t *)srd_home_rmxCamFixedMushroomKingdomSr() + (addr - 0x8048a698U);
    if (addr - 0x8048a658U < 32U) return (uint8_t *)srd_home_rmxCamFixedN64() + (addr - 0x8048a658U);
    if (addr - 0x8048a6d8U < 32U) return (uint8_t *)srd_home_rmxCamFixedPeach2() + (addr - 0x8048a6d8U);
    if (addr - 0x8048a778U < 32U) return (uint8_t *)srd_home_rmxCamFixedPokefloats() + (addr - 0x8048a778U);
    if (addr - 0x8048a738U < 32U) return (uint8_t *)srd_home_rmxCamFixedRemixRttf() + (addr - 0x8048a738U);
    if (addr - 0x8048a758U < 32U) return (uint8_t *)srd_home_rmxCamFixedRest() + (addr - 0x8048a758U);
    if (addr - 0x8048a718U < 32U) return (uint8_t *)srd_home_rmxCamFixedRttf() + (addr - 0x8048a718U);
    if (addr - 0x8048a678U < 32U) return (uint8_t *)srd_home_rmxCamFixedSaffronCity() + (addr - 0x8048a678U);
    if (addr - 0x8048a578U < 32U) return (uint8_t *)srd_home_rmxCamFixedSectorZ() + (addr - 0x8048a578U);
    if (addr - 0x8048a5b8U < 32U) return (uint8_t *)srd_home_rmxCamFixedSectorZDlO() + (addr - 0x8048a5b8U);
    if (addr - 0x8048a598U < 32U) return (uint8_t *)srd_home_rmxCamFixedSectorZSr() + (addr - 0x8048a598U);
    if (addr - 0x8048a558U < 32U) return (uint8_t *)srd_home_rmxCamFixedShowdown() + (addr - 0x8048a558U);
    if (addr - 0x8048a6b8U < 32U) return (uint8_t *)srd_home_rmxCamFixedSmashketball() + (addr - 0x8048a6b8U);
    if (addr - 0x8048a5d8U < 32U) return (uint8_t *)srd_home_rmxCamFixedYoshisIsland() + (addr - 0x8048a5d8U);
    if (addr - 0x8048a478U < 32U) return (uint8_t *)srd_home_rmxCamFrozenFlatZone() + (addr - 0x8048a478U);
    if (addr - 0x8048a458U < 32U) return (uint8_t *)srd_home_rmxCamFrozenFlatZone2() + (addr - 0x8048a458U);
    if (addr - 0x8048a438U < 32U) return (uint8_t *)srd_home_rmxCamFrozenWorld1() + (addr - 0x8048a438U);
    if (addr - 0x8048a498U < 32U) return (uint8_t *)srd_home_rmxCamGbLand() + (addr - 0x8048a498U);
    if (addr - 0x8049c890U < 97U) return (uint8_t *)srd_home_rmxCharSoundTypeTable() + (addr - 0x8049c890U);
    if (addr - 0x8049e3e4U < 196U) return (uint8_t *)srd_home_rmxCharYoshiEggColorTable() + (addr - 0x8049e3e4U);
    if (addr - 0x8049e6fcU < 388U) return (uint8_t *)srd_home_rmxCharacterFighterDKModeTable() + (addr - 0x8049e6fcU);
    if (addr - 0x804992f0U < 400U) return (uint8_t *)srd_home_rmxCharacterGfxRoutineEndTable() + (addr - 0x804992f0U);
    if (addr - 0x8049c900U < 48U) return (uint8_t *)srd_home_rmxCharacterSoundTypeJTable() + (addr - 0x8049c900U);
    if (addr - 0x8048aa1eU < 46U) return (uint8_t *)srd_home_rmxComboActionTable() + (addr - 0x8048aa1eU);
    if (addr - 0x8048aa14U < 10U) return (uint8_t *)srd_home_rmxComboActionTableTechChase() + (addr - 0x8048aa14U);
    if (addr - 0x80470820U < 192U) return (uint8_t *)srd_home_rmxCommandTable() + (addr - 0x80470820U);
    if (addr - 0x804708e0U < 192U) return (uint8_t *)srd_home_rmxCommandTable2() + (addr - 0x804708e0U);
    if (addr - 0x80528334U < 16U) return (uint8_t *)srd_home_rmxCostumesModelDisplayForPort() + (addr - 0x80528334U);
    if (addr - 0x804a54b0U < 416U) return (uint8_t *)srd_home_rmxCruelHighScoreBlock() + (addr - 0x804a54b0U);
    if (addr - 0x8050f7a4U < 44U) return (uint8_t *)srd_home_rmxCruelJumpTable() + (addr - 0x8050f7a4U);
    if (addr - 0x80520e18U < 32U) return (uint8_t *)srd_home_rmxCssIdTable() + (addr - 0x80520e18U);
    if (addr - 0x80521044U < 100U) return (uint8_t *)srd_home_rmxCssPortraitIdTable() + (addr - 0x80521044U);
    if (addr - 0x80520e3cU < 128U) return (uint8_t *)srd_home_rmxCssPortraitOffsetTable() + (addr - 0x80520e3cU);
    if (addr - 0x80520db4U < 48U) return (uint8_t *)srd_home_rmxCssPortraitXPos() + (addr - 0x80520db4U);
    if (addr - 0x8049e014U < 388U) return (uint8_t *)srd_home_rmxCustomCaptureDkInterruptTable() + (addr - 0x8049e014U);
    if (addr - 0x804e9fe4U < 16U) return (uint8_t *)srd_home_rmxCustomLighting1() + (addr - 0x804e9fe4U);
    if (addr - 0x804e9ff4U < 16U) return (uint8_t *)srd_home_rmxCustomLighting2() + (addr - 0x804e9ff4U);
    if (addr - 0x804e9e00U < 172U) return (uint8_t *)srd_home_rmxCustomVictoryFileTable() + (addr - 0x804e9e00U);
    if (addr - 0x8050a150U < 64U) return (uint8_t *)srd_home_rmxDamageOnHitGfxTable() + (addr - 0x8050a150U);
    if (addr - 0x8056ffb4U < 24U) return (uint8_t *)srd_home_rmxDededeJumpMultiplierTable() + (addr - 0x8056ffb4U);
    if (addr - 0x80516c10U < 16U) return (uint8_t *)srd_home_rmxDragonKingColorFfa() + (addr - 0x80516c10U);
    if (addr - 0x80516c20U < 16U) return (uint8_t *)srd_home_rmxDragonKingColorTeam() + (addr - 0x80516c20U);
    if (addr - 0x80467028U < 52U) return (uint8_t *)srd_home_rmxEntryCameraMode() + (addr - 0x80467028U);
    if (addr - 0x80462454U < 44U) return (uint8_t *)srd_home_rmxEntryDiModifiers() + (addr - 0x80462454U);
    if (addr - 0x804625d4U < 52U) return (uint8_t *)srd_home_rmxEntryImprovedAi() + (addr - 0x804625d4U);
    if (addr - 0x80461e00U < 56U) return (uint8_t *)srd_home_rmxEntryModelDisplay() + (addr - 0x80461e00U);
    if (addr - 0x80462944U < 60U) return (uint8_t *)srd_home_rmxEntrySpecialZoom() + (addr - 0x80462944U);
    if (addr - 0x80462608U < 52U) return (uint8_t *)srd_home_rmxEntryTripping() + (addr - 0x80462608U);
    if (addr - 0x80466f40U < 52U) return (uint8_t *)srd_home_rmxEntryWhispyMode() + (addr - 0x80466f40U);
    if (addr - 0x80462060U < 52U) return (uint8_t *)srd_home_rmxEntryWidescreen() + (addr - 0x80462060U);
    if (addr - 0x804a2e40U < 2736U) return (uint8_t *)srd_home_rmxExtHighScoreBlock() + (addr - 0x804a2e40U);
    if (addr - 0x804a57f0U < 416U) return (uint8_t *)srd_home_rmxHrcHighScoreBlock() + (addr - 0x804a57f0U);
    if (addr - 0x8050cd5cU < 4U) return (uint8_t *)srd_home_rmxInitialPreviousStockCountTable() + (addr - 0x8050cd5cU);
    if (addr - 0x80444e90U < 32U) return (uint8_t *)srd_home_rmxItemSpawnGfxTable() + (addr - 0x80444e90U);
    if (addr - 0x80543a84U < 4U) return (uint8_t *)srd_home_rmxJLinkUSPLandingFSM() + (addr - 0x80543a84U);
    if (addr - 0x80443424U < 16U) return (uint8_t *)srd_home_rmxJoypadTauntMaskPerPort() + (addr - 0x80443424U);
    if (addr - 0x80443484U < 16U) return (uint8_t *)srd_home_rmxJoypadTauntMaskTable() + (addr - 0x80443484U);
    if (addr - 0x8056c4bcU < 8U) return (uint8_t *)srd_home_rmxMarinaJumpHeightTable() + (addr - 0x8056c4bcU);
    if (addr - 0x80412040U < 384U) return (uint8_t *)srd_home_rmxMidiMasterVolumeOverrideTable() + (addr - 0x80412040U);
    if (addr - 0x804a5310U < 416U) return (uint8_t *)srd_home_rmxMultimanHighScoreBlock() + (addr - 0x804a5310U);
    if (addr - 0x8049e31cU < 100U) return (uint8_t *)srd_home_rmxNessJumpTable() + (addr - 0x8049e31cU);
    if (addr - 0x805281d0U < 100U) return (uint8_t *)srd_home_rmxNumCostumes() + (addr - 0x805281d0U);
    if (addr - 0x804933f8U < 4U) return (uint8_t *)srd_home_rmxOverlayFlagPerfectLand() + (addr - 0x804933f8U);
    if (addr - 0x80512b58U < 36U) return (uint8_t *)srd_home_rmxPerfectShieldReflectHitbox() + (addr - 0x80512b58U);
    if (addr - 0x804a38f0U < 3120U) return (uint8_t *)srd_home_rmxRemix1pHighScoreBlock() + (addr - 0x804a38f0U);
    if (addr - 0x804f73d0U < 404U) return (uint8_t *)srd_home_rmxRemixBonus3HighScoreBlock() + (addr - 0x804f73d0U);
    if (addr - 0x804f28b0U < 16U) return (uint8_t *)srd_home_rmxRemixBonusHighScoreBlock() + (addr - 0x804f28b0U);
    if (addr - 0x804002dcU < 776U) return (uint8_t *)srd_home_rmxRenderCharacterOffsetsCustom() + (addr - 0x804002dcU);
    if (addr - 0x8053732cU < 388U) return (uint8_t *)srd_home_rmxSeriesLogoColorTable() + (addr - 0x8053732cU);
    if (addr - 0x805371a8U < 388U) return (uint8_t *)srd_home_rmxSeriesLogoOffsetTable() + (addr - 0x805371a8U);
    if (addr - 0x805374b0U < 388U) return (uint8_t *)srd_home_rmxSeriesLogoZoomTable() + (addr - 0x805374b0U);
    if (addr - 0x8051810cU < 32U) return (uint8_t *)srd_home_rmxSfxReplaceHardlandTable() + (addr - 0x8051810cU);
    if (addr - 0x805180d8U < 52U) return (uint8_t *)srd_home_rmxSfxReplaceLandTable() + (addr - 0x805180d8U);
    if (addr - 0x80518078U < 96U) return (uint8_t *)srd_home_rmxSfxReplaceStepTable() + (addr - 0x80518078U);
    if (addr - 0x8049e3e4U < 196U) return (uint8_t *)srd_home_rmxShieldEggDefaultTable() + (addr - 0x8049e3e4U);
    if (addr - 0x804e0d04U < 64U) return (uint8_t *)srd_home_rmxShieldEntryPalettes() + (addr - 0x804e0d04U);
    if (addr - 0x804e07c8U < 64U) return (uint8_t *)srd_home_rmxShieldTableCustom() + (addr - 0x804e07c8U);
    if (addr - 0x804e07a8U < 16U) return (uint8_t *)srd_home_rmxShieldTableFfa() + (addr - 0x804e07a8U);
    if (addr - 0x804e07b8U < 16U) return (uint8_t *)srd_home_rmxShieldTableTeam() + (addr - 0x804e07b8U);
    if (addr - 0x80504facU < 4U) return (uint8_t *)srd_home_rmxSizeBaseJumpHeightMultiplier() + (addr - 0x80504facU);
    if (addr - 0x80504f98U < 4U) return (uint8_t *)srd_home_rmxSizeBrakeForceMultiplier() + (addr - 0x80504f98U);
    if (addr - 0x80504f9cU < 4U) return (uint8_t *)srd_home_rmxSizeDashMultiplier() + (addr - 0x80504f9cU);
    if (addr - 0x80504fa8U < 4U) return (uint8_t *)srd_home_rmxSizeJumpHeightMultiplier() + (addr - 0x80504fa8U);
    if (addr - 0x80504fb0U < 4U) return (uint8_t *)srd_home_rmxSizeSecondJumpHeightMultiplier() + (addr - 0x80504fb0U);
    if (addr - 0x80504fb0U < 4U) return (uint8_t *)srd_home_rmxSizeSecondJumpingHeightMultiplier() + (addr - 0x80504fb0U);
    if (addr - 0x80504f94U < 4U) return (uint8_t *)srd_home_rmxSizeWalkingSpeedMultiplier() + (addr - 0x80504f94U);
    if (addr - 0x80504fb4U < 4U) return (uint8_t *)srd_home_rmxSizeWeightMult() + (addr - 0x80504fb4U);
    if (addr - 0x80576780U < 64U) return (uint8_t *)srd_home_rmxSlippyHipTranslationMenuTable() + (addr - 0x80576780U);
    if (addr - 0x805763a0U < 992U) return (uint8_t *)srd_home_rmxSlippyHipTranslationTable() + (addr - 0x805763a0U);
    if (addr - 0x80503898U < 4U) return (uint8_t *)srd_home_rmxSmashketballPlayerSpawns() + (addr - 0x80503898U);
    if (addr - 0x80495438U < 6912U) return (uint8_t *)srd_home_rmxSpawnNeutralTable() + (addr - 0x80495438U);
    if (addr - 0x80493938U < 6912U) return (uint8_t *)srd_home_rmxSpawnOriginalTable() + (addr - 0x80493938U);
    if (addr - 0x80517e68U < 24U) return (uint8_t *)srd_home_rmxSpeedWaitingTimeTable() + (addr - 0x80517e68U);
    if (addr - 0x80457e6cU < 216U) return (uint8_t *)srd_home_rmxStagesClassTable() + (addr - 0x80457e6cU);
    if (addr - 0x80453a48U < 16U) return (uint8_t *)srd_home_rmxStartWithItem() + (addr - 0x80453a48U);
    if (addr - 0x804539f8U < 80U) return (uint8_t *)srd_home_rmxStartWithTable() + (addr - 0x804539f8U);
    if (addr - 0x805151f0U < 16U) return (uint8_t *)srd_home_rmxTeamPanelTable() + (addr - 0x805151f0U);
    if (addr - 0x80518ae4U < 28U) return (uint8_t *)srd_home_rmxTechOptionTable() + (addr - 0x80518ae4U);
    if (addr - 0x804623bcU < 56U) return (uint8_t *)srd_home_rmxToggleBlastzoneGfx() + (addr - 0x804623bcU);
    if (addr - 0x80467028U < 52U) return (uint8_t *)srd_home_rmxToggleCameraMode() + (addr - 0x80467028U);
    if (addr - 0x8046210cU < 52U) return (uint8_t *)srd_home_rmxToggleDisableHud() + (addr - 0x8046210cU);
    if (addr - 0x804626a8U < 52U) return (uint8_t *)srd_home_rmxToggleEntryAirDodge() + (addr - 0x804626a8U);
    if (addr - 0x80462bdcU < 52U) return (uint8_t *)srd_home_rmxToggleEntryBgmVolume() + (addr - 0x80462bdcU);
    if (addr - 0x80462c10U < 52U) return (uint8_t *)srd_home_rmxToggleEntryFgmVolume() + (addr - 0x80462c10U);
    if (addr - 0x80462354U < 52U) return (uint8_t *)srd_home_rmxToggleEntryFlashGuard() + (addr - 0x80462354U);
    if (addr - 0x80461dc4U < 60U) return (uint8_t *)srd_home_rmxToggleEntryFps() + (addr - 0x80461dc4U);
    if (addr - 0x80462180U < 64U) return (uint8_t *)srd_home_rmxToggleEntryFullResults() + (addr - 0x80462180U);
    if (addr - 0x80462910U < 52U) return (uint8_t *)srd_home_rmxToggleEntryGameSpeed() + (addr - 0x80462910U);
    if (addr - 0x80462424U < 48U) return (uint8_t *)srd_home_rmxToggleEntryHitlag() + (addr - 0x80462424U);
    if (addr - 0x804625d4U < 52U) return (uint8_t *)srd_home_rmxToggleEntryImprovedAI() + (addr - 0x804625d4U);
    if (addr - 0x80461efcU < 64U) return (uint8_t *)srd_home_rmxToggleEntryImprovedComboMeter() + (addr - 0x80461efcU);
    if (addr - 0x804624f4U < 56U) return (uint8_t *)srd_home_rmxToggleEntryMomentumSlide() + (addr - 0x804624f4U);
    if (addr - 0x80462784U < 56U) return (uint8_t *)srd_home_rmxToggleEntryParry() + (addr - 0x80462784U);
    if (addr - 0x80462748U < 60U) return (uint8_t *)srd_home_rmxToggleEntryPerfectShield() + (addr - 0x80462748U);
    if (addr - 0x80466f74U < 64U) return (uint8_t *)srd_home_rmxToggleEntrySaffronPokeRate() + (addr - 0x80466f74U);
    if (addr - 0x8046252cU < 52U) return (uint8_t *)srd_home_rmxToggleEntryShieldStun() + (addr - 0x8046252cU);
    if (addr - 0x80461f3cU < 64U) return (uint8_t *)srd_home_rmxToggleEntryTechChaseComboMeter() + (addr - 0x80461f3cU);
    if (addr - 0x80466f40U < 52U) return (uint8_t *)srd_home_rmxToggleEntryWhispyMode() + (addr - 0x80466f40U);
    if (addr - 0x80461d88U < 60U) return (uint8_t *)srd_home_rmxToggleFlashZCancel() + (addr - 0x80461d88U);
    if (addr - 0x80462910U < 52U) return (uint8_t *)srd_home_rmxToggleGameSpeed() + (addr - 0x80462910U);
    if (addr - 0x804625d4U < 52U) return (uint8_t *)srd_home_rmxToggleImprovedAI() + (addr - 0x804625d4U);
    if (addr - 0x804626dcU < 52U) return (uint8_t *)srd_home_rmxToggleJabLock() + (addr - 0x804626dcU);
    if (addr - 0x80461e00U < 56U) return (uint8_t *)srd_home_rmxToggleModelDisplay() + (addr - 0x80461e00U);
    if (addr - 0x80461ff0U < 56U) return (uint8_t *)srd_home_rmxToggleNeutralSpawnsArr() + (addr - 0x80461ff0U);
    if (addr - 0x8046230cU < 64U) return (uint8_t *)srd_home_rmxTogglePKReflectCrashFix() + (addr - 0x8046230cU);
    if (addr - 0x80462784U < 56U) return (uint8_t *)srd_home_rmxToggleParryArr() + (addr - 0x80462784U);
    if (addr - 0x80462748U < 60U) return (uint8_t *)srd_home_rmxTogglePerfectShieldArr() + (addr - 0x80462748U);
    if (addr - 0x80461d18U < 56U) return (uint8_t *)srd_home_rmxTogglePracticeOverlay() + (addr - 0x80461d18U);
    if (addr - 0x8046263cU < 48U) return (uint8_t *)srd_home_rmxToggleRage() + (addr - 0x8046263cU);
    if (addr - 0x804629c0U < 60U) return (uint8_t *)srd_home_rmxToggleSingleButton() + (addr - 0x804629c0U);
    if (addr - 0x80466f40U < 52U) return (uint8_t *)srd_home_rmxToggleWhispyMode() + (addr - 0x80466f40U);
    if (addr - 0x80462060U < 52U) return (uint8_t *)srd_home_rmxToggleWidescreen() + (addr - 0x80462060U);
    if (addr - 0x80462560U < 52U) return (uint8_t *)srd_home_rmxToggleZCancelOpts() + (addr - 0x80462560U);
    if (addr - 0x804629fcU < 64U) return (uint8_t *)srd_home_rmxTogglesEntryItemDropping() + (addr - 0x804629fcU);
    if (addr - 0x80462388U < 52U) return (uint8_t *)srd_home_rmxTogglesEntryScreenshake() + (addr - 0x80462388U);
    if (addr - 0x804e3ab8U < 48U) return (uint8_t *)srd_home_rmxTrainingOosInputsFrame1() + (addr - 0x804e3ab8U);
    if (addr - 0x804e3ae8U < 48U) return (uint8_t *)srd_home_rmxTrainingOosInputsFrame2() + (addr - 0x804e3ae8U);
    if (addr - 0x804f7f64U < 4U) return (uint8_t *)srd_home_rmxTwelveCbCurrGame() + (addr - 0x804f7f64U);
    if (addr - 0x804f7f64U < 4U) return (uint8_t *)srd_home_rmxTwelveCbCurrentGame() + (addr - 0x804f7f64U);
    if (addr - 0x804f7f64U < 4U) return (uint8_t *)srd_home_rmxTwelveCharBattleCurrentGame() + (addr - 0x804f7f64U);
    if (addr - 0x80543a80U < 4U) return (uint8_t *)srd_home_rmxYLinkUSPLandingFSM() + (addr - 0x80543a80U);
    if (addr - 0x80504f54U < 16U) return (uint8_t *)srd_home_rmxSizeMultiplierTable() + (addr - 0x80504f54U);
    if (addr - 0x80504f64U < 16U) return (uint8_t *)srd_home_rmxSizeBaseMultiplierTable() + (addr - 0x80504f64U);
    if (addr - 0x80504f84U < 16U) return (uint8_t *)srd_home_rmxSizeMatchStateTable() + (addr - 0x80504f84U);
    if (addr - 0x80504f54U < 16U) return (uint8_t *)srd_home_rmxSizeMultiplier() + (addr - 0x80504f54U);
    if (addr - 0x80504fa4U < 4U) return (uint8_t *)srd_home_rmxSizeRunningSpeedMultiplier() + (addr - 0x80504fa4U);
    if (addr - 0x8053e5c0U < 80U) return (uint8_t *)srd_home_rmxPikaThunderDesc2D() + (addr - 0x8053e5c0U);
    if (addr - 0x8053e690U < 80U) return (uint8_t *)srd_home_rmxPikaThunderDescJPika() + (addr - 0x8053e690U);
    if (addr - 0x8053e760U < 80U) return (uint8_t *)srd_home_rmxPikaJoltAirDescJPika() + (addr - 0x8053e760U);
    if (addr - 0x8053e7b0U < 76U) return (uint8_t *)srd_home_rmxPikaJoltGroundDescJPika() + (addr - 0x8053e7b0U);
    if (addr - 0x80555f20U < 40U) return (uint8_t *)srd_home_rmxWolfReflectorDesc() + (addr - 0x80555f20U);
    if (addr - 0x80556090U < 40U) return (uint8_t *)srd_home_rmxSlippyReflectorDesc() + (addr - 0x80556090U);
    if (addr - 0x804ea86cU < 4U) return (uint8_t *)srd_home_rmxSPModeFlag() + (addr - 0x804ea86cU);
    if (addr - 0x8049c0c0U < 400U) return (uint8_t *)srd_home_rmxCharacterThrownHitboxTable() + (addr - 0x8049c0c0U);
    if (addr - 0x80504fa0U < 4U) return (uint8_t *)srd_home_rmxSizeDashDecelMultiplier() + (addr - 0x80504fa0U);
    if (addr - 0x80497230U < 388U) return (uint8_t *)srd_home_rmxCharJab3TimerTable() + (addr - 0x80497230U);
    if (addr - 0x8057b568U < 16U) return (uint8_t *)srd_home_dRmxEbiNSPKirbyGroundToAirTable() + (addr - 0x8057b568U);
    if (addr - 0x8057b578U < 8U) return (uint8_t *)srd_home_dRmxEbiNSPKirbyAirToGroundTable() + (addr - 0x8057b578U);
    if (addr - 0x80570d14U < 8U) return (uint8_t *)srd_home_dRmxGoemonNSPAirToGroundTable() + (addr - 0x80570d14U);
    if (addr - 0x80570d04U < 16U) return (uint8_t *)srd_home_dRmxGoemonNSPGroundToAirTable() + (addr - 0x80570d04U);
    if (addr - 0x8057b54cU < 8U) return (uint8_t *)srd_home_dRmxEbiNSPAirToGroundTable() + (addr - 0x8057b54cU);
    if (addr - 0x8056a178U < 56U) return (uint8_t *)srd_home_dRmxMarinaDSPAirToGroundTable() + (addr - 0x8056a178U);
    if (addr - 0x8056a1b0U < 64U) return (uint8_t *)srd_home_dRmxMarinaDSPGroundToAirTable() + (addr - 0x8056a1b0U);
    if (addr - 0x805804e0U < 112U) return (uint8_t *)srd_home_rmxCrashSpinColors() + (addr - 0x805804e0U);
    if (addr - 0x80580550U < 112U) return (uint8_t *)srd_home_rmxKirbySpinColors() + (addr - 0x80580550U);
    if (addr - 0x8056d530U < 12U) return (uint8_t *)srd_home_rmxDededeNSPWalkSpeed() + (addr - 0x8056d530U);
    if (addr - 0x8049c250U < 388U) return (uint8_t *)srd_home_rmxFThrownActionTable() + (addr - 0x8049c250U);
    if (addr - 0x8049c3e0U < 388U) return (uint8_t *)srd_home_rmxBThrownActionTable() + (addr - 0x8049c3e0U);
    if (addr - 0x8048afc0U < 4U) return (uint8_t *)srd_home_rmxFdTimerStart() + (addr - 0x8048afc0U);
    if (addr - 0x805169dcU < 48U) return (uint8_t *)srd_home_rmxDragonKingWidths() + (addr - 0x805169dcU);
    if (addr - 0x8054bd8cU < 4U) return (uint8_t *)srd_home_rmxJFalconDiveAirAccelMul() + (addr - 0x8054bd8cU);
    if (addr - 0x8054bd90U < 4U) return (uint8_t *)srd_home_rmxJFalconDiveAirSpeedMaxMul() + (addr - 0x8054bd90U);
    if (addr - 0x804627bcU < 56U) return (uint8_t *)srd_home_rmxToggleEntrySpotDodge() + (addr - 0x804627bcU);
    if (addr - 0x80512f8cU < 20U) return (uint8_t *)srd_home_rmxSpotDodgeMoveset() + (addr - 0x80512f8cU);
    if (addr - 0x80485f64U < 132U) return (uint8_t *)srd_home_rmxGfxIdToInstructionsId() + (addr - 0x80485f64U);
    if (addr - 0x80485f64U < 132U) return (uint8_t *)srd_home_rmxGfxInstructionsIdMap() + (addr - 0x80485f64U);
    if (addr - 0x8049af90U < 388U) return (uint8_t *)srd_home_rmxVSRecordTable() + (addr - 0x8049af90U);
    if (addr - 0x8051576cU < 96U) return (uint8_t *)srd_home_rmxCustomShuffleTable() + (addr - 0x8051576cU);
    if (addr - 0x804539f8U < 76U) return (uint8_t *)srd_home_Item_start_with_table() + (addr - 0x804539f8U);
    if (addr - 0x804e5618U < 32U) return (uint8_t *)srd_home_rmxComboTeamOffsets() + (addr - 0x804e5618U);
    if (addr - 0x80557a9cU < 24U) return (uint8_t *)srd_home_grenade_attributes_struct() + (addr - 0x80557a9cU);
    if (addr - 0x8044e118U < 24U) return (uint8_t *)srd_home_rmxItemFlashbangAttributes() + (addr - 0x8044e118U);
    if (addr - 0x8044d2e8U < 32U) return (uint8_t *)srd_home_rmxItemGordoAttributes() + (addr - 0x8044d2e8U);
    if (addr - 0x80560af0U < 48U) return (uint8_t *)srd_home_rmxSonicUSPSpringProperties() + (addr - 0x80560af0U);
    if (addr - 0x80581330U < 16U) return (uint8_t *)srd_home_track_dig_wait() + (addr - 0x80581330U);
    if (addr - 0x80581310U < 32U) return (uint8_t *)srd_home_track_dig_turn() + (addr - 0x80581310U);
    if (addr - 0x80581340U < 140U) return (uint8_t *)srd_home_track_dig_end() + (addr - 0x80581340U);
    if (addr - 0x80556f80U < 48U) return (uint8_t *)srd_home_nut_properties_struct() + (addr - 0x80556f80U);
    if (addr - 0x80570d1cU < 20U) return (uint8_t *)srd_home_dRmxGoemonNSPCycleLengthTable() + (addr - 0x80570d1cU);
    if (addr - 0x80570d30U < 14U) return (uint8_t *)srd_home_dRmxGoemonNSPKirbyGroundToAirTable() + (addr - 0x80570d30U);
    if (addr - 0x80570d40U < 6U) return (uint8_t *)srd_home_dRmxGoemonNSPKirbyAirToGroundTable() + (addr - 0x80570d40U);
    if (addr - 0x80571220U < 48U) return (uint8_t *)srd_home_ryo_properties_struct() + (addr - 0x80571220U);
    if (addr - 0x80571250U < 48U) return (uint8_t *)srd_home_fire_ryo_properties_struct() + (addr - 0x80571250U);
    if (addr - 0x805784d0U < 48U) return (uint8_t *)srd_home_rmxBanjoNSPForwardEggProperties() + (addr - 0x805784d0U);
    if (addr - 0x80578540U < 48U) return (uint8_t *)srd_home_backward_egg_properties_struct() + (addr - 0x80578540U);
    if (addr - 0x80566710U < 48U) return (uint8_t *)srd_home_rmxSheikNSPNeedleProperties() + (addr - 0x80566710U);
    if (addr - 0x80589350U < 48U) return (uint8_t *)srd_home_rmxLankyNSPGrapeProperties() + (addr - 0x80589350U);
    if (addr - 0x8048d500U < 144U) return (uint8_t *)srd_home_rmxDreamGreensOffsets() + (addr - 0x8048d500U);
    if (addr - 0x80462830U < 56U) return (uint8_t *)srd_home_rmxToggleLedgeTrumpArr() + (addr - 0x80462830U);
    if (addr - 0x80498fd0U < 388U) return (uint8_t *)srd_home_rmxInitialScriptTable() + (addr - 0x80498fd0U);
    if (addr - 0x8058eee4U < 44U) return (uint8_t *)srd_home_rmxSpawnWithTable() + (addr - 0x8058eee4U);
    if (addr - 0x804937d8U < 296U) return (uint8_t *)srd_home_rmxSpawnValidTeams() + (addr - 0x804937d8U);
    if (addr - 0x80493900U < 56U) return (uint8_t *)srd_home_rmxSpawnValidSingles() + (addr - 0x80493900U);
    fprintf(stderr, "srd_raw_home: no home for 0x%08x\n", (unsigned)addr);
    abort();
}

#include "parent_adapters.h"
