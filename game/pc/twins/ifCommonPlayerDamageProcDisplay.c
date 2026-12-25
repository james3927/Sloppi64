/* SRD twin of src/remix/hook-parents/ifCommonPlayerDamageProcDisplay.c (written by make_twin.py).
 * source-sha256-lf: f98da7d51d73ee9e90c57d7e0a50aad74116e3ba77ccb7fe77478c9bd3ec9cc0
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ifCommonPlayerDamageProcDisplay -> BSR's ifCommonPlayerDamageProcDisplay through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ifCommonPlayerDamageProcDisplay (0x8010EEFC). Folds DragonKingHUD.set_damage_number_offsets_ (jal
// 0x8010F0D0) and DragonKingHUD.set_damage_color_ (jal 0x8010F184).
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

extern u8 dIFCommonPlayerDamageDigitColorsR[];
extern u8 dIFCommonPlayerDamageDigitColorsG[];
extern u8 dIFCommonPlayerDamageDigitColorsB[];
extern intptr_t dIFCommonPlayerDamageDigitSpriteOffsets[];
extern IFPlayerDamage sIFCommonPlayerDamageInterface[];

extern u32 rmxToggleDragonKingHud;            // 0x80466FF4, the toggle value
extern intptr_t rmxDragonKingNumbers[];       // DragonKingHUD.dragon_king_numbers
extern u8 rmxDragonKingColorTeam[];           // DragonKingHUD.set_damage_color_.table_team
extern u8 rmxDragonKingColorFfa[];            // DragonKingHUD.set_damage_color_.table_ffa
extern u8 *rmxCharacterPortToStruct(s32);     // Character.port_to_struct_

// 0x8010EEFC
void rmxHP_ifCommonPlayerDamageProcDisplay(GObj *interface_gobj)
{
    f32 pos_x;
    f32 scale;
    f32 pos_y;
    f32 damage_scale;
    s32 player;
    s32 color_id;
    u8 color_r;
    u8 color_g;
    u8 color_b;
    SObj *sobj, *sub_sobj;
    IFDCharacter *ifchar;
    intptr_t *digit_offsets;
    u32 toggle;
    s32 port;
    u8 *player_data;
    u8 *color;

    sobj = SObjGetStruct(interface_gobj);

    lbCommonPrepSObjAttr(gSYTaskmanDLHeads, sobj);
    lbCommonPrepSObjDraw(gSYTaskmanDLHeads, sobj);

    lbCommonSetExternSpriteParams(&sobj->sprite);

    player = ifGetPlayer(interface_gobj);

    if
    (
        (sIFCommonPlayerDamageInterface[player].is_show_interface != FALSE) &&
        (
            (gSCManagerBattleState->players[player].stock_count >= 0)       ||
            (sIFCommonPlayerDamageInterface[player].dead_stopupdate_wait != 0)
        )
    )
    {
        color_id = sIFCommonPlayerDamageInterface[player].color_id;
        scale = sIFCommonPlayerDamageInterface[player].scale;

        if (color_id == GMCOMMON_PLAYERS_MAX)
        {
            color_r = dIFCommonPlayerDamageDigitColorsR[color_id];
            color_g = dIFCommonPlayerDamageDigitColorsG[color_id];
            color_b = dIFCommonPlayerDamageDigitColorsB[color_id];
        }
        else
        {
            damage_scale = 1.0F - (sIFCommonPlayerDamageInterface[player].damage / 300.0F);

            if (damage_scale < 0.0F)
            {
                damage_scale = 0.0F;
            }
            color_r = (s32) ((dIFCommonPlayerDamageDigitColorsR[color_id] - 0x64) * damage_scale) + 0x64;
            color_g = (s32) ((dIFCommonPlayerDamageDigitColorsG[color_id] - 0x14) * damage_scale) + 0x14;
            color_b = (s32) ((dIFCommonPlayerDamageDigitColorsB[color_id] - 0x14) * damage_scale) + 0x14;
        }
        // DragonKingHUD.set_damage_number_offsets_
        digit_offsets = (void*)dIFCommonPlayerDamageDigitSpriteOffsets;
        toggle = rmxToggleDragonKingHud;

        if ((toggle != 2) && ((toggle == 1) || (gSCManagerBattleState->gkind == 0x35) || (gSCManagerBattleState->gkind == 0xAD)))
        {
            digit_offsets = (void*)rmxDragonKingNumbers;
        }
        sobj = sobj->next;
        ifchar = sobj->user_data.p;

        sobj->sprite = *lbRelocGetFileData(Sprite*, ((void * volatile *)gGMCommonFiles)[2], digit_offsets[ifchar->image_id]);

        sobj->pos.x = (ifchar->pos.x - (sobj->sprite.width * 0.5F * scale));
        pos_y = (ifchar->pos.y - (sobj->sprite.height * 0.5F * scale));

        sobj->sprite.scalex = scale;
        sobj->sprite.scaley = scale;

        // DragonKingHUD.set_damage_color_: replaces the stores of red and green (and sets blue)
        toggle = rmxToggleDragonKingHud;

        if ((toggle != 2) && ((toggle == 1) || (gSCManagerBattleState->gkind == 0x35) || (gSCManagerBattleState->gkind == 0xAD)))
        {
            port = ifGetPlayer(sobj->parent_gobj);
            player_data = rmxCharacterPortToStruct(port);

            if ((RMX_AT(gSCManagerBattleState, 2, is_team_battle) == (u8*)RMX_DX(0x800A4D0A, &gSCManagerTransferBattleState.is_team_battle)) && (*(u8*)RMX_DX(0x800A4D0A, &gSCManagerTransferBattleState.is_team_battle) != 0))
            {
                color = &rmxDragonKingColorTeam[RMX_HUD_BYTE(player_data, 0xC, team, 0, port) * 4];
                color_r = color[0], color_g = color[1], color_b = color[2];
            }
            else if (RMX_HUD_BYTE(player_data, 0x23, pkind, 0, port) != 0)
            {
                color_r = color_g = color_b = 0xFF;
            }
            else
            {
                color = &rmxDragonKingColorFfa[port * 4];
                color_r = color[0], color_g = color[1], color_b = color[2];
            }
        }
        sobj->sprite.red = color_r;
        sobj->sprite.green = color_g;
        sobj->sprite.blue = color_b;

        sobj->pos.y = pos_y;

        lbCommonPrepSObjAttr(gSYTaskmanDLHeads, sobj);

        if (color_id == GMCOMMON_PLAYERS_MAX)
        {
            gDPSetCombineLERP(gSYTaskmanDLHeads[0]++, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0);
        }
        lbCommonPrepSObjDraw(gSYTaskmanDLHeads, sobj);

        sobj = sobj->next;

        while (sobj != NULL)
        {
            if (!(sobj->sprite.attr & SP_HIDDEN))
            {
                ifchar = sobj->user_data.p;

                sobj->sprite = *lbRelocGetFileData(Sprite*, ((void * volatile *)gGMCommonFiles)[2], digit_offsets[ifchar->image_id]);

                pos_x = ifchar->pos.x - (sobj->sprite.width * 0.5F * scale);
                pos_y = ifchar->pos.y - (sobj->sprite.height * 0.5F * scale);

                if ((scale == 1.0F) && (sIFCommonPlayerDamageInterface[player].is_update_anim == FALSE))
                {
                    sobj->pos.x = (s32)pos_x;
                    sobj->pos.y = (s32)pos_y;
                }
                else
                {
                    sobj->pos.x = pos_x;
                    sobj->pos.y = pos_y;
                }
                sobj->sprite.scalex = sobj->sprite.scaley = scale;

                lbCommonPrepSObjDraw(gSYTaskmanDLHeads, sobj);
            }
            sobj = sobj->next;
        }
        lbCommonClearExternSpriteParams();
    }
}
