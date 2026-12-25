/* SRD twin of pc/callee/rmxDragonKingHideScore.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 74da8f0416d5bcb30c2979af2ab9ecbce56602f83928514af942d16ed41036e5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DragonKingHUD.hide_score_sprite_ (0x80516D58), rmxHP_ifCommonPlayerScoreMakeEffect from src/remix/hook-parents/ifCommonPlayerScoreMakeEffect.c.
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
#endif
#include "rmx.h"

#ifdef PORT
/* The native score-effect caller performs the early return. Its
 * other HUD callers use the same predicate and stage IDs. */
sb32 rmxDragonKingHideScore(void)
{
    u32 dk_toggle;
#else
extern s32 dIFCommonPlayerScorePositionOffsetsX[];
extern IFPlayerCommon gIFCommonPlayerInterface;

void rmxHP_ifCommonPlayerScoreMakeEffect(FTStruct *fp, s32 score)
{
    Vec3f pos;
    u32 dk_toggle;

    if ((*(u32 *)0x80461F80 != 0) && ((s8)gSCManagerSceneData.scene_curr == 0x16))
    {
        *(u32 *)((u8 *)(((void **)0x804E5608)[fp->player]) + 0x1C) = 0;
    }

    pos.x = ((gIFCommonPlayerInterface.player_pos_x[fp->player] + dIFCommonPlayerScorePositionOffsetsX[fp->player]) << 2);
    pos.y = ((gIFCommonPlayerInterface.player_pos_y + 13) << 2);
    pos.z = 0.0F;
#endif
#ifdef PORT
    dk_toggle = gmRemixToggle(dragon_king_hud);
#else
    dk_toggle = *(u32 *)RMX_RA(0x80466FF4);
#endif
    if (dk_toggle != 2)
    {
        if ((dk_toggle == 1) || (gSCManagerBattleState->gkind == 0x35) || (gSCManagerBattleState->gkind == 0xAD))
        {
#ifdef PORT
            return TRUE;
#else
            return;
#endif
        }
    }

#ifdef PORT
    return FALSE;
#else
    efManagerBattleScoreMakeEffect(&pos, score);
#endif
}
