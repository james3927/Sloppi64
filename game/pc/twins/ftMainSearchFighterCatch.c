/* SRD twin of src/remix/hook-parents/ftMainSearchFighterCatch.c (written by make_twin.py).
 * source-sha256-lf: d30d613a973c1a1e8844b26b71f9c50d21aa23c02c21a5f1e6a20be5f1a64e77
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainSearchFighterCatch -> BSR's ftMainSearchFighterCatch through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftMainSearchFighterCatch (ft/ftmain.c, ovl2 vram 0x800E5E58, rom 0x061658, 680 bytes).
// Folds Remix 2.0.1 hook:
//   0x800E6064 j 0x80491B60 Hitbox.force_grab_immunity_ (108 B; src/Hitbox.asm:195)
//     Replaces `beql t3, zero, 0x800E60A0; addiu s1, s1, 0x2C` (damage_coll->is_grabbable == FALSE -> next hurtbox).
//     Before that test: victim kind GBOWSER in Remix 1P, or kind CRASH in DSPWait/DSPTurn, is never grabbable.
//
// Register contract (read from the ROM, 0x800E603C..0x800E60A4 and 0x80491B60..0x80491BC8):
//   s0 = other_fp + j * 0x2C (IDO's strength-reduced hurtbox pointer; a1 = s0 + 0x5BC = &damage_colls[j]),
//   s1 = j * 0x2C (the loop counter, compared with 0x1E4 at 0x800E60A0), t3 = damage_coll->is_grabbable.
//   The fragment reads the fighter kind as 0x8(s0) and the status as 0x24(s0): the source comment says "s0 = player
//   struct", which holds only for hurtbox 0. For hurtbox j it reads 0x8 + j*0x2C and 0x24 + j*0x2C off other_fp.
//   That is kept here (jfp), not corrected.
//   The forced-immune exit is `j 0x800E60A0` WITHOUT the `addiu s1, s1, 0x2C` the three vanilla exits run, so the
//   pointer advances (0x800E60A4: addiu s0, s0, 0x2C) and the counter does not. Kept here: `goto immune` skips j's step.
//   Its delay slot is the first word of the next routine (0x80491BCC lui t6, 0x8046): t6 is dead at 0x800E60A0.
//   All three registers are set by the parent itself; the fragment has no caller live-in. at/t6 are its only writes.
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

extern GObj *gGCCommonLinks[];
extern sb32 gmCollisionCheckFighterAttackDamageCollide(FTAttackColl *attack_coll, FTDamageColl *damage_coll);
extern void ftMainUpdateCatchStatFighter(FTStruct *attacker_fp, FTAttackColl *attack_coll, FTStruct *victim_fp, GObj *attacker_gobj, GObj *victim_gobj);
extern u32 rmxSinglePlayerModeFlag;                                // SinglePlayerModes.singleplayer_mode_flag

#define RMX_FTKIND_GBOWSER        0x35                             // Character.id.GBOWSER
#define RMX_FTKIND_CRASH          0x48                             // Character.id.CRASH
#define RMX_SP_MODE_REMIX_1P      4                                // SinglePlayerModes.REMIX_1P_ID
#define RMX_CRASH_STATUS_DSPWAIT  0xE6                             // Crash.Action.DSPWait
#define RMX_CRASH_STATUS_DSPTURN  0xE7                             // Crash.Action.DSPTurn

void rmxHP_ftMainSearchFighterCatch(GObj *this_gobj)
{
    GObj *other_gobj;
    FTStruct *this_fp;
    FTStruct *other_fp;
    FTStruct *jfp;
    s32 i, j, m;
    FTDamageColl *damage_coll;
    GMHitFlags catch_mask;
    FTAttackColl *attack_coll;

    this_fp = ftGetStruct(this_gobj);

    this_fp->search_gobj = NULL;
    this_fp->search_gobj_dist = F32_MAX;

    other_gobj = gGCCommonLinks[nGCCommonLinkIDFighter];

    while (other_gobj != NULL)
    {
        if (other_gobj == this_gobj)
        {
            goto next_gobj;
        }
        other_fp = ftGetStruct(other_gobj);

        if (other_fp->is_ghost)
        {
            goto next_gobj;
        }
        if (other_fp->fkind == nFTKindBoss)
        {
            goto next_gobj;
        }
        if ((gSCManagerBattleState->is_team_battle == TRUE) && (gSCManagerBattleState->is_team_attack == FALSE) && (this_fp->team == other_fp->team))
        {
            goto next_gobj;
        }
        if (other_fp->capture_immune_mask & this_fp->catch_mask)
        {
            goto next_gobj;
        }
        if ((other_fp->special_hitstatus != nGMHitStatusNormal) || (other_fp->star_hitstatus != nGMHitStatusNormal) || (other_fp->hitstatus != nGMHitStatusNormal))
        {
            goto next_gobj;
        }
        for (i = 0; i < ARRAY_COUNT(this_fp->attack_colls) ^ 0; i++) // XOR 0 ???
        {
            attack_coll = &this_fp->attack_colls[i];

            if (attack_coll->attack_state == nGMAttackStateOff)
            {
                continue;
            }
            if ((other_fp->ga == nMPKineticsAir) && !(attack_coll->is_hit_air) || (other_fp->ga == nMPKineticsGround) && !(attack_coll->is_hit_ground))
            {
                continue;
            }
            catch_mask.is_interact_hurt = catch_mask.is_interact_shield = FALSE;

            catch_mask.group_id = 7;

            for (m = 0; m < ARRAY_COUNT(attack_coll->attack_records); m++)
            {
                if (other_gobj == attack_coll->attack_records[m].victim_gobj)
                {
                    catch_mask = attack_coll->attack_records[m].victim_flags;

                    break;
                }
            }
            if ((catch_mask.is_interact_hurt) || (catch_mask.is_interact_shield) || (catch_mask.group_id != 7)) continue;

            // jfp is the asm's s0: other_fp advanced by one hurtbox (0x2C) per pass; j is the asm's s1 (bytes, to 0x1E4)
            jfp = other_fp;

            for (j = 0; RMX_GRAB_MORE(); RMX_GRAB_NEXT())
            {
                damage_coll = RMX_GRAB_BOX();

                if (damage_coll->hitstatus == nGMHitStatusNone)
                {
                    break;
                }
                if ((damage_coll->hitstatus != nGMHitStatusIntangible) && (damage_coll->hitstatus != nGMHitStatusInvincible))
                {
                    // Hitbox.force_grab_immunity_ (0x80491B60): lw t6, 0x8(s0)
                    if (jfp->fkind == RMX_FTKIND_GBOWSER)
                    {
                        // _giga (0x80491B80): Giga Bowser cannot be grabbed in Remix 1P; no step of s1
                        if (rmxSinglePlayerModeFlag == RMX_SP_MODE_REMIX_1P)
                        {
                            goto immune;
                        }
                    }
                    else if (jfp->fkind == RMX_FTKIND_CRASH)
                    {
                        // _crash (0x80491BA0): lw t6, 0x24(s0); Crash cannot be grabbed in DSPWait / DSPTurn; no step of s1
                        if ((jfp->status_id == RMX_CRASH_STATUS_DSPWAIT) || (jfp->status_id == RMX_CRASH_STATUS_DSPTURN))
                        {
                            goto immune;
                        }
                    }
                    // _original (0x80491BB8): beqzl t3, _j_0x800E60A0; addiu s1, s1, 0x2C; then back to 0x800E606C
                    if ((damage_coll->is_grabbable != FALSE) && (gmCollisionCheckFighterAttackDamageCollide(attack_coll, damage_coll) != FALSE))
                    {
                        ftMainUpdateCatchStatFighter(this_fp, attack_coll, other_fp, this_gobj, other_gobj);

                        goto next_gobj;
                    }
                }
                RMX_GRAB_COUNT();
            immune:
                continue;
            }
        }
    next_gobj:
        other_gobj = other_gobj->link_next;
    }
}
