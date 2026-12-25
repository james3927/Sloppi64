/* SRD twin of src/remix/hook-parents/ifCommonPlayerDamageSetDigitPositions.c (written by make_twin.py).
 * source-sha256-lf: 5916845843cea28ce6af0b55e3188364cd78861dadbab014c293667040f6a0d2
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ifCommonPlayerDamageSetDigitPositions -> BSR's ifCommonPlayerDamageSetDigitPositions through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ifCommonPlayerDamageSetDigitPositions (if/ifcommon.c, ovl2 vram 0x8010F3A0, rom 0x08ABA0, 32 bytes).
// Folds Remix 2.0.1 hook:
//   0x8010F3B0 j 0x80516AAC DragonKingHUD.set_vertical_position_ (76 B) + delay li t7, 210 @ 0x8010F3B4
#include <if/interface.h>
#include <sc/scene.h>
#include "rmx.h"

extern s16 RMX_XN(dIFCommonPlayerDamagePositionOffsetsX)[];
RMX_DK_HUD_DECL();

void rmxHP_ifCommonPlayerDamageSetDigitPositions(void)
{
    u32 dk;
    s32 y = 210;

    gIFCommonPlayerInterface.player_pos_x = dIFCommonPlayerDamagePositionOffsetsX;

    dk = RMX_DK_HUD_VALUE();
    if (dk != 2)
    {
        if (dk == 1 || gSCManagerBattleState->gkind == 0x35 || gSCManagerBattleState->gkind == 0xAD)
        {
            y = 0x26;
        }
    }
    gIFCommonPlayerInterface.player_pos_y = y;
}
