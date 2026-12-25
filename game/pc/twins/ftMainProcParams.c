/* SRD twin of src/remix/hook-parents/ftMainProcParams.c (written by make_twin.py).
 * source-sha256-lf: 8fd005f78cd8532b74a66faac69d58853f442a1f2a10b34f8a7b85aa8cd1def8
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainProcParams -> BSR's ftMainProcParams through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftMainProcParams (vanilla 0x800E61EC, ovl2, ROM 0x0619EC, 2,008 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftmain.c, with the twelve Remix 2.0.1 patch words inside it folded in:
//
//   0x800E6324  Size.passive_armor_                     (Size.asm:129)          jal; Stamina.stamina_armor_fix_ (Stamina.asm:1474) inside
//   0x800E638C  SinglePlayerModes.master_hand_          (SinglePlayerModes.asm:2405) Remix 1P Giga Bowser takes the Master Hand damage path
//   0x800E64D8  PerfectShield.shield_stun_action_change_skip (PerfectShield.asm:24) Perfect Shield toggle: no shield stun on ShieldOn
//   0x800E651C  CrashNSP.shield_hitlag_patch_           (Crash/CrashSpecial.asm:912) Crash / Kirby-Crash blocked NSP: no shield-push lag
//   0x800E663C  Reflect.extend_reflect_types            (Reflect.asm:562)       custom reflect kind (lo half 3) runs custom_reflect_table[hi half]
//   0x800E6690  Parry.apply_attacker_extra_hitlag       (Parry.asm:625)         Parry toggle: +14 hitlag for a parried attacker
//   0x800E6740  SwordTrail.initial_setup_               (SwordTrail.asm:137)    custom sword trail ids 2..22 use the Link trail path
//   0x800E6768  LinkShared.sword_trail_fix_             (linkshared.asm:556)    Link trail also for YLINK, ELINK, JLINK
//   0x800E67F4  SwordTrail.axis_setup_                  (SwordTrail.asm:189)    custom trails pick the rotation row (axis)
//   0x800E67FC/0x800E6814/0x800E682C  SwordTrail.axis_setup_ inline: lwc1 f18/f4/f6 0/4/8(t2) instead of 0x70/0x74/0x78(v1)
//
// Live-in registers: none from the caller. Every register the fragments read and do not set is set by this function
// first: s0 = fp, t3 = fp->special_coll (0x800E6620), t8 = fp->fkind and at = 5 (0x800E6760/64), a1 = is_itemswing,
// v0 = the ftParamGetHitLag result, v1 = joint->user_data (0x800E6780), f0 = fp->damage_knockback as loaded at
// 0x800E62D0, and the frame slots 0x24/0x98/0xA0(sp) (ra, damage, fighter_gobj).
#include <ft/fighter.h>
#include <wp/weapon.h>
#include <it/item.h>
#include <gr/ground.h>
#include <sc/scene.h>
#include <sys/controller.h>
#define RMX_FPR_HEADER
#include "rmx.h"

#ifndef PORT
extern alSoundEffect* func_800269C0_275C0(u16);
#endif
extern void func_ovl0_800C9A38();

// Remix data and C-ABI routines (bound by the manifest's data_syms)
#ifndef PORT
typedef struct RMXSwordTrail
{
    u16 character;      // 0xFFFF = any
    u8 model_part;
    u8 axis;            // 0 x, 1 y, 2 z: row of the part's matrix
    u32 colour_1;
    u32 colour_2;
    f32 start_pos;
    f32 end_pos;

} RMXSwordTrail;

extern u32 rmxSinglePlayerModeFlag;                      // SinglePlayerModes.singleplayer_mode_flag
extern f32 rmxSizeMultiplierTable[];                     // Size.multiplier_table, by port
extern s32 rmxStaminaTotalHP;                            // Stamina.TOTAL_HP
extern u32 rmxToggleEntryPerfectShield[];                // Toggles.entry_perfect_shield; [1] = current value
extern u32 rmxToggleEntryParry[];                        // Toggles.entry_parry; [1] = current value
extern u8 rmxParryIsHitParry[];                          // Parry.is_hit_parry, by port
extern void (*rmxReflectCustomTable[])(GObj*);           // Reflect.custom_reflect_table
extern RMXSwordTrail *rmxSwordTrailTable[];              // SwordTrail.sword_trail_table (slots 0, 1 unused)
extern void rmxPerfectShieldFighterGfx(GObj *fighter_gobj); // PerfectShield.fighter_gfx (saves all registers)

#endif
// vanilla globals the Remix code reads by address (resolved via decomp_syms, no raw 0x8xxxxxxx)
#define RMX_SCENE_CURR       (gSCManagerSceneData.scene_curr)         // Global.current_screen (0x800A4AD0)
#define RMX_VS_MODE          (gSCManagerTransferBattleState.game_rules) // Stamina VS_MODE byte (0x800A4D0B)
#define RMX_SCENE_VS_BATTLE  0x16
#define RMX_VS_MODE_STAMINA  5

#define RMX_SP_MODE_REMIX_1P 4
#define RMX_FTKIND_JKIRBY    0x30
#define RMX_FTKIND_CRASH     0x48
#define RMX_FTKIND_GBOWSER   0x35
#define RMX_FTKIND_YLINK     0x1F
#define RMX_FTKIND_ELINK     0x23
#define RMX_FTKIND_JLINK     0x27
#define RMX_TEAM_1P_CPU      3
#define RMX_STATUS_SHIELDON  0x98                        // Action.ShieldOn
#define RMX_CRASH_NSPG_BLOCKED 0xE1
#define RMX_CRASH_NSPA_BLOCKED 0xE2
#define RMX_KIRBY_CRASH_NSPG_BLOCKED 0x1B0
#define RMX_KIRBY_CRASH_NSPA_BLOCKED 0x1B1
#define RMX_KIRBY_HAT_CRASH  0x2A
#define RMX_REFLECT_CUSTOM   3
#define RMX_SWORD_TRAIL_END  23                          // new_trail_count (21) + 2

// 0x800E61EC
void rmxHP_ftMainProcParams(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 damage;
    s32 status_id;
    f32 knockback_resist;
    f32 knockback_resist_passive;
    f32 knockback_resist_status;
    f32 knockback;
    sb32 is_shieldbreak;
    u32 hitlag_tics;
    sb32 is_knockback_paused;
    s32 element;

    damage = 0;
    is_shieldbreak = FALSE;
    status_id = fp->status_id;
    hitlag_tics = fp->hitlag_tics;
    RMX_FPR_AMMO();

    if (fp->unk_ft_0x7AC != 0)
    {
        fp->unk_ft_0x3C += fp->unk_ft_0x7AC;
    }
    if (!(fp->is_shield) && (fp->shield_health < 55))
    {
        fp->shield_heal_wait--;

        if (fp->shield_heal_wait == 0.0F)
        {
            fp->shield_health++;

            fp->shield_heal_wait = 10.0F;
        }
    }
    fp->shield_health -= fp->shield_damage_total;

    if (fp->shield_health <= 0)
    {
        fp->shield_health = (fp->fkind == nFTKindYoshi) ? 30 : 30;

        is_shieldbreak = TRUE;
    }
    knockback = fp->damage_knockback;                   // f0 at 0x800E62D0

    if (knockback != 0.0F)
    {
        if ((fp->status_id == nFTCommonStatusSquat) || (fp->status_id == nFTCommonStatusSquatWait))
        {
            fp->damage_knockback *= (2.0F / 3.0F);
        }
        if (fp->status_id == nFTCommonStatusTwister)
        {
            fp->damage_kind = nFTDamageKindColAnim;
        }
        // Size.passive_armor_ (Size.asm:129): `jal passive_armor_` replaces the f12/f0 loads at 0x800E6324.
        // It first calls Stamina.stamina_armor_fix_: in a VS stamina match, a fighter whose percent plus incoming
        // damage passes TOTAL_HP gets both resists 0, and the routine returns straight to 0x800E632C without the
        // `lwc1 f0, 0x7E0(s0)`, so the knockback used is the value loaded before the squat scaling.
#ifndef PORT
        if ((RMX_SCENE_CURR == RMX_SCENE_VS_BATTLE) && (RMX_VS_MODE == RMX_VS_MODE_STAMINA) &&
            (rmxStaminaTotalHP < (fp->damage_queue + fp->percent_damage)))
        {
            knockback_resist_status = 0.0F;
            knockback_resist_passive = 0.0F;
        }
        else
        {
#else
        {
#endif
            knockback_resist_passive = RMX_FPR_PASSIVE();

#ifndef PORT
            // c.le.s multiplier, 1.0 / bc1f _set_armor: a size multiplier above 1 adds 48 passive armour
            if (!(rmxSizeMultiplierTable[fp->player] <= 1.0F))
            {
                knockback_resist_passive += 48.0F;
            }
            knockback = fp->damage_knockback;
#endif
            knockback_resist_status = fp->knockback_resist_status;
        }
        if (knockback_resist_status < knockback_resist_passive)
        {
            knockback_resist = knockback_resist_passive;
        }
        else knockback_resist = knockback_resist_status;

        fp->damage_knockback = RMX_FPR_RESIST();

        if (fp->damage_knockback <= 0)
        {
            fp->damage_knockback = 0;
        }
        RMX_FPR_DAMAGE();

        if (fp->proc_trap != NULL)
        {
            fp->proc_trap(fighter_gobj);
        }
        // SinglePlayerModes.master_hand_ (SinglePlayerModes.asm:2405): in Remix 1P, the CPU Giga Bowser (team 3)
        // takes the Master Hand path at 0x800E6418
        if ((RMX_FPR_BOSS()) || (fp->fkind == nFTKindBoss))
        {
            ftCommonDamageSetDamageColAnim(fighter_gobj);
            ftBossCommonUpdateDamageStats(fighter_gobj);
        }
        else
        {
            switch (fp->damage_kind)
            {
            case nFTDamageKindNone:
                break;

            case nFTDamageKindStatus:
                ftParamStopVoiceRunProcDamage(fighter_gobj);
                ftCommonDamageGotoDamageStatus(fighter_gobj);
                break;

            case nFTDamageKindColAnim:
                ftCommonDamageSetDamageColAnim(fighter_gobj);
                break;

            case nFTDamageKindCatch:
                ftParamStopVoiceRunProcDamage(fighter_gobj);
                ftCommonDamageUpdateCatchResist(fighter_gobj);
                break;

            default:
                ftCommonDamageUpdateMain(fighter_gobj);
                break;
            }
        }
        damage = fp->damage_lag;
        is_knockback_paused = TRUE;

        ftParamSetDamageShuffle(fp, (fp->damage_element == nGMHitElementElectric) ? TRUE : FALSE, damage, status_id, fp->hitlag_mul);

        if ((s32)((fp->damage_queue * 0.75F) + 4.0F) > 0)
        {
            ftParamMakeRumble(fp, 0, (s32)((fp->damage_queue * 0.75F) + 4.0F));
        }
    }
    else if (fp->shield_damage != 0)
    {
        if (is_shieldbreak != FALSE)
        {
            ftCommonShieldBreakFlyCommonSetStatus(fighter_gobj);
        }
        // PerfectShield.shield_stun_action_change_skip (PerfectShield.asm:24): with the toggle on, a hit on
        // ShieldOn is a perfect shield: no hitlag, no shield damage, no shield stun
        else if (RMX_FPR_PERFECT())
        {
#ifndef PORT
            fp->hitlag_tics = 0;
            fp->shield_damage_total = 0;
            rmxPerfectShieldFighterGfx(fp->fighter_gobj);
            fp->shield_damage = 0;
#endif
        }
        else ftCommonGuardSetOffSetStatus(fighter_gobj);

        damage = fp->shield_damage;
    }
    else if (fp->attack_shield_push != 0)
    {
        if (fp->proc_shield != NULL)
        {
            fp->proc_shield(fighter_gobj);
        }
        if (fp->attack_rebound == 0)
        {
            // CrashNSP.shield_hitlag_patch_ (Crash/CrashSpecial.asm:912): t6 (the damage) = 0 for Crash's blocked
            // NSP, and for Kirby/JKirby with the Crash hat in the Kirby versions; only the taken bc1tl keeps it
            damage = fp->attack_shield_push;

#ifndef PORT
            if ((fp->fkind == nFTKindKirby) || (fp->fkind == RMX_FTKIND_JKIRBY))
            {
                if ((RMX_FPR_CRASH_HAT() == RMX_KIRBY_HAT_CRASH) &&
                    ((fp->status_id == RMX_KIRBY_CRASH_NSPG_BLOCKED) || (fp->status_id == RMX_KIRBY_CRASH_NSPA_BLOCKED)))
                {
                    damage = 0;
                }
            }
            else if (fp->fkind == RMX_FTKIND_CRASH)
            {
                if ((fp->status_id == RMX_CRASH_NSPG_BLOCKED) || (fp->status_id == RMX_CRASH_NSPA_BLOCKED))
                {
                    damage = 0;
                }
            }
#endif
        }
        else
        {
            if ((fp->catch_gobj == NULL) && (fp->capture_gobj == NULL))
            {
                ftParamStopVoiceRunProcDamage(fighter_gobj);
                ftCommonReboundWaitSetStatus(fighter_gobj);
            }
            damage = fp->attack_shield_push;
        }
    }
    else if (fp->attack_damage != 0)
    {
        if (fp->proc_hit != NULL)
        {
            fp->proc_hit(fighter_gobj);
        }
        damage = fp->attack_damage;

        if (fp->stat_flags.attack_id == nFTStatusAttackIDBatSwing4)
        {
            ftParamMakeRumble(fp, 10, 0);
        }
        else if ((s32) ((fp->attack_damage * 0.5F) + 2.0F) > 0)
        {
            ftParamMakeRumble(fp, 5, (s32)((fp->attack_damage * 0.5F) + 2.0F));
        }
    }
    else if (fp->reflect_damage != 0)
    {
        ftCommonShieldBreakFlyReflectorSetStatus(fighter_gobj);
    }
    else if (fp->reflect_lr != 0)
    {
        RMX_FPR_REFLECT()
        {
        case nFTSpecialCollKindFoxReflector:
            ftFoxSpecialLwHitSetStatus(fighter_gobj);
            break;

        case nFTSpecialCollKindNessReflector:
            func_800269C0_275C0(nSYAudioFGMBatHit);
            break;

#ifndef PORT
        default:
            // Reflect.extend_reflect_types (Reflect.asm:562): kind's lo half 3 (CUSTOM) runs the routine its hi half
            // indexes in custom_reflect_table (Franklin Badge, Marina, Dedede)
            if (((s16*)&fp->special_coll->kind)[1] == RMX_REFLECT_CUSTOM)
            {
                void (*proc)(GObj*) = rmxReflectCustomTable[((s16*)&fp->special_coll->kind)[0]];

                if (proc != NULL)
                {
                    proc(fp->fighter_gobj);
                }
            }
            break;
#endif
        }
    }
    else if (fp->absorb_lr != 0)
    {
        ftNessSpecialLwProcAbsorb(fighter_gobj);
    }
    if (damage != 0)
    {
        u32 lag = ftParamGetHitLag(damage, status_id, fp->hitlag_mul);

        // Parry.apply_attacker_extra_hitlag (Parry.asm:625): with the toggle on, an attacker whose hitbox was
        // parried gets 14 more hitlag tics, once
#ifndef PORT
        if (rmxToggleEntryParry[1] != 0)
        {
            if (rmxParryIsHitParry[fp->player] != 0)
            {
                lag += 14;
                rmxParryIsHitParry[fp->player] = 0;
            }
        }
#endif
        RMX_FPR_HITLAG();

        if ((fp->hitlag_tics != 0) && (is_knockback_paused != FALSE))
        {
            fp->is_knockback_paused = TRUE;
        }
        fp->input.pl.button_tap = fp->input.pl.button_release = 0;

        if (fp->proc_lagstart != NULL)
        {
            fp->proc_lagstart(fighter_gobj);
        }
    }
    fp->unk_ft_0x7AC = 0;
    fp->attack_damage = 0;
    fp->attack_shield_push = 0;
    fp->shield_damage = 0;
    fp->shield_damage_total = 0;
    fp->damage_lag = 0;
    fp->damage_queue = 0;
    fp->damage_kind = nFTDamageKindDefault;

    fp->reflect_lr = 0;
    fp->reflect_damage = 0;

    fp->absorb_lr = 0;

    fp->unk_ft_0x7A0 = 0;
    fp->attack_rebound = 0;
    fp->damage_knockback = 0;
    fp->hitlag_mul = 1.0F;

    if ((hitlag_tics == 0) && (fp->afterimage.drawstatus != -1))
    {
        u8 trail_id = fp->afterimage.is_itemswing;
        DObj *trail_joint;
        sb32 is_trail = FALSE;

        if (RMX_FPR_CUSTOM())
        {
#ifndef PORT
            // SwordTrail.initial_setup_ (SwordTrail.asm:137): a custom trail for this fighter (or any fighter)
            // takes the Link trail path at 0x800E6780 with the part from its struct
            RMXSwordTrail *st = rmxSwordTrailTable[trail_id];

            if ((st->character == 0xFFFF) || (st->character == fp->fkind))
            {
                trail_joint = fp->joints[st->model_part + nFTPartsJointCommonStart];
                is_trail = TRUE;
            }
#else
            RMX_FPR_RECORD();
#endif
        }
        else if (trail_id == FALSE)
        {
            // LinkShared.sword_trail_fix_ (linkshared.asm:556): Link, YLINK, ELINK, JLINK
            if ((RMX_FPR_LINK()) &&
                (fp->modelpart_status[11 - nFTPartsJointCommonStart].modelpart_id_curr == 0))
            {
                trail_joint = fp->joints[11];
                is_trail = TRUE;
            }
        }
        else if (trail_id == TRUE)
        {
            if ((fp->item_gobj != NULL) && (fp->is_item_show) && (itGetStruct(fp->item_gobj)->kind == nITKindSword))
            {
                s32 unused;
                Mtx44f mtx;

                func_ovl0_800C9A38(mtx, fp->joints[fp->attr->joint_itemlight_id]);

                fp->afterimage.desc[fp->afterimage.desc_id].translate_x = mtx[3][0];
                fp->afterimage.desc[fp->afterimage.desc_id].translate_y = mtx[3][1];
                fp->afterimage.desc[fp->afterimage.desc_id].translate_z = mtx[3][2];
                fp->afterimage.desc[fp->afterimage.desc_id].vec.x = mtx[1][0];
                fp->afterimage.desc[fp->afterimage.desc_id].vec.y = mtx[1][1];
                fp->afterimage.desc[fp->afterimage.desc_id].vec.z = mtx[1][2];

                syVectorNorm3D(&fp->afterimage.desc[fp->afterimage.desc_id].vec);

                if (fp->afterimage.desc_id == 2)
                {
                    fp->afterimage.desc_id = 0;
                }
                else fp->afterimage.desc_id++;

                if (fp->afterimage.drawstatus <= 2)
                {
                    fp->afterimage.drawstatus++;
                }
            }
        }
        if (is_trail != FALSE)
        {
            FTParts *parts = trail_joint->user_data.p;
            f32 *axis;
#ifndef PORT
            u32 row;
            u8 id;

#endif
            func_ovl2_800EDBA4(trail_joint);

            fp->afterimage.desc[fp->afterimage.desc_id].translate_x = parts->mtx_translate[3][0];
            fp->afterimage.desc[fp->afterimage.desc_id].translate_y = parts->mtx_translate[3][1];
            fp->afterimage.desc[fp->afterimage.desc_id].translate_z = parts->mtx_translate[3][2];

#ifndef PORT
            // SwordTrail.axis_setup_ (SwordTrail.asm:189) + the three inline lwc1 patches: the trail direction is
            // row 2 (z) of the part's matrix for the original trail ids, else the row the custom struct names
            id = fp->afterimage.is_itemswing;

            // written as the asm does (t2 = v1 + 0x70, or v1 + 0x50 + axis * 0x10): &parts->mtx_translate[2] or [axis]
            if (id < 2)
            {
                row = 0x70;
            }
            else row = 0x50 + (rmxSwordTrailTable[id]->axis << 4);

#endif
            axis = RMX_FPR_AXIS();

            fp->afterimage.desc[fp->afterimage.desc_id].vec.x = axis[0];
            fp->afterimage.desc[fp->afterimage.desc_id].vec.y = axis[1];
            fp->afterimage.desc[fp->afterimage.desc_id].vec.z = axis[2];

            if (fp->afterimage.desc_id == 2)
            {
                fp->afterimage.desc_id = 0;
            }
            else fp->afterimage.desc_id++;

            if (fp->afterimage.drawstatus <= 2)
            {
                fp->afterimage.drawstatus++;
            }
        }
    }
}
