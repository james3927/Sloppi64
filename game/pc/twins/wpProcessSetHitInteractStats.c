/* SRD twin of src/remix/hook-parents/wpProcessSetHitInteractStats.c (written by make_twin.py).
 * source-sha256-lf: 519b6ffd95b43c930868a419d9fd41d6f50746fbeffd6dc859e9c56c30cf9e8e
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpProcessSetHitInteractStats -> BSR's wpProcessSetHitInteractStats through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <ssb_types.h>
#include <stddef.h>
#include <wp/weapon.h>
#include "rmx.h"

#define RMX_WP_KIND_CHAIN_CHOMP 0x2A

/* Keep the hook's +0x29C displacement relative to the projectile. */
static u8 *rmxChainChompCounters(WPStruct *wp)
{
    return (u8 *)&wp->weapon_vars;
}

void rmxHP_wpProcessSetHitInteractStats(WPAttackColl *attack_coll, GObj *victim_gobj, s32 attack_type, u32 attack_group_id)
{
    s32 i;
    u32 offset;
    volatile u32 stride = sizeof(GMAttackRecord);

    /* The existing-victim pass counts record bytes. The free-slot pass
     * below also advances a separate one-byte counter for each record. */
    for (offset = 0; offset < sizeof(attack_coll->attack_records); offset += stride)
    {
        i = offset / sizeof(GMAttackRecord);
        if (victim_gobj == attack_coll->attack_records[i].victim_gobj)
        {
            switch (attack_type)
            {
            case nGMHitTypeDamage:
                attack_coll->attack_records[i].victim_flags.is_interact_hurt = TRUE;
                break;

            case nGMHitTypeShield:
                attack_coll->attack_records[i].victim_flags.is_interact_shield = TRUE;
                break;

            case nGMHitTypeShieldRehit:
                attack_coll->attack_records[i].victim_flags.is_interact_shield = TRUE;
                attack_coll->attack_records[i].victim_flags.timer_rehit = WEAPON_REHIT_TIME_DEFAULT;
                break;

            case nGMHitTypeReflect:
                attack_coll->attack_records[i].victim_flags.is_interact_reflect = TRUE;
                attack_coll->attack_records[i].victim_flags.timer_rehit = WEAPON_REHIT_TIME_DEFAULT;
                break;

            case nGMHitTypeAbsorb:
                attack_coll->attack_records[i].victim_flags.is_interact_absorb = TRUE;
                break;

            case nGMHitTypeAttack:
                attack_coll->attack_records[i].victim_flags.group_id = attack_group_id;
                break;

            case nGMHitTypeDamageRehit:
                attack_coll->attack_records[i].victim_flags.is_interact_hurt = TRUE;
                attack_coll->attack_records[i].victim_flags.timer_rehit = WEAPON_REHIT_TIME_DEFAULT;
                break;

            default:
                break;
            }
            break;
        }
    }
    if (offset == sizeof(attack_coll->attack_records))
    {
        /* wpProcessUpdateHitInteractStats keeps this_wp in s2. Chain Chomp
         * is ungrouped, so its attack_coll belongs to this_wp. Grouped
         * callers can pass a sibling's hitbox, but neither is a Chain Chomp. */
        WPStruct *wp = (WPStruct *)((u8 *)attack_coll - offsetof(WPStruct, attack_coll));
        u8 *counter = rmxChainChompCounters(wp);

        for (i = 0; i < ARRAY_COUNT(attack_coll->attack_records); i++, counter++)
        {
            if (attack_coll->attack_records[i].victim_gobj == NULL)
            {
                /* Hazards.chain_chomp_projectile_counter only runs for a free slot.
                 * The full-table fallback to slot zero does not refresh it. */
                if (wp->kind == RMX_WP_KIND_CHAIN_CHOMP)
                {
                    *counter = 25;
                }
                break;
            }
        }
        if (i == ARRAY_COUNT(attack_coll->attack_records))
        {
            i = 0;
        }
        attack_coll->attack_records[i].victim_gobj = victim_gobj;

        switch (attack_type)
        {
        case nGMHitTypeDamage:
            attack_coll->attack_records[i].victim_flags.is_interact_hurt = TRUE;
            break;

        case nGMHitTypeShield:
            attack_coll->attack_records[i].victim_flags.is_interact_shield = TRUE;
            break;

        case nGMHitTypeShieldRehit:
            attack_coll->attack_records[i].victim_flags.is_interact_shield = TRUE;
            attack_coll->attack_records[i].victim_flags.timer_rehit = WEAPON_REHIT_TIME_DEFAULT;
            break;

        case nGMHitTypeReflect:
            attack_coll->attack_records[i].victim_flags.is_interact_reflect = TRUE;
            attack_coll->attack_records[i].victim_flags.timer_rehit = WEAPON_REHIT_TIME_DEFAULT;
            break;

        case nGMHitTypeAbsorb:
            attack_coll->attack_records[i].victim_flags.is_interact_absorb = TRUE;
            break;

        case nGMHitTypeAttack:
            attack_coll->attack_records[i].victim_flags.group_id = attack_group_id;
            break;

        case nGMHitTypeDamageRehit:
            attack_coll->attack_records[i].victim_flags.is_interact_hurt = TRUE;
            attack_coll->attack_records[i].victim_flags.timer_rehit = WEAPON_REHIT_TIME_DEFAULT;
            break;

        default:
            break;
        }
    }
}
