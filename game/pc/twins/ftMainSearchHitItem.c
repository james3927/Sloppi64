/* SRD twin of src/remix/hook-parents/ftMainSearchHitItem.c (written by make_twin.py).
 * source-sha256-lf: 67d5742dba398ada639afee06eebd3d62057e79bde633fc4aaacda4f66f85da6
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainSearchHitItem -> BSR's ftMainSearchHitItem through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
/* ft/ftmain.c, ovl2. Setoff and range detection precede all three Remix hooks. */
#include <ssb_types.h>
#include <ft/fighter.h>
#include <it/item.h>
#include <sc/scene.h>
#include "rmx.h"

#define RMX_REFLECT_CUSTOM 3
#define RMX_ITKIND_SUPER_MUSHROOM  0x2E
#define RMX_ITKIND_POISON_MUSHROOM 0x2F

extern u32 rmxToggleParryArr[];
extern u32 RMX_XN(rmxFranklinBadgePlayers)[];
extern s32 rmxParryCheckCollision(FTStruct *fp, Vec3f *curr, Vec3f *prev, u32 size_bits, s32 state);
extern void rmxParryActivate(GObj *fighter_gobj);
extern s32 rmxMarinaGetItemLevel(ITStruct *ip);

void rmxHP_ftMainSearchHitItem(GObj *fighter_gobj)
{
    GObj *item_gobj;
    FTStruct *fp;
    ITStruct *ip;
    ITAttackColl *it_attack_coll;
    FTAttackColl *ft_attack_coll;
    FTDamageColl *damage_coll;
    GMHitFlags fighter_flags;
    GMHitFlags item_flags;
    s32 i, j, m, n;
    s32 attack_count, damage_count;
    f32 angle;
    Vec3f vec;

    fp = ftGetStruct(fighter_gobj);
    item_gobj = gGCCommonLinks[nGCCommonLinkIDItem];

    while (item_gobj != NULL)
    {
        ip = itGetStruct(item_gobj);
        it_attack_coll = &ip->attack_coll;

        if ((fighter_gobj == ip->owner_gobj) ||
            ((gSCManagerBattleState->is_team_battle == TRUE) &&
             (gSCManagerBattleState->is_team_attack == FALSE) && (fp->team == ip->team)) ||
            (it_attack_coll->attack_state == nGMAttackStateOff) ||
            !(it_attack_coll->interact_mask & GMHITCOLLISION_FLAG_FIGHTER))
        {
            goto next_gobj;
        }

        item_flags.is_interact_hurt = item_flags.is_interact_shield =
            item_flags.is_interact_reflect = FALSE;
        item_flags.group_id = 7;

        for (m = 0; m < ARRAY_COUNT(it_attack_coll->attack_records); m++)
        {
            if (fighter_gobj == it_attack_coll->attack_records[m].victim_gobj)
            {
                item_flags = it_attack_coll->attack_records[m].victim_flags;
                break;
            }
        }
        if (item_flags.is_interact_hurt || item_flags.is_interact_shield ||
            item_flags.is_interact_reflect || (item_flags.group_id != 7))
        {
            goto next_gobj;
        }

        if (it_attack_coll->can_setoff && !fp->is_catchstatus &&
            ((fp->throw_gobj == NULL) ||
             ((fp->throw_gobj != ip->owner_gobj) &&
              ((gSCManagerBattleState->is_team_battle != TRUE) ||
               (gSCManagerBattleState->is_team_attack != FALSE) || (fp->throw_team != ip->team)))) &&
            (!fp->is_reflect || !it_attack_coll->can_reflect))
        {
            attack_count = 0;
            for (i = 0; i < ARRAY_COUNT(fp->attack_colls); i++)
            {
                ft_attack_coll = &fp->attack_colls[i];

                if ((ft_attack_coll->attack_state != nGMAttackStateOff) &&
                    (((ip->ga == nMPKineticsAir) && ft_attack_coll->is_hit_air) ||
                     ((ip->ga == nMPKineticsGround) && ft_attack_coll->is_hit_ground)))
                {
                    fighter_flags.group_id = 7;
                    for (n = 0; n < ARRAY_COUNT(ft_attack_coll->attack_records); n++)
                    {
                        if (item_gobj == ft_attack_coll->attack_records[n].victim_gobj)
                        {
                            fighter_flags = ft_attack_coll->attack_records[n].victim_flags;
                            break;
                        }
                    }
                    if (fighter_flags.group_id == 7)
                    {
                        gFTMainIsAttackDetect[i] = TRUE;
                        attack_count++;
                        continue;
                    }
                }
                gFTMainIsAttackDetect[i] = FALSE;
            }
            if (attack_count != 0)
            {
                for (i = 0; i < it_attack_coll->attack_count; i++)
                {
                    for (j = 0; j < ARRAY_COUNT(fp->attack_colls); j++)
                    {
                        ft_attack_coll = &fp->attack_colls[j];
                        if (gFTMainIsAttackDetect[j] == FALSE) continue;

                        if (gmCollisionCheckItemAttackFighterAttackCollide(it_attack_coll, i, ft_attack_coll))
                        {
                            ftMainUpdateAttackStatItem(ip, it_attack_coll, i, fp, ft_attack_coll,
                                                       item_gobj, fighter_gobj);
                            if (ip->hit_attack_damage != 0) goto next_gobj;
                        }
                    }
                }
            }
        }

        damage_count = 0;
        for (i = 0; i < it_attack_coll->attack_count; i++)
        {
            gFTMainIsDamageDetect[i] = gmCollisionCheckItemInFighterRange(it_attack_coll, i, fighter_gobj);
            if (gFTMainIsDamageDetect[i] != FALSE) damage_count++;
        }
        if (damage_count == 0) goto next_gobj;

        /* Parry.item_hit_parry_bubble_check */
        if ((rmxToggleParryArr[1] != 0) && (fp->ga == nMPKineticsGround) &&
            ((fp->status_id == nFTCommonStatusGuardOff) ||
             (fp->status_id == nFTCommonStatusGuardOn) || (fp->status_id == nFTCommonStatusGuard)))
        {
            /* Keep IDO's signed comparison against the ROM's five-frame limit. */
            volatile s32 parry_max = 5;

            if (((s32)fp->status_total_tics <= parry_max) && fp->status_vars.common.guard.is_release)
            {
                for (i = 0; i < it_attack_coll->attack_count; i++)
                {
                    s32 parry_hit;
                    u32 hitlag;

                    if (gFTMainIsDamageDetect[i] != FALSE)
                    {
                        /* Keep the two position addresses and the size relative
                         * to the collision block, as in the parry fragment. */
                        ITAttackColl *volatile coll = it_attack_coll;
                        Vec3f *curr = &coll->attack_pos[i].pos_curr;
                        Vec3f *prev = curr;
                        union { f32 value; u32 bits; } size;

                        if (coll->attack_state > 2)
                        {
                            prev = &coll->attack_pos[i].pos_prev;
                        }
                        size.value = coll->size;
                        parry_hit = rmxParryCheckCollision(fp, curr, prev, size.bits, coll->attack_state);
                    }
                    else
                    {
                        /* The skip path puts attack_count in v0, then tests
                         * that value at the same join as the collision call. */
                        parry_hit = it_attack_coll->attack_count;
                    }
                    if (parry_hit == 0) continue;

                    rmxParryActivate(fp->fighter_gobj);
                    itProcessSetHitInteractStats(it_attack_coll, fp->fighter_gobj, nGMHitTypeShieldRehit, 0);
                    ip->hit_normal_damage = itMainGetDamageOutput(ip);
                    hitlag = ftParamGetHitLag(ip->hit_normal_damage, fp->status_id, 1.0F);
                    if (hitlag != 0) hitlag--;
                    fp->hitlag_tics = hitlag;
                    goto next_gobj;
                }
            }
        }

        if (fp->is_reflect && it_attack_coll->can_reflect)
        {
            for (i = 0; i < it_attack_coll->attack_count; i++)
            {
                if (gFTMainIsDamageDetect[i] == FALSE) continue;

                if (gmCollisionCheckItemAttackSpecialCollide(it_attack_coll, i, fp, fp->special_coll))
                {
                    /* MarinaDSP.item_absorb_charge_ excludes custom ID zero
                     * (Franklin Badge). add_charge shares the guard release slot. */
                    RMX_ITEM_REFLECT_PAIR(fp);

                    if ((reflect[1] == RMX_REFLECT_CUSTOM) && (reflect[0] != 0))
                    {
                        RMX_ITEM_STORE_CHARGE(fp, ip);
                    }
                    ftMainUpdateReflectorStatItem(ip, it_attack_coll, fp, fighter_gobj);
                    goto next_gobj;
                }
            }
        }
        if (fp->is_shield && it_attack_coll->can_shield)
        {
            for (i = 0; i < it_attack_coll->attack_count; i++)
            {
                if (gFTMainIsDamageDetect[i] == FALSE) continue;

                if (gmCollisionCheckItemAttackShieldCollide(it_attack_coll, i, fighter_gobj,
                                                            fp->joints[nFTPartsJointYRotN], &angle, &vec))
                {
                    ftMainUpdateShieldStatItem(ip, it_attack_coll, i, fp, item_gobj, fighter_gobj, angle, &vec);
                    goto next_gobj;
                }
            }
        }
        if ((fp->special_hitstatus != nGMHitStatusIntangible) &&
            (fp->star_hitstatus != nGMHitStatusIntangible) && (fp->hitstatus != nGMHitStatusIntangible))
        {
            for (i = 0; i < it_attack_coll->attack_count; i++)
            {
                /* Item.FranklinBadge.grant_item_immunity_ looks up the
                 * current item again, after the clash and shield checks. */
                s32 kind;

                if (gFTMainIsDamageDetect[i] == FALSE) continue;
                kind = itGetStruct(item_gobj)->kind;
                if ((kind != RMX_ITKIND_SUPER_MUSHROOM) && (kind != RMX_ITKIND_POISON_MUSHROOM) &&
                    (kind != nITKindStar) && (RMX_ITEM_BADGE(fp) != 0) &&
                    (kind != nITKindPakkun) && ((kind < nITKindMarumine) || (kind >= nITKindEnumCount)))
                {
                    continue;
                }

                for (j = 0; j < ARRAY_COUNT(fp->damage_colls); j++)
                {
                    damage_coll = &fp->damage_colls[j];
                    if (damage_coll->hitstatus == nGMHitStatusNone) break;

                    if ((damage_coll->hitstatus != nGMHitStatusIntangible) &&
                        gmCollisionCheckItemAttackFighterDamageCollide(it_attack_coll, i, damage_coll))
                    {
                        ftMainUpdateDamageStatItem(ip, it_attack_coll, i, fp, damage_coll,
                                                   item_gobj, fighter_gobj);
                        goto next_gobj;
                    }
                }
            }
        }
    next_gobj:
        item_gobj = item_gobj->link_next;
    }
}
