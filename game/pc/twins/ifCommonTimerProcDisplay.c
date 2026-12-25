/* SRD twin of src/remix/hook-parents/ifCommonTimerProcDisplay.c (written by make_twin.py).
 * source-sha256-lf: c399118ef5df71e93779645f652edb994e186641cb604a39733a9e9c0a1cedb9
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ifCommonTimerProcDisplay -> BSR's ifCommonTimerProcDisplay through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ifCommonTimerProcDisplay (if/ifcommon.c, ovl2 vram 0x80112C18, rom 0x08E418, 676 bytes).
// Folds the four Remix 2.0.1 hook sites (two fragments per arm; 10 ROM words differ):
//   time up (0:00) arm:
//   0x80112C68 jal 0x8050CCF8 InputDisplay.adjust_timer_position_._digits (36 B; src/InputDisplay.asm:946)
//   0x80112C78 jal 0x80516C7C DragonKingHUD.adjust_timer_position_._digits_timeout (76 B; src/DragonKingHUD.asm:286)
//   running arm:
//   0x80112D4C jal 0x8050CCF8 InputDisplay.adjust_timer_position_._digits (the same fragment; src/InputDisplay.asm:940)
//   0x80112D54 jal 0x80516C30 DragonKingHUD.adjust_timer_position_._digits (76 B; src/DragonKingHUD.asm:280)
//   The vanilla digit Y of 30.0F (f2) becomes 52.0F when the port 4 input display state is 1, then 212.0F when the
//   Dragon King HUD toggle is 1, or is not 2 and the stage is 0x35 or 0xAD. A toggle of 2 leaves f2 alone.
//
// Register contract (read from the ROM, 0x80112C18..0x80112EB8 and the three fragments):
//   Each fragment is a leaf entered by jal with `lui at, <Y>` in the delay slot and returns with jr ra. ra is free:
//   the parent saved it at 0x14(sp) on entry and reloads it at 0x80112EAC.
//   InputDisplay._digits writes a2, at, f2 (mtc1 at, f2 is the displaced vanilla word). a2 is dead in the time-up arm and
//   is set again (lui a2 / addiu a2) after the second fragment in the running arm.
//   DragonKingHUD._digits_timeout writes t9, t5, f2, and runs the displaced `addiu t3, t3, -0x11AC; addiu t6, t7, 0x3C`.
//   t5 was last read at 0x80112C70 (addu t7, t5, t6) and is set again at 0x80112C80; t9 is set again at 0x80112C84.
//   DragonKingHUD._digits writes t7, t6, f2, and runs the displaced `lui at, 0x3F00; lui a2, 0x8013`. t6/t7 are next
//   written at 0x80112DCC/0x80112DD0 before any read.
//   No fragment reads a register that the parent did not set; there is no caller live-in.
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

extern s32 dIFCommonTimerDigitsSpritePositionsX[];
extern intptr_t dIFCommonTimerDigitSpriteOffsets[];
extern u16 dIFCommonTimerDigitsUnitLengths[];
extern u8 sIFCommonTimerDigitsInterface[4];
extern u32 sIFCommonTimerLimit;

extern s32 rmxInputDisplayStateTable[];                            // InputDisplay.state_table (one word per port)
extern u32 rmxToggleDragonKingHud;                                 // Toggles entry_dragon_king_hud current value

#define RMX_GRKIND_DRAGONKING      0x35                            // Stages.id.DRAGONKING
#define RMX_GRKIND_DRAGONKING_REMIX 0xAD                           // Stages.id.DRAGONKING_REMIX

void rmxHP_ifCommonTimerProcDisplay(GObj *interface_gobj)
{
    s32 digit;
    s32 i;
    s32 time;
    SObj *sobj;
    f32 timer_y;
    u32 dk_toggle;

    sobj = SObjGetStruct(interface_gobj);

    if (gSCManagerBattleState->time_remain == 0)
    {
        sobj = sobj->next->next->next;

        // InputDisplay.adjust_timer_position_._digits (0x8050CCF8): state_table[3] == 1 -> 52.0F
        timer_y = 30.0F;

        if (rmxInputDisplayStateTable[3] == 1)
        {
            timer_y = 52.0F;
        }
        // DragonKingHUD.adjust_timer_position_._digits_timeout (0x80516C7C)
        dk_toggle = rmxToggleDragonKingHud;

        if (dk_toggle != 2)
        {
            if ((dk_toggle == 1) || (gSCManagerBattleState->gkind == RMX_GRKIND_DRAGONKING) || (gSCManagerBattleState->gkind == RMX_GRKIND_DRAGONKING_REMIX))
            {
                timer_y = 212.0F;
            }
        }
        sobj->sprite = *lbRelocGetFileData(Sprite*, gGMCommonFiles[3], dIFCommonTimerDigitSpriteOffsets[0]);

        sobj->pos.x = (s32)(dIFCommonTimerDigitsSpritePositionsX[3] - (sobj->sprite.width * 0.5F));
        sobj->pos.y = (s32)(timer_y - (sobj->sprite.height * 0.5F));
    }
    else
    {
        if (gSCManagerBattleState->time_remain == sIFCommonTimerLimit)
        {
            time = gSCManagerBattleState->time_remain;
        }
        else time = gSCManagerBattleState->time_remain + 59;

        // InputDisplay.adjust_timer_position_._digits (0x8050CCF8)
        timer_y = 30.0F;

        if (rmxInputDisplayStateTable[3] == 1)
        {
            timer_y = 52.0F;
        }
        // DragonKingHUD.adjust_timer_position_._digits (0x80516C30)
        dk_toggle = rmxToggleDragonKingHud;

        if (dk_toggle != 2)
        {
            if ((dk_toggle == 1) || (gSCManagerBattleState->gkind == RMX_GRKIND_DRAGONKING) || (gSCManagerBattleState->gkind == RMX_GRKIND_DRAGONKING_REMIX))
            {
                timer_y = 212.0F;
            }
        }
        for (i = 0; i < ARRAY_COUNT(sIFCommonTimerDigitsInterface); i++, sobj = sobj->next)
        {
            digit = time / dIFCommonTimerDigitsUnitLengths[i];

            time -= (digit * dIFCommonTimerDigitsUnitLengths[i]);

            if (sIFCommonTimerDigitsInterface[i] != digit)
            {
                sobj->sprite = *lbRelocGetFileData(Sprite*, gGMCommonFiles[3], dIFCommonTimerDigitSpriteOffsets[digit]);

                sobj->pos.x = (s32)(dIFCommonTimerDigitsSpritePositionsX[i] - (sobj->sprite.width * 0.5F));
                sobj->pos.y = (s32)(timer_y - (sobj->sprite.height * 0.5F));

                sIFCommonTimerDigitsInterface[i] = digit;
            }
        }
    }
    lbCommonDrawSObjAttr(interface_gobj);
}
