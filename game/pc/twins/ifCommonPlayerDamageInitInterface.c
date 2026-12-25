/* SRD twin of src/remix/hook-parents/ifCommonPlayerDamageInitInterface.c (written by make_twin.py).
 * source-sha256-lf: 92ffcf065aee1eb07cebb46e4f0d2a8eb6b233b497c7cf81899fb9870b3f56c2
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ifCommonPlayerDamageInitInterface -> BSR's ifCommonPlayerDamageInitInterface through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ifCommonPlayerDamageInitInterface (vanilla 0x8010F3C0, ovl2, ROM 0x08ABC0, 940 bytes).
// Folded Remix 2.0.1 patch:
//   0x8010F50C  DragonKingHUD.hide_series_logo_ (src/DragonKingHUD.asm:368, fragment 0x80516D10, 72 B):
//               zeroes sobj->sprite.width after computing pos.x when Dragon King HUD is active.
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

extern s32 dIFCommonPlayerDamageEmblemOffsetsX[];
extern s32 dIFCommonPlayerDamageEmblemOffsetsY[];
extern f32 dIFCommonPlayerDamageEmblemScales[];
extern IFPlayerCommon gIFCommonPlayerInterface;
extern IFPlayerDamage sIFCommonPlayerDamageInterface[GMCOMMON_PLAYERS_MAX];
extern void ifCommonPlayerDamageProcUpdate(GObj *interface_gobj);
extern void ifCommonPlayerDamageProcDisplay(GObj *interface_gobj);
extern void ifCommonPlayerDamageSetDigitAttr(void);

void rmxHP_ifCommonPlayerDamageInitInterface(void)
{
    FTStruct *fp;
    FTSprites *ft_sprites;
    GObj *interface_gobj;
    SObj *sobj;
    s32 player;
    s32 emblem;

    ifCommonPlayerDamageSetDigitAttr();

    for (player = 0; player < ARRAY_COUNT(sIFCommonPlayerDamageInterface); player++)
    {
        if (gSCManagerBattleState->players[player].pkind == nFTPlayerKindNot)
        {
            sIFCommonPlayerDamageInterface[player].interface_gobj = NULL;
        }
        else
        {
            interface_gobj = gcMakeGObjSPAfter(nGCCommonKindInterface, NULL, nGCCommonLinkIDInterface, GOBJ_PRIORITY_DEFAULT);

            sIFCommonPlayerDamageInterface[player].interface_gobj = interface_gobj;

            gcAddGObjDisplay(interface_gobj, ifCommonPlayerDamageProcDisplay, 23, GOBJ_PRIORITY_DEFAULT, ~0);

            fp = ftGetStruct(gSCManagerBattleState->players[player].fighter_gobj);

            ft_sprites = RMX_RT(FTSprites *, fp->attr->sprites);

            if ((ft_sprites != NULL) && (RMX_RT(Sprite *, ft_sprites->emblem) != NULL))
            {
                u32 dk_toggle;
                s16 width;

                sobj = lbCommonMakeSObjForGObj(interface_gobj, RMX_RT(Sprite *, ft_sprites->emblem));
                width = sobj->sprite.width;

                dk_toggle = *(u32 *)RMX_RA(0x80466FF4);
                if (dk_toggle != 2)
                {
                    if ((dk_toggle == 1) || (gSCManagerBattleState->gkind == 0x35) || (gSCManagerBattleState->gkind == 0xAD))
                    {
                        sobj->sprite.width = 0;
                    }
                }

                sobj->pos.x = (s32)
                (
                    (gIFCommonPlayerInterface.player_pos_x[player] -
                    (width * dIFCommonPlayerDamageEmblemScales[player] * 0.5F)) + dIFCommonPlayerDamageEmblemOffsetsX[player]
                );
                sobj->pos.y = (s32)
                (
                    (gIFCommonPlayerInterface.player_pos_y         -
                    (sobj->sprite.height * dIFCommonPlayerDamageEmblemScales[player] * 0.5F)) + dIFCommonPlayerDamageEmblemOffsetsY[player]
                );

                sobj->sprite.scalex = sobj->sprite.scaley = dIFCommonPlayerDamageEmblemScales[player];

                emblem = gSCManagerBattleState->players[player].color;

                sobj->sprite.red = gMPCollisionGroundData->emblem_colors[emblem].r;
                sobj->sprite.green = gMPCollisionGroundData->emblem_colors[emblem].g;
                sobj->sprite.blue = gMPCollisionGroundData->emblem_colors[emblem].b;

                sobj->sprite.attr = SP_TEXSHUF | SP_TRANSPARENT;
            }
            else
            {
                gcAddSObjForGObj(interface_gobj, NULL)->sprite.attr = SP_HIDDEN;
            }
            lbCommonMakeSObjForGObj(interface_gobj, lbRelocGetFileData(Sprite*, gGMCommonFiles[2], RMX_LL(llIFCommonPlayerDamageDigit0Sprite)))->user_data.p = &sIFCommonPlayerDamageInterface[player].chars[0];
            lbCommonMakeSObjForGObj(interface_gobj, lbRelocGetFileData(Sprite*, gGMCommonFiles[2], RMX_LL(llIFCommonPlayerDamageDigit0Sprite)))->user_data.p = &sIFCommonPlayerDamageInterface[player].chars[1];
            lbCommonMakeSObjForGObj(interface_gobj, lbRelocGetFileData(Sprite*, gGMCommonFiles[2], RMX_LL(llIFCommonPlayerDamageDigit0Sprite)))->user_data.p = &sIFCommonPlayerDamageInterface[player].chars[2];
            lbCommonMakeSObjForGObj(interface_gobj, lbRelocGetFileData(Sprite*, gGMCommonFiles[2], RMX_LL(llIFCommonPlayerDamageDigit0Sprite)))->user_data.p = &sIFCommonPlayerDamageInterface[player].chars[3];

            sIFCommonPlayerDamageInterface[player].damage = gSCManagerBattleState->players[player].stock_damage_all;
            sIFCommonPlayerDamageInterface[player].pos_adjust_wait = 0;
            sIFCommonPlayerDamageInterface[player].flash_reset_wait = 0;
            sIFCommonPlayerDamageInterface[player].scale = 1.04F;
            sIFCommonPlayerDamageInterface[player].is_update_anim = FALSE;
            sIFCommonPlayerDamageInterface[player].dead_stopupdate_wait = 180;
            sIFCommonPlayerDamageInterface[player].is_show_interface = FALSE;

            ifSetPlayer(interface_gobj, player);

            ifCommonPlayerDamageProcUpdate(interface_gobj);
            gcAddGObjProcess(interface_gobj, ifCommonPlayerDamageProcUpdate, nGCProcessKindFunc, 0);
        }
    }
}
