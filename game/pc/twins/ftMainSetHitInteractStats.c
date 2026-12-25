/* SRD twin of src/remix/hook-parents/ftMainSetHitInteractStats.c (written by make_twin.py).
 * source-sha256-lf: acabf9752cd4bf3b906e0487ca92ab21c78230ec7b45a12abe9c9c90aae0e1c1
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainSetHitInteractStats -> BSR's ftMainSetHitInteractStats through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftMainSetHitInteractStats (vanilla 0x800E26BC, ovl2, ROM 0x05DEBC, 448 bytes).
// Vanilla body from ref/ssb-decomp-re ft/ftmain.c with three Remix 2.0.1 patches folded in:
//   0x800E26C8  Item.Basketball.multiply_player_hitlag_ (fragment 0x8045381C, 60 bytes), `j`
//   0x800E26D0  Wario.body_slam_recoil_ + _create_food  (fragments 0x8054736C 308 B + 0x805474A0 372 B), `j`
//   0x800E26D8  PokemonAnnouncer.clang_announcement_    (fragment 0x80510D84, 128 bytes), `j`
#include <ft/fighter.h>
#include <ft/ftmain.h>
#include <it/item.h>
#include <mp/mpcommon.h>
#define RMX_HIT_HEADER
#include "rmx.h"

extern sb32 gFTMainIsDamageDetect[4];
extern sb32 gFTMainIsAttackDetect[4];
extern void gmCollisionGetFighterPartsWorldPosition(DObj *dobj, Vec3f *pos);
extern GObj *itManagerMakeItemSetupCommon(GObj *parent_gobj, s32 kind, Vec3f *pos, Vec3f *vel, u32 flags);
extern s32 rmxGlobalGetRandomIntSafe(s32 max);
extern s32 rmxPokemonAnnouncerToggle(void);
extern u64 rmxPokemonAnnouncerMain(s32 mode, s32 count, void *table);

static void rmxCreateFood(FTStruct *fp)
{
    Vec3f pos;
    Vec3f vel;
    Vec3f * volatile pvel = &vel;
    s32 kind;
    GObj *item_gobj;

    pos.x = 0.0F;
    pos.y = 0.0F;
    pos.z = 0.0F;
    RMX_HIT_FOOD_POS();
    pos.z = 0.0F;

    pvel->x = 0.0F;
    pvel->y = 30.0F;
    pvel->z = 0.0F;

    kind = (rmxGlobalGetRandomIntSafe(100) == 0) ? 0x04 : 0x36;
    item_gobj = itManagerMakeItemSetupCommon(NULL, kind, &pos, pvel, 1);

    if (item_gobj != NULL)
    {
        mpCommonRunItemCollisionDefault(item_gobj, fp->coll_data.p_translate, &fp->coll_data);
        func_800269C0_275C0(0x524);
    }
}

void rmxHP_ftMainSetHitInteractStats(FTStruct *fp, u32 attack_group_id, GObj *victim_gobj, s32 attack_type, u32 victim_group_id, sb32 ignore_damage_or_hit)
{
    s32 i, j;
    s32 fkind;
    s32 status_id;

    // 1. Item.Basketball.multiply_player_hitlag_
    if ((victim_gobj != NULL) && (victim_gobj->id == 0x3F5))
    {
        RMX_HIT_ITEM();
        if ((ip != NULL) && (RMX_HIT_KIND() == 0x40) && (RMX_HIT_FIRE() != 0))
        {
            RMX_HIT_HITLAG();
        }
    }

    // 2. Wario.body_slam_recoil_ (+ _create_food)
    fkind = fp->fkind;
    if (fkind == 0x21)
    {
        status_id = fp->status_id;
        if ((status_id == 0xDF) || (status_id == 0xE0))
        {
            if ((attack_type == 0) || (attack_type == 1))
            {
                RMX_HIT_RECOIL() = 1;
            }
            else if (attack_type == 3)
            {
                if (RMX_HIT_SHOULDER() != 2)
                {
                    RMX_HIT_RECOIL() = 1;
                }
            }
        }
    }
    else if (fkind == 0x3E)
    {
        if (fp->status_id == 0xF1)
        {
            RMX_HIT_RECOIL() = 1;
        }
    }
    else if (fkind == 0x44)
    {
        if (fp->status_id == 0xF0)
        {
            RMX_HIT_RECOIL() = 1;
        }
    }
    else if (fkind == 0x46)
    {
        status_id = fp->status_id;
        if ((status_id == 0xEB) || (status_id == 0xEE))
        {
            if (attack_type == 0)
            {
                rmxCreateFood(fp);
            }
        }
    }
    else if ((fkind == 0x08) || (fkind == 0x30))
    {
        status_id = fp->status_id;
        if ((status_id == 0x1A7) || (status_id == 0x1AA))
        {
            if (attack_type == 0)
            {
                rmxCreateFood(fp);
            }
        }
        else if ((status_id == 0x138) || (status_id == 0x139))
        {
            if ((attack_type == 0) || (attack_type == 1))
            {
                RMX_HIT_RECOIL() = 1;
            }
            else if (attack_type == 3)
            {
                if (RMX_HIT_KIRBY() != 2)
                {
                    RMX_HIT_RECOIL() = 1;
                }
            }
        }
    }

    // 3. PokemonAnnouncer.clang_announcement_
    if ((rmxPokemonAnnouncerToggle() == 0) && (attack_type == nGMHitTypeAttack))
    {
        RMX_HIT_CLANG();
        if (RMX_HIT_SPENT() == 0)
        {
            union {
                u64 q;
                struct { u32 v0; u32 v1; } r;
            } res;
            res.q = rmxPokemonAnnouncerMain(3, 1, entry);
            if (res.r.v0 == 0)
            {
                func_800269C0_275C0(res.r.v1);
            }
        }
    }

    // Vanilla body
    for (i = 0; i < ARRAY_COUNT(fp->attack_colls); i++)
    {
        if (i == ARRAY_COUNT(fp->attack_colls));

        if ((fp->attack_colls[i].attack_state != nGMAttackStateOff) && (attack_group_id == fp->attack_colls[i].group_id))
        {
            for (j = 0; j < ARRAY_COUNT(fp->attack_colls[i].attack_records); j++)
            {
                if (victim_gobj == fp->attack_colls[i].attack_records[j].victim_gobj)
                {
                    switch (attack_type)
                    {
                    case nGMHitTypeDamage:
                        fp->attack_colls[i].attack_records[j].victim_flags.is_interact_hurt = TRUE;
                        break;

                    case nGMHitTypeShield:
                        fp->attack_colls[i].attack_records[j].victim_flags.is_interact_shield = TRUE;
                        break;

                    case nGMHitTypeAttack:
                        fp->attack_colls[i].attack_records[j].victim_flags.group_id = victim_group_id;
                        break;

                    default:
                        break;
                    }
                    break;
                }
            }
            if (j == ARRAY_COUNT(fp->attack_colls[i].attack_records))
            {
                for (j = 0; j < ARRAY_COUNT(fp->attack_colls[i].attack_records); j++)
                {
                    if (fp->attack_colls[i].attack_records[j].victim_gobj == NULL) break;
                }
                if (j == ARRAY_COUNT(fp->attack_colls[i].attack_records)) j = 0;

                fp->attack_colls[i].attack_records[j].victim_gobj = victim_gobj;

                switch (attack_type)
                {
                case nGMHitTypeDamage:
                    fp->attack_colls[i].attack_records[j].victim_flags.is_interact_hurt = TRUE;
                    break;

                case nGMHitTypeShield:
                    fp->attack_colls[i].attack_records[j].victim_flags.is_interact_shield = TRUE;
                    break;

                case nGMHitTypeAttack:
                    fp->attack_colls[i].attack_records[j].victim_flags.group_id = victim_group_id;
                    break;

                default:
                    break;
                }
            }
            if (ignore_damage_or_hit == 0)
            {
                gFTMainIsDamageDetect[i] = FALSE;
            }
            else gFTMainIsAttackDetect[i] = FALSE;
        }
    }
}
