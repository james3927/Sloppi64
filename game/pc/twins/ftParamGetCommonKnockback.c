/* SRD twin of src/remix/hook-parents/ftParamGetCommonKnockback.c (written by make_twin.py).
 * source-sha256-lf: 5fd766113e068e17a4374c04fb7cfbbb0fb3fa1bd5e7082f7e6737a70b6375f3
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamGetCommonKnockback -> BSR's ftParamGetCommonKnockback through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamGetCommonKnockback (ft/ftparam.c, ovl2 vram 0x800E9D78, rom 0x065578, 584 bytes).
// Folded Remix 2.0.1 patches (the ROM diff against the base ROM is exactly these 4 words):
//   0x800E9E70  j 0x8050D04C Stamina.stamina_knockback_throw_ (src/Stamina.asm:274, 56 B up to its `mtc1` at
//               0x8050D080) over `addu t6, a0, a1`; delay slot `li at, 22` over `mtc1 t6, f10` (both re-run in the
//               fragment). damage_add = percent + recent, except in a VS match (gSCManagerSceneData.scene_curr == 22)
//               with Stamina rules (gSCManagerTransferBattleState.game_rules == 5), where it is 20. Returns to
//               0x800E9E78.
//   0x800E9F60  j 0x80513920 Rage.knockback_multiply (src/Rage.asm:110, 228 B up to its `nop` at 0x80513A00) over
//               `lui at, 0x8013`; nop over `lwc1 f0, -0xD4(at)` (2500.0F, both re-run at 0x805139F4). With the Rage
//               toggle on (Toggles.entry_rage value 1..4; value 1 only for knockback_weight == 0) the knockback is
//               scaled by 1 + ((clamp(Rage.attacker_damage_percent, 35, 150) - 35) / 115.0) * m, m = 0.10009765625,
//               0.150390625, 0.5 for values 1, 2, 3 and -0.5 for any other value (the asm's last delay-slot lui), and
//               Rage.attacker_damage_percent is cleared. Returns to 0x800E9F68 (the 2500 clamp).
//
// Register contract (read from the ROM): Stamina reads a0, a1 (the parent's percent/recent) and at = 22; writes t6 and
// f10 exactly as the displaced words. Rage reads a3 (knockback_weight) and f2 (knockback), writes f2, f0 = 2500.0F,
// t0-t3, f6, f8, f10, at; the parent reads only f0/f2 next. Both fragments are leaf code; no caller live-in.
#include <ft/fighter.h>
#include <it/item.h>
#include <sc/scene.h>
#include <ft/ftcommondata.h>
#include "rmx.h"

#define RMX_SCENE_VS_BATTLE      22     // gSCManagerSceneData.scene_curr in a VS match (Stamina.asm `li at, 22`)
#define RMX_RULES_STAMINA        5      // Stamina.STAMINA_MODE (0x800A4D0B)
#define RMX_STAMINA_DAMAGE_ADD   20

extern s32 rmxToggleRage[];             // Toggles.entry_rage (+4: value)
extern s32 rmxRageAttackerDamage;       // Rage.attacker_damage_percent

f32 rmxHP_ftParamGetCommonKnockback(s32 percent_damage, s32 recent_damage, s32 hit_damage, s32 knockback_weight, s32 knockback_scale, s32 knockback_base, f32 weight, s32 attack_handicap, s32 defend_handicap)
{
    f32 knockback;
    s32 rage;
    f32 (*handicap)[2] = dFTCommonDataHandicapTable - 1;    // handicap ids start at 1: the asm indexes [id][0] off
    f32 (*handicap_defend)[2] = (void *)&dFTCommonDataHandicapTable[-1][1];    // table - 8 and [id][1] off table - 4

    if (knockback_weight != 0)
    {
        knockback = ( ( ( ( ( ( 1 + ( 10.0F * knockback_weight * 0.05F ) ) * weight * 1.4F ) + 18.0F ) * ( knockback_scale * 0.01F ) ) + knockback_base ) * ( gSCManagerBattleState->damage_ratio * 0.01F ) * handicap[attack_handicap][0] ) * handicap_defend[defend_handicap][0];
    }
    else
    {
        f32 damage_add;
        s32 damage_sum;

        // Stamina.stamina_knockback_throw_ (0x8050D04C): the integer sum is replaced, then converted (`mtc1 t6, f10`)
        if ((gSCManagerSceneData.scene_curr == RMX_SCENE_VS_BATTLE) && (gSCManagerTransferBattleState.game_rules == RMX_RULES_STAMINA))
        {
            damage_sum = RMX_STAMINA_DAMAGE_ADD;
        }
        else damage_sum = percent_damage + recent_damage;

        damage_add = damage_sum;

        knockback = ( ( ( ( ( ( ( damage_add * 0.1F ) + ( damage_add * hit_damage * 0.05F ) ) * weight * 1.4F ) + 18.0F ) * ( knockback_scale * 0.01F ) ) + knockback_base ) * ( gSCManagerBattleState->damage_ratio * 0.01F ) * handicap[attack_handicap][0] ) * handicap_defend[defend_handicap][0];
    }
    // Rage.knockback_multiply (0x80513920)
    rage = rmxToggleRage[1];

    if ((rage != 0) && ((rage != 1) || (knockback_weight == 0)))
    {
        s32 percent = rmxRageAttackerDamage;
        f32 ratio;
        f32 mul;

        // asm: `li t2, 34; slt at, t2, t0; bnez at` (keep if 34 < percent). Written as 34 - percent >= 0 so the
        // literal 34 stays visible to the static check; equal for every percent above INT_MIN + 34 (a damage percent).
        if ((34 - percent) >= 0)
        {
            percent = 35;
        }
        if (!(percent < 151))
        {
            percent = 150;
        }
        ratio = (f32)(percent - 35) / 115.0F;

        rage = rmxToggleRage[1];

        if (rage == 1)
        {
            mul = 0.10009765625F;
        }
        else if (rage == 2)
        {
            mul = 0.150390625F;
        }
        else if (rage == 3)
        {
            mul = 0.5F;
        }
        else if (rage == 4)
        {
            mul = -0.5F;
        }
        else mul = -0.5F;

        knockback *= (ratio * mul) + 1.0F;

        rmxRageAttackerDamage = 0;
    }
    if (knockback >= 2500.0F)
    {
        knockback = 2500.0F;
    }
    if (gSCManagerBackupData.error_flags & LBBACKUP_ERROR_RANDOMKNOCKBACK)
    {
        knockback = syUtilsRandFloat() * 200.0F;
    }
    return knockback;
}
