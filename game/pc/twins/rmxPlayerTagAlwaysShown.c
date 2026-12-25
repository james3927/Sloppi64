/* SRD twin of src/remix/hook-parents/ifCommonPlayerTagProcDisplay.c (player_tag_layout.py).
 * source-sha256-lf: 6fdd96bb138c5122a75f83f0783f1359a8abd4b2eb8af943f6859fecb7ff662b
 * PC uses only rmxPlayerTagAlwaysShown. */
#ifdef PORT
#include <stdint.h>
#include <gm/gmremixpanel.h>
#include "rmx.h"

#define RMX_TAG_VALUE(player) rmxPlayerTagEnableForPort(REMIX_PANEL_PLAYER_TAG, (player))

sb32 rmxPlayerTagAlwaysShown(s32 player)
{
    return
#else
#define RMX_TAG_VALUE(player) rmxPlayerTagEnableForPort[player]
// Hook parent: ifCommonPlayerTagProcDisplay (vanilla 0x80111A3C, ovl2, ROM 0x08D23C, 424 bytes).
// Renders the player indicator tag (P1..P4 / custom PlayerTag) above a fighter.
//
// Vanilla body from ssb-decomp-re src/if/ifcommon.c, with all 4 Remix 2.0.1 patches folded in:
//   0x80111A8C  PlayerTag.always_display_custom_tag_ (0x8050F00C, 40 B, jal; delay slot moved lw 0x174(v1)):
//               forces display when PlayerTag.enable_for_port[player] != 0.
//   0x80111B04  Size.adjust_player_label_ (0x80504FE8, 36 B, jal; delay slot moved lwc1 0x98(t1)):
//               scales fp->attr->camera_zoom_base by Size.multiplier_table[fp->player].
//   0x80111B3C  CharEnvColor.update_player_indicator_alpha_ (0x80509014, 76 B, jal; delay slot moved lw 0x74(a0)):
//               sets indicator SObj alpha (+0x2B) to 0xFF, or byte 3 of CharEnvColor.override_table[player]
//               (if nonzero), else byte 3 of CharEnvColor.moveset_table[player] (if nonzero).
//   0x80111BCC  PlayerTag.position_custom_tag_ (0x8050EFC0, 76 B, j replacing jal lbCommonDrawSObjAttr):
//               propagates base SObj pos.x (+0x58), pos.y (+0x5C), and alpha (+0x2B) across the
//               sobj->next (+0x08) custom-tag chain using per-SObj relative offsets at +0x48/+0x4C,
//               then calls lbCommonDrawSObjAttr(interface_gobj).
#include <ft/fighter.h>
#include <if/interface.h>
#include <sc/scene.h>

extern void func_ovl2_800EB924(CObj *cobj, Mtx44f mtx, Vec3f *pos, f32 *x, f32 *y);
extern sb32 gmCameraCheckTargetInBounds(f32 x, f32 y);
extern void lbCommonDrawSObjAttr(GObj *gobj);

extern u32 rmxPlayerTagEnableForPort[];      // PlayerTag.enable_for_port
extern f32 rmxSizeMultiplierTable[];         // Size.multiplier_table
extern u32 rmxCharEnvColorOverrideTable[];   // CharEnvColor.override_table
extern u32 rmxCharEnvColorMovesetTable[];    // CharEnvColor.moveset_table

// 0x80111A3C
void rmxHP_ifCommonPlayerTagProcDisplay(GObj *interface_gobj)
{
    s32 player = ifGetPlayer(interface_gobj);
    FTStruct *fp;
    f32 x;
    f32 y;
    Vec3f pos;

    fp = ftGetStruct(gSCManagerBattleState->players[player].fighter_gobj);

    if (!(fp->is_playertag_bossend) && !(fp->is_playertag_hide))
    {
        if (
#endif
        (RMX_TAG_VALUE(player) != 0)
#ifdef PORT
;
}
#else
 || (fp->playertag_wait == 1) || (CObjGetStruct(gGMCameraGObj)->vec.eye.z > 6000.0F))
        {
            pos = fp->joints[nFTPartsJointTopN]->translate.vec.f;

            pos.y += fp->attr->camera_zoom_base * rmxSizeMultiplierTable[fp->player];

            func_ovl2_800EB924(CObjGetStruct(gGMCameraGObj), gGMCameraMatrix, &pos, &x, &y);

            if (gmCameraCheckTargetInBounds(x, y) != FALSE)
            {
                SObj *sobj = SObjGetStruct(interface_gobj);
                SObj *cur;
                u32 *env_entry = &rmxCharEnvColorOverrideTable[player];
                u8 alpha = 0xFF;

                if (*env_entry != 0)
                {
                    alpha = ((u8 *)env_entry)[3];
                }
                else
                {
                    env_entry = &rmxCharEnvColorMovesetTable[player];
                    if (*env_entry != 0)
                    {
                        alpha = ((u8 *)env_entry)[3];
                    }
                }
                *(u8 *)((u8 *)sobj + 0x2B) = alpha;

                sobj->pos.x = (s32) ((gGMCameraStruct.viewport_center_x + x) - (sobj->sprite.width * 0.5F));
                sobj->pos.y = (s32) ((gGMCameraStruct.viewport_center_y - y) - sobj->sprite.height);

                cur = sobj->next;
                while (cur != NULL)
                {
                    cur->pos.x = sobj->pos.x + *(f32 *)((u8 *)cur + 0x48);
                    cur->pos.y = sobj->pos.y + *(f32 *)((u8 *)cur + 0x4C);
                    *(u8 *)((u8 *)cur + 0x2B) = *(u8 *)((u8 *)sobj + 0x2B);
                    cur = cur->next;
                }

                lbCommonDrawSObjAttr(interface_gobj);
            }
        }
    }
}
#endif
