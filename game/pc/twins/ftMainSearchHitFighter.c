/* SRD twin of src/remix/hook-parents/ftMainSearchHitFighter.c (written by make_twin.py).
 * source-sha256-lf: f00aca47c9bfe1a40380ed3ead682e9b3299da7017165ad5001f0808c0053c67
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainSearchHitFighter -> BSR's ftMainSearchHitFighter through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftMainSearchHitFighter (vanilla 0x800E4870, ovl2, ROM 0x060070, 1636 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftmain.c with Remix 2.0.1 patch folded in:
//   0x800E4D38  Parry.direct_hit_parry_bubble_check (fragment 0x80512FA4, 588 bytes,
//               inline delay nop at 0x800E4D3C).
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

extern u32 rmxToggleParryArr[];                       // Toggles.entry_parry (0x80462784), [1] = value
extern u8 rmxParryIsHit[];                            // Parry.is_hit_parry (0x80512FA0)
extern s32 rmxParryCheckCollision(FTStruct *fp, Vec3f *pos_curr, Vec3f *pos_prev, u32 size_bits, s32 state); // Parry.check_parry_collision (0x8051374C)
extern void rmxParryActivate(GObj *fighter_gobj);     // Parry.activate_parry (0x80513604)

// 0x800E4870
void rmxHP_ftMainSearchHitFighter(GObj *this_gobj)
{
    GObj *other_gobj;
    FTStruct *this_fp;
    FTStruct *other_fp;
    s32 i, j, k, l, m, n;
    GMHitFlags those_flags;
    GMHitFlags these_flags;
    FTAttackColl *this_attack_coll;
    f32 angle;
    FTAttackColl *other_attack_coll;
    FTAttackColl *last_s1;
    FTDamageColl *damage_coll;
    sb32 is_check_self;

    this_fp = ftGetStruct(this_gobj);
    other_gobj = gGCCommonLinks[nGCCommonLinkIDFighter];
    is_check_self = FALSE;
    last_s1 = NULL;

    while (other_gobj != NULL)
    {
        if (other_gobj == this_gobj)
        {
            is_check_self = TRUE;

            goto next_gobj;
        }
        else if (other_gobj == this_fp->capture_gobj) goto next_gobj;

        other_fp = ftGetStruct(other_gobj);

        if (((gSCManagerBattleState->is_team_battle == TRUE) && (gSCManagerBattleState->is_team_attack == FALSE)) && (((other_fp->throw_gobj != NULL) ? other_fp->throw_team : other_fp->team) == this_fp->team))
        {
            goto next_gobj;
        }
        if (!(other_fp->is_catchstatus))
        {
            if ((other_fp->throw_gobj != NULL) && (this_gobj == other_fp->throw_gobj))
            {
                goto next_gobj;
            }
            else
            {
                k = 0;

                for (i = 0; i < ARRAY_COUNT(other_fp->attack_colls); i++)
                {
                    other_attack_coll = &other_fp->attack_colls[i];

                    if (other_attack_coll->attack_state != nGMAttackStateOff)
                    {
                        last_s1 = other_attack_coll;

                        if ((this_fp->ga == nMPKineticsAir) && (other_attack_coll->is_hit_air) || (this_fp->ga == nMPKineticsGround) && (other_attack_coll->is_hit_ground))
                        {
                            these_flags.is_interact_hurt = these_flags.is_interact_shield = FALSE;

                            these_flags.group_id = 7;

                            for (m = 0; m < ARRAY_COUNT(other_attack_coll->attack_records); m++)
                            {
                                if (this_gobj == other_attack_coll->attack_records[m].victim_gobj)
                                {
                                    these_flags = other_attack_coll->attack_records[m].victim_flags;

                                    break;
                                }
                            }
                            if ((!(these_flags.is_interact_hurt)) && (!(these_flags.is_interact_shield)) && (these_flags.group_id == 7))
                            {
                                gFTMainIsDamageDetect[i] = TRUE;

                                k++;

                                continue;
                            }
                        }
                    }
                    gFTMainIsDamageDetect[i] = FALSE;
                }
                if (k == 0) goto next_gobj;

                else
                {
                    k = 0;

                    if ((is_check_self != FALSE) && (this_gobj != other_fp->capture_gobj) && (other_fp->ga == nMPKineticsGround) && (this_fp->ga == nMPKineticsGround) && !(this_fp->is_catchstatus))
                    {
                        if ((this_fp->throw_gobj == NULL) || (other_gobj != this_fp->throw_gobj) && (((gSCManagerBattleState->is_team_battle != TRUE) || (gSCManagerBattleState->is_team_attack != FALSE)) || (((other_fp->throw_gobj != NULL) ? other_fp->throw_team : other_fp->team) != this_fp->throw_team)))
                        {
                            l = 0;

                            for (i = 0; i < ARRAY_COUNT(this_fp->attack_colls); i++)
                            {
                                this_attack_coll = &this_fp->attack_colls[i];

                                if (this_attack_coll->attack_state != nGMAttackStateOff)
                                {
                                    if ((other_fp->ga == nMPKineticsAir) && (this_attack_coll->is_hit_air) || (other_fp->ga == nMPKineticsGround) && (this_attack_coll->is_hit_ground))
                                    {
                                        those_flags.is_interact_hurt = those_flags.is_interact_shield = FALSE;

                                        those_flags.group_id = 7;

                                        for (n = 0; n < ARRAY_COUNT(this_attack_coll->attack_records); n++)
                                        {
                                            if (other_gobj == this_attack_coll->attack_records[n].victim_gobj)
                                            {
                                                those_flags = this_attack_coll->attack_records[n].victim_flags;

                                                break;
                                            }
                                        }
                                        if ((!(those_flags.is_interact_hurt)) && (!(those_flags.is_interact_shield)) && (those_flags.group_id == 7))
                                        {
                                            gFTMainIsAttackDetect[i] = TRUE;

                                            l++;

                                            continue;
                                        }
                                    }
                                }
                                gFTMainIsAttackDetect[i] = FALSE;
                            }
                            if (l != 0)
                            {
                                for (i = 0; i < ARRAY_COUNT(other_fp->attack_colls); i++)
                                {
                                    other_attack_coll = &other_fp->attack_colls[i];

                                    if (gFTMainIsDamageDetect[i] == FALSE)
                                    {
                                        continue;
                                    }
                                    else for (j = 0; j < ARRAY_COUNT(this_fp->attack_colls); j++)
                                    {
                                        this_attack_coll = &this_fp->attack_colls[j];

                                        if (gFTMainIsAttackDetect[j] == FALSE)
                                        {
                                            continue;
                                        }
                                        else
                                        {
                                            last_s1 = other_attack_coll;

                                            if (gmCollisionCheckFighterAttacksCollide(other_attack_coll, this_attack_coll) != FALSE)
                                            {
                                                ftMainUpdateAttackStatFighter(other_fp, other_attack_coll, this_fp, this_attack_coll, other_gobj, this_gobj);

                                                if (gFTMainIsDamageDetect[i] == FALSE)
                                                {
                                                    break;
                                                }
                                                else continue;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    for (i = 0; i < ARRAY_COUNT(other_fp->attack_colls); i++)
                    {
                        other_attack_coll = &other_fp->attack_colls[i];

                        if (gFTMainIsDamageDetect[i] == FALSE)
                        {
                            continue;
                        }
                        gFTMainIsDamageDetect[i] = gmCollisionCheckFighterInFighterRange(other_attack_coll, this_gobj);

                        if (gFTMainIsDamageDetect[i] != FALSE)
                        {
                            k++;
                        }
                    }
                    if (k != 0)
                    {
                        // Parry.direct_hit_parry_bubble_check (j 0x80512FA4 at 0x800E4D38)
                        if ((rmxToggleParryArr[1] != 0) &&
                            (this_fp->ga == nMPKineticsGround) &&
                            ((this_fp->status_id == nFTCommonStatusGuardOff) ||
                             (this_fp->status_id == nFTCommonStatusGuardOn) ||
                             (this_fp->status_id == nFTCommonStatusGuard)))
                        {
                            volatile s32 parry_max = 5;
                            if (((s32)this_fp->status_total_tics <= parry_max) &&
                                (this_fp->status_vars.common.guard.is_release != FALSE))
                            {
                                RMX_PARRY_START();
                                RMX_PARRY_SCAN();
                                RMX_PARRY_END();
                                s32 parry_hit = 0;

                                for (;;)
                                {
                                    if (RMX_PARRY_WORD() != 0)
                                    {
                                        // ROM 0x80513078..88 tests beqzl at (at==2), so pos_prev is always passed.
                                        volatile s32 interp_thresh = 2;
                                        Vec3f *prev_pos = (interp_thresh == 0) ? &last_s1->pos_curr : &last_s1->pos_prev;
                                        u32 size_bits = RMX_PARRY_BITS();
                                        parry_hit = rmxParryCheckCollision(this_fp, &last_s1->pos_curr, prev_pos, size_bits, last_s1->attack_state);
                                    }
                                if (parry_hit != 0)
                                {
                                    s32 dmg;

                                    rmxParryActivate(this_fp->fighter_gobj);
                                    ftMainSetHitInteractStats(other_fp, last_s1->group_id, this_fp->fighter_gobj, nGMHitTypeShield, 0, FALSE);
                                    rmxParryIsHit[other_fp->player] = (u8)(rmxParryIsHit[other_fp->player] + 1);

                                    dmg = last_s1->damage + last_s1->shield_damage;
                                    other_fp->attack_damage = dmg;
                                    other_fp->hitlag_tics = ftParamGetHitLag(dmg, this_fp->status_id, 1.0F);
                                    this_fp->hitlag_tics = other_fp->hitlag_tics + 11;
                                    goto skip_shield;
                                }
                                if (scan == scan_end)
                                {
                                    break;
                                }
                                    RMX_PARRY_NEXT();
                                }
                            }
                        }

                        if (this_fp->is_shield)
                        {
                            for (i = 0; i < ARRAY_COUNT(other_fp->attack_colls); i++)
                            {
                                other_attack_coll = &other_fp->attack_colls[i];

                                if (gFTMainIsDamageDetect[i] == FALSE)
                                {
                                    continue;
                                }
                                else
                                {
                                    last_s1 = other_attack_coll;

                                    if (gmCollisionCheckFighterAttackShieldCollide(other_attack_coll, this_gobj, this_fp->joints[nFTPartsJointYRotN], &angle) != FALSE)
                                    {
                                        ftMainUpdateShieldStatFighter(other_fp, other_attack_coll, this_fp, other_gobj, this_gobj);
                                    }
                                }
                            }
                        }
                    skip_shield:
                        if ((this_fp->special_hitstatus != nGMHitStatusIntangible) && (this_fp->star_hitstatus != nGMHitStatusIntangible) && (this_fp->hitstatus != nGMHitStatusIntangible))
                        {
                            for (i = 0; i < ARRAY_COUNT(other_fp->attack_colls); i++)
                            {
                                other_attack_coll = &other_fp->attack_colls[i];

                                if (gFTMainIsDamageDetect[i] == FALSE)
                                {
                                    continue;
                                }
                                else for (j = 0; j < ARRAY_COUNT(this_fp->damage_colls); j++)
                                {
                                    damage_coll = &this_fp->damage_colls[j];

                                    if (damage_coll->hitstatus == nGMHitStatusNone)
                                    {
                                        break;
                                    }
                                    if (damage_coll->hitstatus != nGMHitStatusIntangible)
                                    {
                                        last_s1 = other_attack_coll;

                                        if (gmCollisionCheckFighterAttackDamageCollide(other_attack_coll, damage_coll) != FALSE)
                                        {
                                            ftMainUpdateDamageStatFighter(other_fp, other_attack_coll, this_fp, damage_coll, other_gobj, this_gobj);

                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    next_gobj:
        other_gobj = other_gobj->link_next;
    }
}
