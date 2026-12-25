/* SRD twin of src/remix/hook-parents/ftParamUpdateDamage.c (written by make_twin.py).
 * source-sha256-lf: e1fc3f7d838b4c4555cb2b631e7a29fbf94ffd4e449af9d6178aca2a9c7a55a3
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamUpdateDamage -> BSR's ftParamUpdateDamage through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamUpdateDamage (vanilla 0x800EA248, ovl2, ROM 0x065A48, 396 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftparam.c (adds damage to a fighter's percent, updates the battle
// state's damage totals, caps at 999, then may make a held item drop), with every Remix 2.0.1 patch inside it folded
// in. ROM diff base vs Remix over the parent: exactly these words, all `j` hooks, no inline patches.
//
//   0x800EA248  MarthDSP.detection_patch_ (Marth/MarthSpecial.asm:1154) j 0x8055D3BC, 80 bytes; at the entry,
//               replaces the prologue: Marth (fkind 0x3A) in DSP_Ground (0xEF) or DSP_Air (0xF1) with temp
//               variable 1 (fp+0x17C) set takes no damage (a1 = 0) and gets hit detection fp+0xB18 = 1
//   0x800EA268  Item.CloakingDevice.prevent_damage_when_cloaked_ (items/CloakingDevice.asm:223) j 0x80445E64, 40 bytes:
//               a cloaked port (cloaked_players[port] != 0) keeps its percent (t7 = t6) and the move damage is 0
//   0x800EA270  Stamina.stamina_main_ (Stamina.asm:434) j 0x8050D294, 224 bytes: in a VS stamina match, a fighter with
//               stocks left whose new percent (t7, before the 999 cap) is above TOTAL_HP is KO'd (jal stamina_ko_)
//   0x800EA2B4  Stamina.stamina_percent_prevent (Stamina.asm:1222) j 0x8050D9DC, 192 bytes: in a VS stamina match, a
//               defeated fighter (stock_count == -1) no longer writes stock_damage_all; the first time it does
//               (percent_port[port] == 0) the flag is set and stock_damage_all = TOTAL_HP + 1
//   0x800EA344  DKShared.item_fix_4 (dkshared.asm:130) j 0x8053BC54, 48 bytes: the heavy-item no-drop check also
//               covers JDK (0x2C), MARINA (0x3F) and NMARINA (0x54)
//
// Remix `j` into the parent's interior (whole ROM scanned): only the five fragments' returns (0x800EA250, 0x800EA270,
// 0x800EA27C, 0x800EA2BC, 0x800EA34C, 0x800EA3C4). Every other reference is a `jal 0x800EA248` (7 vanilla, 6 Remix).
//
// Live-in registers: none. The fragments read a0 = fp and a1 = damage (the arguments), and t6, t7, t9, t1, t5, v0, v1,
// a2, a3, at, which the vanilla parent sets just before each hook. Callers: 7 vanilla jal sites and 6 Remix ones
// (Character.add_percent_, Poison.poison_hook._ko, MarinaCargo.shake_main_, DragonKingUSP throw/air_pull _drain,
// RoyDSP.end_main_); all pass a0/a1 and reload what they need after the call. Callee side: the only Remix hook in a
// callee is Item.extend_item_drop_check_ (itMainSetFighterDrop, 0x80172B14), which reads that function's own registers.
// Stamina.stamina_ko_ is a Remix routine with a C ABI (a0 = fp, saves s0, saves/restores everything around 0x8013C120);
// it stays a call.
#include <ft/fighter.h>
#include <it/item.h>
#include <sc/scene.h>
#include <ft/ftcommondata.h>
#define RMX_PDMG_HEADER
#include "rmx.h"

// Remix data and routines (bound by the manifest's data_syms)
#ifndef PORT
extern u8 rmxCloakingDeviceCloakedPlayers[];   // Item.CloakingDevice.cloaked_players, one byte per port
extern s32 rmxStaminaTotalHP;                  // Stamina.TOTAL_HP
extern s32 rmxStaminaPercentPort[];            // Stamina.percent_port, one word per port
extern void rmxStaminaKO(FTStruct *fp);        // Stamina.stamina_ko_ (a0 = player struct)

#define RMX_SCENE_CURR       RMX_PDMG_SCENE()          // Global.current_screen
#define RMX_VS_MODE          RMX_PDMG_MODE()          // Stamina VS_MODE byte
#endif
#define RMX_SCENE_VS_BATTLE  0x16
#define RMX_VS_MODE_STAMINA  5

#define RMX_FTKIND_JDK       0x2C
#define RMX_FTKIND_MARTH     0x3A
#define RMX_FTKIND_MARINA    0x3F
#define RMX_FTKIND_NMARINA   0x54

#define RMX_MARTH_STATUS_DSP_GROUND  0xEF          // Marth.Action.DSP_Ground
#define RMX_MARTH_STATUS_DSP_AIR     0xF1          // Marth.Action.DSP_Air

#ifndef PORT
#define RMX_FP_WORD(fp, off) RMX_PDMG_WORD(fp, off)
#endif
#define RMX_FP_TEMP_VAR_1    0x17C                 // Remix "temp variable 1"
#define RMX_FP_HIT_DETECTION 0xB18                 // MarthDSP counter hit detection flag (read by RoyDSP/MarthDSP)

void rmxHP_ftParamUpdateDamage(FTStruct *fp, s32 damage)
{
    s32 percent_new;
#ifndef PORT
    s32 done;

#endif
    // MarthDSP.detection_patch_ (j 0x8055D3BC at 0x800EA248)
    if ((fp->fkind == RMX_FTKIND_MARTH) &&
        ((fp->status_id == RMX_MARTH_STATUS_DSP_GROUND) || (fp->status_id == RMX_MARTH_STATUS_DSP_AIR)) &&
        (RMX_PDMG_TEMP() != 0))
    {
        damage = 0;                                         // or a1, r0, r0
        RMX_PDMG_HIT() = 1;          // sw t8, 0x0B18(a0)
    }
    percent_new = fp->percent_damage + damage;              // addu t7, t6, a1

    // Item.CloakingDevice.prevent_damage_when_cloaked_ (j 0x80445E64 at 0x800EA268)
    if (RMX_PDMG_CLOAK() != 0)
    {
        RMX_PDMG_BLOCK()                   // or t7, t6, r0
        damage = 0;                                         // lli a1, 0
    }
    RMX_PDMG_STORE();                       // sw t7, 0x002C(a0) (fragment delay slot)

#ifndef PORT
    // Stamina.stamina_main_ (j 0x8050D294 at 0x800EA270)
    if ((RMX_SCENE_CURR == RMX_SCENE_VS_BATTLE) && (RMX_VS_MODE == RMX_VS_MODE_STAMINA) &&
        (gSCManagerBattleState->players[fp->player].stock_count != -1) && (rmxStaminaTotalHP < percent_new))
    {
        rmxStaminaKO(fp);                                   // jal stamina_ko_
    }
#endif
    gSCManagerBattleState->players[fp->player].total_damage_all += damage;

    if (fp->percent_damage > 999)
    {
        fp->percent_damage = 999;
    }
#ifndef PORT
    // Stamina.stamina_percent_prevent (j 0x8050D9DC at 0x800EA2B4)
    if ((RMX_SCENE_CURR == RMX_SCENE_VS_BATTLE) && (RMX_VS_MODE == RMX_VS_MODE_STAMINA) &&
        (gSCManagerBattleState->players[fp->player].stock_count == -1))
    {
        // _dead: only the first write after defeat, and it is TOTAL_HP + 1
        if (rmxStaminaPercentPort[fp->player] == 0)
        {
            rmxStaminaPercentPort[fp->player] = 1;
            done = gSCManagerBattleState->players[fp->player].stock_damage_all;   // lw t9, 0x006C(t9)
            gSCManagerBattleState->players[fp->player].stock_damage_all = done + (rmxStaminaTotalHP - done) + 1;
        }
    }
    else
#endif
    gSCManagerBattleState->players[fp->player].stock_damage_all = fp->percent_damage;   // _normal: sw v1, 0x6C(t9)

    if (fp->item_gobj != NULL)
    {
        if ((fp->damage_knockback != 0.0F) && ((fp->hitlag_tics == 0) || !(fp->is_knockback_paused) || !(fp->damage_knockback < (fp->damage_knockback_stack + 30.0F))))
        {
            ITStruct *ip = itGetStruct(fp->item_gobj);

            // DKShared.item_fix_4 (j 0x8053BC54 at 0x800EA344): JDK, MARINA, NMARINA join the DK no-drop list
            if ((ip->weight != nITWeightHeavy) ||
                ((fp->fkind != nFTKindDonkey) && (fp->fkind != RMX_FTKIND_JDK) && (fp->fkind != RMX_FTKIND_MARINA) &&
                 (fp->fkind != RMX_FTKIND_NMARINA) && (fp->fkind != nFTKindNDonkey) && (fp->fkind != nFTKindGDonkey)))
            {
                if ((damage > syUtilsRandIntRange(60)) || ((itMainCheckShootNoAmmo(fp->item_gobj) != FALSE) && (syUtilsRandIntRange(2) == 0)))
                {
                    ftSetupDropItem(fp);
                }
            }
        }
    }
}
