/* SRD twin of src/remix/hook-parents/ifCommonPlayerDamageUpdateDigits.c (written by make_twin.py).
 * source-sha256-lf: 0c6c0d18f6b2a956a3f87f5336906c032856727d4cf9488c307872cc36cf21da
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ifCommonPlayerDamageUpdateDigits -> BSR's ifCommonPlayerDamageUpdateDigits through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ifCommonPlayerDamageUpdateDigits (vanilla 0x8010E8F4, ovl2, ROM 0x08A0F4, 860 bytes).
// Folded Remix 2.0.1 patches:
//   0x8010E95C  Stamina.stamina_dark_fix_2 (0x8050CF58, 124 B): rescales prev_damage in Stamina mode when total_hp >= 301.
//   0x8010E9E4  DragonKingUSP.drain_flash_fix_ (0x8057D704, 112 B): suppresses white flash during Dragon King USP drain.
//   0x8010E9FC  Stamina.stamina_display_ (0x8050CE70, 120 B): shows HP in Stamina mode and Giga Bowser (0x35) in Remix 1P.
//   0x8010EA0C  SinglePlayerModes.master_hand_HP_display_ (0x804EC588, 72 B): scales boss HP (200/250/300) by difficulty in Remix 1P.
//   0x8010EB68  DragonKingHUD.set_horizontal_spacing_ (0x80516A5C, 80 B): uses DragonKingHUD.dragon_king_widths when active.
//   0x8010EC28  Stamina.stamina_dark_ (0x8050CEE8, 112 B): stores rescaled darkness damage in Stamina mode.
#include <if/interface.h>
#include <ef/effect.h>
#include <ft/fighter.h>
#include <it/item.h>
#include <gr/ground.h>
#include <sc/scene.h>
#include <sys/video.h>
#include <sys/rdp.h>
#include <reloc_data.h>
#include "rmx.h"

extern s32 dIFCommonPlayerDamageDigitWidths[];
extern IFPlayerCommon gIFCommonPlayerInterface;
extern IFPlayerDamage sIFCommonPlayerDamageInterface[GMCOMMON_PLAYERS_MAX];
extern s32 ifCommonPlayerDamageGetPercentArrayID(s32 damage, u8 *digits);
extern s32 ifCommonPlayerDamageGetHitPointsArrayID(s32 damage, u8 *digits);
extern s32 ifCommonPlayerDamageGetDigitOffset(s32 digit_count, u8 *digit_ids);

static s32 rmxHP_cvtWS(f32 x)
{
    s32 i = (s32)x;
    f32 frac = x - (f32)i;

    if ((frac > 0.5F) || ((frac == 0.5F) && ((i & 1) != 0)))
    {
        i++;
    }
    return i;
}

void rmxHP_ifCommonPlayerDamageUpdateDigits(GObj *interface_gobj)
{
    s32 player;
    IFDCharacter *ifchar;
    SObj *sobj;
    s32 damage_scale;
    s32 start_damage;
    s32 prev_damage;
    s32 char_count;
    s32 hitpoints;
    s32 digit_id;
    s32 color_id;
    s32 pos_adjust_wait;
    s32 flash_reset_wait;
    s32 unused[2];
    f32 scale;
    u8 digits[4];
    s32 sprite_id;
    f32 offset;
    s32 damage;
    f32 pos_x;
    s32 *widths;
    u32 dk_toggle;
    s32 save_damage;

    player = ifGetPlayer(interface_gobj);
    widths = dIFCommonPlayerDamageDigitWidths;
    dk_toggle = *(u32 *)RMX_RA(0x80466FF4);
    if (dk_toggle != 2)
    {
        if ((dk_toggle == 1) || (gSCManagerBattleState->gkind == 0x35) || (gSCManagerBattleState->gkind == 0xAD))
        {
            widths = (s32 *)RMX_DH(0x805169DC, rmxDragonKingWidths, 0);
        }
    }
    damage = start_damage = gSCManagerBattleState->players[player].stock_damage_all;

    if (damage > 999)
    {
        damage = 999;
    }
    scale = sIFCommonPlayerDamageInterface[player].scale;
    prev_damage = sIFCommonPlayerDamageInterface[player].damage;

    if ((gSCManagerSceneData.scene_curr == 0x16) && (*(u8 *)RMX_DX(0x800A4D0B, &(u8){RMX_VS_RULES()}) == 5))
    {
        s32 total_hp = *(s32 *)RMX_DX(0x8050CE6C, &(s32){rmxStaminaGetTotalHP()}) + 1;

        if (!(total_hp < 0x12D))
        {
            f32 ratio = (f32)total_hp / 300.0F;

            prev_damage = rmxHP_cvtWS((f32)prev_damage * ratio) + 2;
        }
    }
    damage_scale = start_damage - prev_damage;

    if (damage_scale == 0)
    {
        if (scale == 1.0F)
        {
            return;
        }
    }
    else if (damage_scale < 0)
    {
        scale = 1.0F;
    }
    else
    {
        sIFCommonPlayerDamageInterface[player].pos_adjust_wait = 4;
        sIFCommonPlayerDamageInterface[player].flash_reset_wait = 1;

        scale = (damage_scale / 300.0F) + 1.0F;
    }
    pos_adjust_wait = sIFCommonPlayerDamageInterface[player].pos_adjust_wait;
    flash_reset_wait = sIFCommonPlayerDamageInterface[player].flash_reset_wait;

    {
        sb32 suppress_flash = FALSE;
        GObj *pg = gSCManagerBattleState->players[player].fighter_gobj;

        if (pg != NULL)
        {
            FTStruct *pfp = ftGetStruct(pg);

            if ((pfp != NULL) && (pfp->capture_gobj != NULL))
            {
                FTStruct *cfp = ftGetStruct(pfp->capture_gobj);

                if ((cfp->fkind == 0x47) && ((cfp->status_id == 0xF2) || (cfp->status_id == 0xF0)) && (cfp->motion_vars.flags.flag0 != 0))
                {
                    suppress_flash = TRUE;
                }
            }
        }
        if (!suppress_flash && (flash_reset_wait != 0))
        {
            color_id = GMCOMMON_PLAYERS_MAX;
        }
        else color_id = player;
    }

    if ((gSCManagerSceneData.scene_curr == 0x16) && (*(u8 *)RMX_DX(0x800A4D0B, &(u8){RMX_VS_RULES()}) == 5))
    {
        hitpoints = (*(s32 *)RMX_DX(0x8050CE6C, &(s32){rmxStaminaGetTotalHP()}) + 1) - damage;

        if (hitpoints < 0)
        {
            hitpoints = 0;
        }
        sIFCommonPlayerDamageInterface[player].char_display_count = char_count = ifCommonPlayerDamageGetHitPointsArrayID(hitpoints, digits);
    }
    else
    {
        s32 boss_kind = nFTKindBoss;

        if ((gSCManagerSceneData.scene_curr != 0x16) && (*(s32 *)RMX_RA(0x804EA86C) == 4) && (gSCManagerBattleState->players[player].team != 0))
        {
            boss_kind = 0x35;
        }
        if (gSCManagerBattleState->players[player].fkind == boss_kind)
        {
            s32 max_hp = 300;

            if (*(s32 *)RMX_RA(0x804EA86C) == 4)
            {
                u8 diff = *(u8 *)RMX_DX(0x800A493A, &gSCManagerBackupData.spgame_difficulty);

                if (diff < 2)
                {
                    max_hp = 200;
                }
                else if (diff < 4)
                {
                    max_hp = 250;
                }
            }
            hitpoints = max_hp - damage;

            if (hitpoints < 0)
            {
                hitpoints = 0;
            }
            sIFCommonPlayerDamageInterface[player].char_display_count = char_count = ifCommonPlayerDamageGetHitPointsArrayID(hitpoints, digits);
        }
        else sIFCommonPlayerDamageInterface[player].char_display_count = char_count = ifCommonPlayerDamageGetPercentArrayID(damage, digits);
    }

    pos_x = (ifCommonPlayerDamageGetDigitOffset(char_count, digits) * scale * 0.5F);

    pos_x = gIFCommonPlayerInterface.player_pos_x[player] + pos_x;

    if ((scale > 1.0F) && (pos_adjust_wait == 0))
    {
        scale -= 0.05F;

        if (scale < 1.0F)
        {
            scale = 1.0F;
        }
    }
    digit_id = char_count - 1;

    sobj = SObjGetStruct(interface_gobj)->next;

    while (sobj != NULL)
    {
        if (digit_id < 0)
        {
            sobj->sprite.attr |= SP_HIDDEN;
        }
        else
        {
            sprite_id = digits[digit_id];
            ifchar = sobj->user_data.p;

            ifchar->image_id = sprite_id;

            offset = widths[sprite_id] * scale;

            ifchar->pos.x = (pos_x - (offset * 0.5F));
            ifchar->pos.y = gIFCommonPlayerInterface.player_pos_y;

            pos_x -= offset;

            sobj->sprite.attr &= ~SP_HIDDEN;
        }
        sobj = sobj->next;

        digit_id--;
    }
    if (pos_adjust_wait > 0)
    {
        pos_adjust_wait--;
    }
    if (flash_reset_wait > 0)
    {
        flash_reset_wait--;
    }
    save_damage = start_damage;
    if ((gSCManagerSceneData.scene_curr == 0x16) && (*(u8 *)RMX_DX(0x800A4D0B, &(u8){RMX_VS_RULES()}) == 5))
    {
        s32 total_hp = *(s32 *)RMX_DX(0x8050CE6C, &(s32){rmxStaminaGetTotalHP()}) + 1;

        save_damage = rmxHP_cvtWS(((f32)save_damage / (f32)total_hp) * 300.0F);
    }
    sIFCommonPlayerDamageInterface[player].damage = save_damage;
    sIFCommonPlayerDamageInterface[player].scale = scale;
    sIFCommonPlayerDamageInterface[player].color_id = color_id;

    sIFCommonPlayerDamageInterface[player].pos_adjust_wait = pos_adjust_wait;
    sIFCommonPlayerDamageInterface[player].flash_reset_wait = flash_reset_wait;
}

