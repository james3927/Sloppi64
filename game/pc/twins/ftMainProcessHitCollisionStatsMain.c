/* SRD twin of src/remix/hook-parents/ftMainProcessHitCollisionStatsMain.c (written by make_twin.py).
 * source-sha256-lf: bfe3e425733a5f1c68722e439b0047e5e985038df202726bbae300d8afb58af0
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainProcessHitCollisionStatsMain -> BSR's ftMainProcessHitCollisionStatsMain through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftMainProcessHitCollisionStatsMain (vanilla 0x800E3EBC, ovl2, ROM 0x05F6BC, 2484 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftmain.c, with all Remix 2.0.1 patches folded in:
//
//   0x800E3F14  Hazards.track_hit_object_ (src/Hazards.asm), fragment 0x8048C400, 44 bytes.
//               Before the hitlog loop (when sFTMainHitLogID > 0), stores sFTMainHitLogs[0].attacker_gobj
//               into Hazards.object_hit_by_table[this_fp->player].
//   0x800E3F64  Stamina.stamina_knockback_ (src/Stamina.asm), fragment 0x8050CFD4, 64 bytes.
//               In Fighter case: uses percent = 20 instead of this_fp->percent_damage when on VS battle
//               screen (0x16) and Stamina mode (game_rules == 5).
//   0x800E3F70  Rage.direct_attack (src/Rage.asm), fragment 0x8051386C, 48 bytes.
//               In Fighter case: when Toggles.entry_rage[1] != 0, stores attacker_fp->percent_damage
//               into Rage.attacker_damage_percent.
//   0x800E3F88  Size.adjust_player_weight_1 (src/Size.asm), fragment 0x80505798, 124 bytes.
//               In Fighter case: scales attr->weight by (1.0F + Size.weight_multiplier * (Size.multiplier_table[port] - 1.0F)).
//   0x800E3FC4..0x800E3FF0  Damage.extend_on_hit_gfx_ (src/Damage.asm:39), inline jump table dispatch via
//               Damage.on_hit_gfx.table (0x8050A150): adds Shadow (7 -> GFX.current_gfx_id = 0x6C then Fire),
//               Stun (8 -> Electric), Flashbang (12 -> Electric); other extended elements use Normal.
//   0x800E40FC  Rage.projectile_attack (src/Rage.asm), fragment 0x8051389C, 84 bytes.
//               Note: overwrites 0x800E4100 (Stamina.stamina_knockback_projectile_) with nop and returns to
//               0x800E4104, so Stamina does not override percent on weapons in 2.0.1. When Toggles.entry_rage[1] != 0
//               and wp->owner_gobj != NULL && wp->owner_gobj->id == 0x3E8, stores owner's percent_damage into
//               Rage.attacker_damage_percent.
//   0x800E4120  Size.adjust_player_weight_2 (src/Size.asm), fragment 0x80505814, 124 bytes (Weapon case weight scale).
//   0x800E4224  Stamina.stamina_knockback_item_ (src/Stamina.asm), fragment 0x8050D014, 56 bytes (Item case percent=20).
//   0x800E4244  Size.adjust_player_weight_3 (src/Size.asm), fragment 0x80505890, 124 bytes (Item case weight scale).
//   0x800E446C  Command.hitbox_direction_.apply_direction_ (src/Command.asm), fragment 0x804702DC, 120 bytes.
//               In Fighter post-loop: overrides this_fp->damage_lr from hitbox_dir_table[attacker_port][hitbox_id]:
//               2 -> attacker_fp->lr, 1 -> attacker_fp->lr ^ -2, else keep vanilla.
//   0x800E44EC  Item.WaddleDoo.beam_knockback_direction_fix (src/items/WaddleDoo.asm), fragment 0x8044D088, 64 bytes.
//               In Weapon post-loop: when wp->kind == 39 (0x27), compares (f32)wp->lr against 0.5F instead of
//               wp->physics.vel_air.x against 5.0F for damage_lr.
//
// Remix `j`/`jal` into [0x800E3EBC, 0x800E4870): only the folded fragments' own returns. Zero external interior jumps.
#include <ft/fighter.h>
#include <wp/weapon.h>
#include <it/item.h>
#include <gr/ground.h>
#include <sc/scene.h>
#define RMX_HC_HEADER
#include "rmx.h"

extern s32 sFTMainHitLogID;
extern FTHitLog sFTMainHitLogs[];

RMX_HC_TRACK_DECL();         // Hazards.object_hit_by_table
extern u32 rmxToggleEntryRage[];                   // Toggles.entry_rage ([1] != 0 => rage on)
extern s32 rmxRageAttackerDamagePercent;           // Rage.attacker_damage_percent
extern f32 rmxSizeMultiplierTable[];               // Size.multiplier_table
extern f32 rmxSizeWeightMultiplier;                // Size.weight_multiplier
RMX_HC_GFX_DECL();                     // GFX.current_gfx_id
extern u32 rmxDamageOnHitGfxTable[];               // Damage.on_hit_gfx.table (16 jump targets by element)
RMX_HC_SLASH_DECL();               // Damage.create_slash_gfx_ (0x8050A134, table word)
RMX_HC_SHADOW_DECL();              // Damage.create_shadow_gfx_ (0x8050A13C, table word)
extern u32 *rmxCommandHitboxDirTable[];            // Command.hitbox_direction_.apply_direction_.hitbox_dir_table

#define RMX_SCREEN_VS_BATTLE       0x16
#define RMX_STAMINA_MODE           5
#define RMX_STAMINA_KB_PERCENT     20
#define RMX_ARM_GFX_FIRE           0x800E3FF4
#define RMX_ARM_GFX_ELECTRIC       0x800E4004
#define RMX_ARM_GFX_COIN           0x800E4014
#define RMX_GFX_SHADOW_CROSS       0x6C
#define RMX_HITBOX_STRUCT_BASE     0x294
#define RMX_HITBOX_STRUCT_SIZE     0xC4
#define RMX_WPKIND_WADDLE_DOO_BEAM 39

// 0x800E3EBC
void rmxHP_ftMainProcessHitCollisionStatsMain(GObj *fighter_gobj)
{
    FTStruct *this_fp = ftGetStruct(fighter_gobj);
    FTStruct *attacker_fp;
    WPStruct *wp;
    ITStruct *ip;
    FTAttributes *attr = this_fp->attr;
    FTHitLog *hitlog;
    s32 i, j;
    f32 knockback_temp;
    f32 knockback;
    FTAttackColl *ft_attack_coll;
    WPAttackColl *wp_attack_coll;
    ITAttackColl *it_attack_coll;
    GRAttackColl *gr_attack_coll;
    Vec3f pos;
    s32 damage;
    u8 gr_handicap;
    GObj *attacker_gobj;
    s32 damage_lr;
    s32 percent;
    f32 scale_delta;
    f32 weight_factor;
    f32 adj_weight;
    GObj *owner;
    u32 hitbox_id;
    u32 dir_override;
    f32 wp_vel_x;
    f32 wp_vel_thresh;
    u32 gfx_arm;

    knockback = -1.0F;

    if (sFTMainHitLogID > 0)
    {
        // Hazards.track_hit_object_ (0x8048C400)
        RMX_HC_TRACK();
    }

    for (i = 0; i < sFTMainHitLogID; i++)
    {
        hitlog = &sFTMainHitLogs[i];

        switch (hitlog->attacker_object_class)
        {
        case nFTHitLogObjectFighter:
            ft_attack_coll = hitlog->attack_coll;
            attacker_fp = ftGetStruct(hitlog->attacker_gobj);

            // Stamina.stamina_knockback_ (0x8050CFD4)
            if ((gSCManagerSceneData.scene_curr == RMX_SCREEN_VS_BATTLE) &&
                (gSCManagerTransferBattleState.game_rules == RMX_STAMINA_MODE))
            {
                percent = RMX_STAMINA_KB_PERCENT;
            }
            else percent = this_fp->percent_damage;

            // Rage.direct_attack (0x8051386C)
            if (rmxToggleEntryRage[1] != 0)
            {
                rmxRageAttackerDamagePercent = attacker_fp->percent_damage;
            }

            // Size.adjust_player_weight_1 (0x80505798)
            scale_delta = rmxSizeMultiplierTable[this_fp->player] - 1.0F;
            weight_factor = 1.0F + (rmxSizeWeightMultiplier * scale_delta);
            adj_weight = attr->weight * weight_factor;

            knockback_temp = ftParamGetCommonKnockback
            (
                percent,
                this_fp->damage_queue,
                ft_attack_coll->damage,
                ft_attack_coll->knockback_weight,
                ft_attack_coll->knockback_scale,
                ft_attack_coll->knockback_base,
                adj_weight,
                attacker_fp->handicap,
                this_fp->handicap
            );

            gmCollisionGetFighterAttackDamagePosition(&pos, ft_attack_coll, hitlog->damage_coll);

            // Damage.extend_on_hit_gfx_ (0x800E3FC4 + Damage.on_hit_gfx.table 0x8050A150)
            gfx_arm = rmxDamageOnHitGfxTable[ft_attack_coll->element];

            if (gfx_arm == (u32)rmxDamageCreateShadowGfx)
            {
                RMX_HC_SHADOW();
                efManagerDamageFireMakeEffect(&pos, ft_attack_coll->damage);
            }
            else if (gfx_arm == RMX_ARM_GFX_FIRE)
            {
                efManagerDamageFireMakeEffect(&pos, ft_attack_coll->damage);
            }
            else if (gfx_arm == RMX_ARM_GFX_ELECTRIC)
            {
                efManagerDamageElectricMakeEffect(&pos, ft_attack_coll->damage);
            }
            else if (gfx_arm == RMX_ARM_GFX_COIN)
            {
                efManagerDamageCoinMakeEffect(&pos);
            }
            else if (gfx_arm == (u32)rmxDamageCreateSlashGfx)
            {
                efManagerDamageSlashMakeEffect(&pos, ft_attack_coll->damage, gmCollisionGetDamageSlashRotation(attacker_fp, ft_attack_coll));
            }
            else
            {
                if (knockback_temp < 180.0F)
                {
                    efManagerDamageNormalLightMakeEffect(&pos, hitlog->attacker_player, ft_attack_coll->damage, 0);
                }
                else efManagerDamageNormalHeavyMakeEffect(&pos, hitlog->attacker_player, ft_attack_coll->damage);

                if (ft_attack_coll->fgm_level > 0)
                {
                    efManagerDamageSpawnOrbsRandomMakeEffect(&pos);

                    switch (this_fp->attr->is_metallic)
                    {
                    case FALSE:
                        efManagerDamageSpawnSparksRandomMakeEffect(&pos, this_fp->lr);
                        break;

                    case TRUE:
                        efManagerDamageSpawnMDustRandomMakeEffect(&pos, this_fp->lr);
                        break;
                    }
                }
            }
            break;

        case nFTHitLogObjectWeapon:
            wp_attack_coll = hitlog->attack_coll;
            wp = wpGetStruct(hitlog->attacker_gobj);
            damage = wpMainGetStaledDamage(wp);

            // Rage.projectile_attack (0x8051389C)
            if (rmxToggleEntryRage[1] != 0)
            {
                owner = wp->owner_gobj;
                if ((owner != NULL) && (owner->id == nGCCommonKindFighter))
                {
                    rmxRageAttackerDamagePercent = ftGetStruct(owner)->percent_damage;
                }
            }

            // Size.adjust_player_weight_2 (0x80505814)
            scale_delta = rmxSizeMultiplierTable[this_fp->player] - 1.0F;
            weight_factor = 1.0F + (rmxSizeWeightMultiplier * scale_delta);
            adj_weight = attr->weight * weight_factor;

            knockback_temp = ftParamGetCommonKnockback
            (
                this_fp->percent_damage,
                this_fp->damage_queue,
                damage,
                wp_attack_coll->knockback_weight,
                wp_attack_coll->knockback_scale,
                wp_attack_coll->knockback_base,
                adj_weight,
                wp->handicap,
                this_fp->handicap
            );

            if (wp->is_hitlag_victim)
            {
                gmCollisionGetWeaponAttackFighterDamagePosition(&pos, wp_attack_coll, hitlog->attack_id, hitlog->damage_coll);

                switch (wp_attack_coll->element)
                {
                case nGMHitElementFire:
                    efManagerDamageFireMakeEffect(&pos, damage);
                    break;

                case nGMHitElementElectric:
                    efManagerDamageElectricMakeEffect(&pos, damage);
                    break;

                case nGMHitElementCoin:
                    efManagerDamageCoinMakeEffect(&pos);
                    break;

                default:
                    if (knockback_temp < 180.0F)
                    {
                        efManagerDamageNormalLightMakeEffect(&pos, hitlog->attacker_player, damage, NULL);
                    }
                    else efManagerDamageNormalHeavyMakeEffect(&pos, hitlog->attacker_player, damage);
                    break;
                }
            }
            break;

        case nFTHitLogObjectItem:
            it_attack_coll = hitlog->attack_coll;
            ip = itGetStruct(hitlog->attacker_gobj);

            damage = itMainGetDamageOutput(ip);

            // Stamina.stamina_knockback_item_ (0x8050D014)
            if ((gSCManagerSceneData.scene_curr == RMX_SCREEN_VS_BATTLE) &&
                (gSCManagerTransferBattleState.game_rules == RMX_STAMINA_MODE))
            {
                percent = RMX_STAMINA_KB_PERCENT;
            }
            else percent = this_fp->percent_damage;

            // Size.adjust_player_weight_3 (0x80505890)
            scale_delta = rmxSizeMultiplierTable[this_fp->player] - 1.0F;
            weight_factor = 1.0F + (rmxSizeWeightMultiplier * scale_delta);
            adj_weight = attr->weight * weight_factor;

            knockback_temp = ftParamGetCommonKnockback
            (
                percent,
                this_fp->damage_queue,
                damage,
                it_attack_coll->knockback_weight,
                it_attack_coll->knockback_scale,
                it_attack_coll->knockback_base,
                adj_weight,
                ip->handicap,
                this_fp->handicap
            );

            if (ip->is_hitlag_victim)
            {
                gmCollisionGetItemAttackFighterDamagePosition(&pos, it_attack_coll, hitlog->attack_id, hitlog->damage_coll);

                switch (it_attack_coll->element)
                {
                case nGMHitElementFire:
                    efManagerDamageFireMakeEffect(&pos, damage);
                    break;

                case nGMHitElementElectric:
                    efManagerDamageElectricMakeEffect(&pos, damage);
                    break;

                case nGMHitElementCoin:
                    efManagerDamageCoinMakeEffect(&pos);
                    break;

                default:
                    if (knockback_temp < 180.0F)
                    {
                        efManagerDamageNormalLightMakeEffect(&pos, hitlog->attacker_player, damage, NULL);
                    }
                    else efManagerDamageNormalHeavyMakeEffect(&pos, hitlog->attacker_player, damage);
                    break;
                }
            }
            break;

        case nFTHitLogObjectGround:
            gr_attack_coll = hitlog->attack_coll;

            if (gr_attack_coll->kind == nGMHitEnvironmentPowerBlock)
            {
                gr_handicap = itGetStruct(hitlog->attacker_gobj)->damage_handicap;
            }
            else gr_handicap = 9;

            knockback_temp = ftParamGetCommonKnockback
            (
                this_fp->percent_damage,
                this_fp->damage_queue,
                gr_attack_coll->damage,
                gr_attack_coll->knockback_weight,
                gr_attack_coll->knockback_scale,
                gr_attack_coll->knockback_base,
                attr->weight,
                gr_handicap,
                this_fp->handicap
            );
            break;

        default:
            break;
        }
        if (knockback < knockback_temp)
        {
            knockback = knockback_temp;

            j = i;
        }
    }
    hitlog = &sFTMainHitLogs[j];
    attacker_gobj = hitlog->attacker_gobj;

    switch (hitlog->attacker_object_class)
    {
    case nFTHitLogObjectFighter:
        ft_attack_coll = hitlog->attack_coll;
        attacker_fp = ftGetStruct(attacker_gobj);
        this_fp->damage_angle = ft_attack_coll->angle;
        this_fp->damage_element = ft_attack_coll->element;

        this_fp->damage_lr = (DObjGetStruct(fighter_gobj)->translate.vec.f.x < DObjGetStruct(attacker_gobj)->translate.vec.f.x) ? +1 : -1;

        // Command.hitbox_direction_.apply_direction_ (0x804702DC)
        hitbox_id = RMX_HC_INDEX();
        dir_override = RMX_HC_DIRECTION();
        if (dir_override != 0)
        {
            if (dir_override == 2)
            {
                this_fp->damage_lr = attacker_fp->lr;
            }
            else if (dir_override == 1)
            {
                this_fp->damage_lr = attacker_fp->lr ^ -2;
            }
        }

        RMX_HC_EVENT();

        this_fp->damage_joint_id = hitlog->damage_coll->joint_id;
        this_fp->damage_index = hitlog->damage_coll->placement;

        if (this_fp->damage_element == nGMHitElementElectric)
        {
            attacker_fp->hitlag_mul = 1.5F;
        }
        break;

    case nFTHitLogObjectWeapon:
        wp_attack_coll = hitlog->attack_coll;
        wp = wpGetStruct(attacker_gobj);
        this_fp->damage_angle = wp_attack_coll->angle;
        this_fp->damage_element = wp_attack_coll->element;

        // Item.WaddleDoo.beam_knockback_direction_fix (0x8044D088)
        if (wp->kind == RMX_WPKIND_WADDLE_DOO_BEAM)
        {
            wp_vel_x = (f32)wp->lr;
            wp_vel_thresh = 0.5F;
        }
        else
        {
            wp_vel_x = wp->physics.vel_air.x;
            wp_vel_thresh = 5.0F;
        }

        if (ABSF(wp_vel_x) < wp_vel_thresh)
        {
            this_fp->damage_lr = damage_lr = (DObjGetStruct(fighter_gobj)->translate.vec.f.x < DObjGetStruct(attacker_gobj)->translate.vec.f.x) ? +1 : -1;
        }
        else
        {
            damage_lr = (wp_vel_x < 0.0F) ? +1 : -1;

            this_fp->damage_lr = damage_lr;
        }
        if (this_fp->player == hitlog->attacker_player)
        {
            this_fp->damage_player_num = 0;

            ftParamUpdate1PGameDamageStats(this_fp, GMCOMMON_PLAYERS_MAX, hitlog->attacker_object_class, wp->kind, 0, 0);
        }
        else
        {
            this_fp->damage_player_num = hitlog->attacker_player_num;

            ftParamUpdate1PGameDamageStats(this_fp, hitlog->attacker_player, hitlog->attacker_object_class, wp->kind, wp_attack_coll->stat_flags.halfword, wp_attack_coll->stat_count);
        }
        this_fp->damage_joint_id = hitlog->damage_coll->joint_id;
        this_fp->damage_index = hitlog->damage_coll->placement;

        ftMainGetBumperDamageAngle(fighter_gobj, attacker_gobj);
        break;

    case nFTHitLogObjectItem:
        it_attack_coll = hitlog->attack_coll;
        ip = itGetStruct(attacker_gobj);

        this_fp->damage_angle = it_attack_coll->angle;
        this_fp->damage_element = it_attack_coll->element;

        if (ABSF(ip->physics.vel_air.x) < 5.0F)
        {
            this_fp->damage_lr = damage_lr = (DObjGetStruct(fighter_gobj)->translate.vec.f.x < DObjGetStruct(attacker_gobj)->translate.vec.f.x) ? +1 : -1;
        }
        else
        {
            damage_lr = (ip->physics.vel_air.x < 0) ? +1 : -1;

            this_fp->damage_lr = damage_lr;
        }

        if (this_fp->player == hitlog->attacker_player)
        {
            this_fp->damage_player_num = 0;

            ftParamUpdate1PGameDamageStats(this_fp, GMCOMMON_PLAYERS_MAX, hitlog->attacker_object_class, ip->kind, 0, 0);
        }
        else
        {
            this_fp->damage_player_num = hitlog->attacker_player_num;
            ftParamUpdate1PGameDamageStats(this_fp, hitlog->attacker_player, hitlog->attacker_object_class, ip->kind, it_attack_coll->stat_flags.halfword, it_attack_coll->stat_count);
        }
        this_fp->damage_joint_id = hitlog->damage_coll->joint_id;
        this_fp->damage_index = hitlog->damage_coll->placement;

        ftMainGetBumperDamageAngle(fighter_gobj, attacker_gobj);
        break;

    case nFTHitLogObjectGround:
        gr_attack_coll = hitlog->attack_coll;

        this_fp->damage_angle = gr_attack_coll->angle;
        this_fp->damage_element = gr_attack_coll->element;

        this_fp->damage_lr = this_fp->lr;

        switch (gr_attack_coll->kind)
        {
        case nGMHitEnvironmentAcid:
            this_fp->damage_player_num = 0;

            if (this_fp->damage_player == -1)
            {
                this_fp->damage_player = GMCOMMON_PLAYERS_MAX;
            }
            ftParamUpdate1PGameDamageStats(this_fp, this_fp->damage_player, hitlog->attacker_object_class, gr_attack_coll->kind, 0, 0);
            break;

        case nGMHitEnvironmentPowerBlock:
            ip = itGetStruct(attacker_gobj);

            this_fp->damage_player_num = ip->damage_player_num;

            ftParamUpdate1PGameDamageStats(this_fp, ip->damage_port, hitlog->attacker_object_class, gr_attack_coll->kind, 0, 0);

            break;

        default:
            this_fp->damage_player_num = 0;

            ftParamUpdate1PGameDamageStats(this_fp, GMCOMMON_PLAYERS_MAX, hitlog->attacker_object_class, gr_attack_coll->kind, 0, 0);
            break;
        }
        this_fp->damage_joint_id = 0;
        this_fp->damage_index = 0;

        break;

    default:
        break;
    }
    this_fp->damage_knockback = knockback;

    if (this_fp->damage_element == nGMHitElementElectric)
    {
        this_fp->hitlag_mul = 1.5F;
    }
}
