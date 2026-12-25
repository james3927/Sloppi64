/* SRD twin of src/remix/hook-parents/ftMainUpdateDamageStatWeapon.c (written by make_twin.py).
 * source-sha256-lf: ed9bc16f4215a55b4a47b0ee980f02f513600118323e190974c1db33fd08f414
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainUpdateDamageStatWeapon -> BSR's ftMainUpdateDamageStatWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
/* Projectile damage and Japan.japanese_sfx_projectile_ (Japan.asm). */
#include <ft/fighter.h>
#include <wp/weapon.h>
#include <sc/scene.h>
#include "rmx.h"

extern alSoundEffect *RMX_XN(func_800269C0_275C0)(u32 fgm_id);
extern s32 sFTMainHitLogID;
extern FTHitLog sFTMainHitLogs[10];
extern FTStruct *sFTManagerStructsAllocBuf;
extern u32 rmxToggleEntryJapaneseSounds[];
extern u8 rmxCharacterSoundTypeTable[];

static s32 projectileHitSound(WPStruct *wp, s32 fgm_id)
{
    s32 diff;
    u32 toggle;
    FTStruct *owner;
    FTStruct *link;

    if (fgm_id == 0x28) diff = 0x6B;
    else if (fgm_id == 0x26) diff = 0x6C;
    else if (fgm_id == 0x25) diff = 0x6C;
    else if (fgm_id == 0x22) diff = 0x6E;
    else if (fgm_id == 0x20) diff = 0x6F;
    else if (fgm_id == 0x1F) diff = 0x6F;
    else return fgm_id;

    toggle = rmxToggleEntryJapaneseSounds[1];
    if (toggle == 1)
    {
        return fgm_id + diff;
    }
    if (toggle == 2 || wp->owner_gobj == NULL)
    {
        return fgm_id;
    }

    /* An owner can be a non-fighter. Only read its kind after finding it
     * in the fighter allocation list. The hook indexes by the low byte. */
    owner = ftGetStruct(wp->owner_gobj);
    if (owner != NULL)
    {
        for (link = sFTManagerStructsAllocBuf; link != NULL; link = link->next)
        {
            if (link == owner)
            {
                if (rmxCharacterSoundTypeTable[RMX_IX(owner, 0x0B, fkind, 0)] == 1)
                {
                    return fgm_id + diff;
                }
                break;
            }
        }
    }
    return fgm_id;
}

void rmxHP_ftMainUpdateDamageStatWeapon(WPStruct *wp, WPAttackColl *wp_attack_coll, s32 wp_attack_id,
                                        FTStruct *fp, FTDamageColl *damage_coll, GObj *weapon_gobj, GObj *fighter_gobj)
{
    s32 temp_damage;
    s32 damage;
    FTHitLog *hitlog;

    temp_damage = wpMainGetStaledDamage(wp);
    wpProcessUpdateHitInteractStats(wp, wp_attack_coll, fighter_gobj,
                                    wp_attack_coll->can_rehit_fighter ? nGMHitTypeDamageRehit : nGMHitTypeDamage, 0);
    damage = ftParamGetCapturedDamage(fp, temp_damage);

    if (wp_attack_coll->can_rehit_fighter)
    {
        if (wp->hit_refresh_damage < damage)
        {
            wp->hit_refresh_damage = damage;
        }
    }
    else if (wp->hit_normal_damage < damage)
    {
        wp->hit_normal_damage = damage;
    }

    if (fp->special_hitstatus == nGMHitStatusNormal &&
        fp->star_hitstatus == nGMHitStatusNormal &&
        fp->hitstatus == nGMHitStatusNormal &&
        damage_coll->hitstatus == nGMHitStatusNormal &&
        ftMainCheckGetUpdateDamage(fp, &damage) != FALSE)
    {
        if (sFTMainHitLogID < ARRAY_COUNT(sFTMainHitLogs))
        {
            hitlog = &sFTMainHitLogs[sFTMainHitLogID];
            hitlog->attacker_object_class = nFTHitLogObjectWeapon;
            hitlog->attack_coll = wp_attack_coll;
            hitlog->attack_id = wp_attack_id;
            hitlog->attacker_gobj = weapon_gobj;
            hitlog->damage_coll = damage_coll;
            hitlog->attacker_player = wp->player;
            hitlog->attacker_player_num = wp->player_num;
            sFTMainHitLogID++;
        }
        ftParamUpdatePlayerBattleStats(wp->player, fp->player, damage);
        ftParamUpdateStaleQueue(wp->player, fp->player, wp_attack_coll->motion_attack_id, wp_attack_coll->motion_count);
    }

    func_800269C0_275C0(projectileHitSound(wp, wp_attack_coll->fgm_id));
}
