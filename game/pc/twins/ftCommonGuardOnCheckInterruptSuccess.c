/* SRD twin of src/remix/hook-parents/ftCommonGuardOnCheckInterruptSuccess.c (written by make_twin.py).
 * source-sha256-lf: 7e478f2b4d707e82458cdbee9588902a8faf4ed991aab8b12aed6450a79d9037
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonGuardOnCheckInterruptSuccess -> BSR's ftCommonGuardOnCheckInterruptSuccess through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonGuardOnCheckInterruptSuccess (vanilla 0x80148CBC, ovl3, ROM 0x0C36FC, 80 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftcommon/ftcommonguard1.c, with the Remix 2.0.1 hook folded in:
//
//   0x80148CE0  Stamina.stamina_shield_prevent (src/Stamina.asm:686), fragment 0x8050D540, 160 bytes.
//               Replaces `beqzl t9, 0x80148CFC; move v0, zero` with `j fragment; nop`. When on the VS battle
//               screen (Global.current_screen == 0x16), Stamina.VS_MODE == 5 (STAMINA_MODE), and the fighter's
//               stock_count (gSCManagerBattleState->players[fp->player].stock_count) == -1 (already KO'd),
//               zeroes t9 so the guard check fails and returns FALSE; otherwise proceeds with the vanilla
//               `fp->shield_health != 0` check.
//
// Registers the fragment reads: v0 = fp (0x0D = player port), t9 = fp->shield_health. Both are set by this
// parent before the site (no external live-ins). Remix `j`/`jal` into [0x80148CBC, 0x80148D0C): only the
// fragment's own returns (0x8050D5C4 -> 0x80148CE8, 0x8050D5D8 -> 0x80148CFC).
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

#define RMX_SCREEN_VS_BATTLE 0x16
#define RMX_STAMINA_MODE     5

// 0x80148CBC
sb32 rmxHP_ftCommonGuardOnCheckInterruptSuccess(GObj *fighter_gobj, s32 slide_tics)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 shield_health;

    if (fp->input.pl.button_hold & fp->input.button_mask_z)
    {
        shield_health = fp->shield_health;

        if ((gSCManagerSceneData.scene_curr == RMX_SCREEN_VS_BATTLE) &&
            (gSCManagerTransferBattleState.game_rules == RMX_STAMINA_MODE) &&
            (gSCManagerBattleState->players[fp->player].stock_count == -1))
        {
            shield_health = 0;
        }
        if (shield_health != 0)
        {
            ftCommonGuardOnSetStatus(fighter_gobj, slide_tics);

            return TRUE;
        }
    }
    return FALSE;
}
