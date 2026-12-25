/* SRD twin of src/remix/hook-parents/ifCommonPlayerDamageStartBreakAnim.c (written by make_twin.py).
 * source-sha256-lf: 8e528aac16ce70c934008569971f898664c368f7816ebff0e66927377bffa3c7
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ifCommonPlayerDamageStartBreakAnim -> BSR's ifCommonPlayerDamageStartBreakAnim through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ifCommonPlayerDamageStartBreakAnim (vanilla 0x8010F76C, ovl2, ROM 0x08AF6C, 212 bytes).
// Folded Remix 2.0.1 patch:
//   0x8010F7B4  DragonKingHUD.disable_ko_falling_damage_animation_ (src/DragonKingHUD.asm:434, fragment 0x80516DA4, 72 B):
//               sets KO falling digit Y velocity to 256.0F (0x43800000) instead of -10.0F when Dragon King HUD is active.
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

extern IFPlayerDamage sIFCommonPlayerDamageInterface[GMCOMMON_PLAYERS_MAX];

void rmxHP_ifCommonPlayerDamageStartBreakAnim(FTStruct *fp)
{
    s32 player = fp->player;
    s32 i;
    f32 vel_y;
    u32 dk_toggle;
    IFPlayerDamage *dmg = &((IFPlayerDamage *)RMX_VS(0x80131598, sIFCommonPlayerDamageInterface))[player];

    vel_y = -10.0F;
    dk_toggle = *(u32 *)RMX_RA(0x80466FF4);

    if (dk_toggle != 2)
    {
        if ((dk_toggle == 1) || (gSCManagerBattleState->gkind == 0x35) || (gSCManagerBattleState->gkind == 0xAD))
        {
            vel_y = 256.0F;
        }
    }

    for (i = 0; i < dmg->char_display_count; i++)
    {
        dmg->chars[i].vel.x = (syUtilsRandFloat() * 2) + (-1.0F);
        dmg->chars[i].vel.y = vel_y;

        dmg->chars[i].is_lock_movement = FALSE;
    }
    dmg->break_anim_frame = 0;
    dmg->is_update_anim = TRUE;
}
