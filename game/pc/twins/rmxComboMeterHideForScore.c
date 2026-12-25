/* SRD twin of pc/callee/rmxComboMeterHideForScore.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 70891c04a7330d93c8187f26a859693cd87e1a364a7d92a719f3607ce4044a4c
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ComboMeter.hide_for_score_sprite_ (0x804E6274), rmxHP_ifCommonPlayerScoreMakeEffect from src/remix/hook-parents/ifCommonPlayerScoreMakeEffect.c.
#include <if/interface.h>
#include <ef/effect.h>
#include <ft/fighter.h>
#include <it/item.h>
#include <gr/ground.h>
#include <sc/scene.h>
#include <sys/video.h>
#include <sys/rdp.h>
#include <reloc_data.h>

#ifdef PORT
#include <gm/gmremixtoggle.h>
#include <if/ifremixcombometer.h>
#endif
#include "rmx.h"

#ifdef PORT
extern IFRemixComboMeter *srdBsrScoreMeter(s32 port);
#define SCORE_COMBO_ENABLED gmRemixToggle(combo_meter)
#define SCORE_FRAME_BUFFER meter->frame_buffer

/* Use the actual slot, including the 1v1 meter swap. The score sprite
 * and Dragon King HUD decision stay in the native caller. */
void rmxComboMeterHideForScore(s32 port)
{
    IFRemixComboMeter *meter = srdBsrScoreMeter(port);
#else
#define SCORE_COMBO_ENABLED (*(u32 *)0x80461F80)
#define SCORE_FRAME_BUFFER (*(u32 *)((u8 *)(((void **)0x804E5608)[fp->player]) + 0x1C))

extern s32 dIFCommonPlayerScorePositionOffsetsX[];
extern IFPlayerCommon gIFCommonPlayerInterface;

void rmxHP_ifCommonPlayerScoreMakeEffect(FTStruct *fp, s32 score)
{
    Vec3f pos;
    u32 dk_toggle;

#endif
    if ((SCORE_COMBO_ENABLED != 0) && ((s8)gSCManagerSceneData.scene_curr == 0x16))
    {
#ifdef PORT
        if (meter == NULL)
        {
            return;
        }
#endif
        SCORE_FRAME_BUFFER = 0;
    }
#ifndef PORT
    pos.x = ((gIFCommonPlayerInterface.player_pos_x[fp->player] + dIFCommonPlayerScorePositionOffsetsX[fp->player]) << 2);
    pos.y = ((gIFCommonPlayerInterface.player_pos_y + 13) << 2);
    pos.z = 0.0F;

    dk_toggle = *(u32 *)RMX_RA(0x80466FF4);
    if (dk_toggle != 2)
    {
        if ((dk_toggle == 1) || (gSCManagerBattleState->gkind == 0x35) || (gSCManagerBattleState->gkind == 0xAD))
        {
            return;
        }
    }

    efManagerBattleScoreMakeEffect(&pos, score);
#endif
}
