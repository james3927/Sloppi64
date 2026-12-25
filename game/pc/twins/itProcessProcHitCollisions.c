/* SRD twin of src/remix/hook-parents/itProcessProcHitCollisions.c (written by make_twin.py).
 * source-sha256-lf: a7d52d80b97f21d598bd17a15a0b1cb88304160334d9ecb09557587e67f894f4
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_itProcessProcHitCollisions -> BSR's itProcessProcHitCollisions through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <it/item.h>
#include <wp/weapon.h>
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

#define RMX_IT_BASKETBALL 0x40

extern u32 rmxTogglePerfectShieldArr[];
extern FTSpecialColl rmxPerfectShieldReflectHitbox;

/* PerfectShield.shield_reflect_items stops on the first recorded fighter,
 * even if that fighter is outside the reflect window. */
static GObj *rmxFirstHitFighter(const GMAttackRecord *records)
{
    GObj *fighter_gobj;
    s32 i;

    for (i = 0; i < 4; i++)
    {
        fighter_gobj = gGCCommonLinks[nGCCommonLinkIDFighter];
        while (fighter_gobj != NULL)
        {
            if (fighter_gobj == records[i].victim_gobj)
            {
                return fighter_gobj;
            }
            fighter_gobj = fighter_gobj->link_next;
        }
    }
    return NULL;
}

static sb32 rmxItemPerfectShield(ITStruct *ip)
{
    GObj *fighter_gobj = rmxFirstHitFighter(ip->attack_coll.attack_records);
    FTStruct *fp;
    f32 stale;

    if (fighter_gobj == NULL)
    {
        return FALSE;
    }
    fp = ftGetStruct(fighter_gobj);
    if (fp->status_id != nFTCommonStatusGuardOn)
    {
        return FALSE;
    }

    /* The first clear is in the frame test's branch delay slot. */
    ip->attack_coll.attack_records[0].victim_gobj = NULL;
    if ((s32)fp->status_total_tics >= 2)
    {
        return FALSE;
    }
    ip->attack_coll.attack_records[1].victim_gobj = NULL;
    ip->attack_coll.attack_records[2].victim_gobj = NULL;
    ip->attack_coll.attack_records[3].victim_gobj = NULL;
    fp->special_coll = &rmxPerfectShieldReflectHitbox;
    if (ip->kind != nITKindMBall)
    {
        ip->owner_gobj = fp->fighter_gobj;
    }
    stale = 0.5F * ip->attack_coll.stale;
    ip->attack_coll.stale = (stale <= 0.5F) ? stale : 0.5F;
    return TRUE;
}

void rmxHP_itProcessProcHitCollisions(GObj *item_gobj)
{
    ITStruct *ip = itGetStruct(item_gobj);

    if (ip->damage_queue != 0)
    {
        ip->percent_damage += ip->damage_queue;

        if (ip->percent_damage > GMCOMMON_PERCENT_DAMAGE_MAX)
        {
            ip->percent_damage = GMCOMMON_PERCENT_DAMAGE_MAX;
        }
        ip->damage_lag = ip->damage_queue;

        if (ip->proc_damage != NULL)
        {
            if (ip->proc_damage(item_gobj) != FALSE)
            {
                itMainDestroyItem(item_gobj);
                return;
            }
        }
    }
    if ((ip->hit_normal_damage != 0) || (ip->hit_refresh_damage != 0))
    {
        if (ip->proc_hit != NULL)
        {
            if (ip->proc_hit(item_gobj) != FALSE)
            {
                itMainDestroyItem(item_gobj);
                return;
            }
        }
    }
    if (ip->hit_shield_damage != 0)
    {
        sb32 (*proc_shield)(GObj*);

        if ((ip->attack_coll.can_hop) && (ip->ga == nMPKineticsAir))
        {
            if ((rmxTogglePerfectShieldArr[1] != 0) && rmxItemPerfectShield(ip))
            {
                proc_shield = ip->proc_reflector;
                goto apply_shield;
            }
            if (ip->shield_collide_angle < ITEM_HOP_ANGLE_DEFAULT)
            {
                ip->shield_collide_angle -= F_CST_DTOR32(90.0F);

                if (ip->shield_collide_angle < 0.0F)
                {
                    ip->shield_collide_angle = 0.0F;
                }
                if (ip->proc_hop != NULL)
                {
                    if (ip->proc_hop(item_gobj) != FALSE)
                    {
                        itMainDestroyItem(item_gobj);
                        return;
                    }
                }
                goto next_check;
            }
        }
        proc_shield = ip->proc_shield;
apply_shield:
        if (proc_shield != NULL)
        {
            if (proc_shield(item_gobj) != FALSE)
            {
                itMainDestroyItem(item_gobj);
                return;
            }
        }
    }
next_check:
    if (ip->hit_attack_damage != 0)
    {
        if (ip->proc_setoff != NULL)
        {
            if (ip->proc_setoff(item_gobj) != FALSE)
            {
                itMainDestroyItem(item_gobj);
                return;
            }
        }
    }
    if (ip->reflect_gobj != NULL)
    {
        FTStruct *fp = ftGetStruct(ip->reflect_gobj);
        RMX_ITEM_REFLECT_KIND(fp);

        /* Reflect.override_item_reflect_routine_ checks the low half for
         * type 3 and the high half for a nonzero override. Ignore proc_dead's
         * result and destroy before transferring ownership or scaling damage. */
        if ((kind[1] == 3) && (kind[0] != 0))
        {
            if (ip->proc_dead != NULL)
            {
                ip->proc_dead(item_gobj);
            }
            itMainDestroyItem(item_gobj);
            return;
        }
        ip->owner_gobj = ip->reflect_gobj;

        ip->team = fp->team;
        ip->player = fp->player;
        ip->player_num = fp->player_num;
        ip->handicap = fp->handicap;
        ip->attack_coll.stat_flags = ip->reflect_stat_flags;
        ip->attack_coll.stat_count = ip->reflect_stat_count;

        if (ip->proc_reflector != NULL)
        {
            if (ip->proc_reflector(item_gobj) != FALSE)
            {
                itMainDestroyItem(item_gobj);
                return;
            }
        }
        if (!(ip->is_static_damage))
        {
            ip->attack_coll.damage = (ip->attack_coll.damage * ITEM_REFLECT_MUL_DEFAULT) + ITEM_REFLECT_ADD_DEFAULT;

            if (ip->attack_coll.damage > ITEM_REFLECT_MAX_DEFAULT)
            {
                ip->attack_coll.damage = ITEM_REFLECT_MAX_DEFAULT;
            }
        }
    }
    if (ip->damage_lag != 0)
    {
        f32 mul = 1.0F;

        /* Item.Basketball.multiply_ball_hitlag_hurtbox_ checks the fire flag. */
        if ((ip->kind == RMX_IT_BASKETBALL) && (*(s32*)(RMX_BBALL(ip, 0x1D4)) != 0))
        {
            mul = 2.0F;
        }
        ip->hitlag_tics = ftParamGetHitLag(ip->damage_lag, nFTCommonStatusWait, mul);
    }

    ip->hit_normal_damage = 0;
    ip->hit_refresh_damage = 0;
    ip->hit_attack_damage = 0;
    ip->hit_shield_damage = 0;

    ip->reflect_gobj = NULL;

    ip->damage_highest = 0;
    ip->damage_queue = 0;
    ip->damage_lag = 0;
    ip->damage_knockback = 0.0F;
}
