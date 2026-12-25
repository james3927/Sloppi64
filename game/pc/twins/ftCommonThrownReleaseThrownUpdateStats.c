/* SRD twin of src/remix/hook-parents/ftCommonThrownReleaseThrownUpdateStats.c (written by make_twin.py).
 * source-sha256-lf: c707cf9d060819c024d054c3ebe27f28d258b9d79d5fc080a4496d9cff4d93fe
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonThrownReleaseThrownUpdateStats -> BSR's ftCommonThrownReleaseThrownUpdateStats through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <ft/fighter.h>
#include "rmx.h"

extern s32 sFTCommonThrownScriptID;
extern alSoundEffect *RMX_XN(func_800269C0_275C0)(u32 fgm_id);

extern s32 rmxToggleRage[];
extern s32 rmxRageAttackerDamage;
extern f32 rmxSizeMultiplierTable[];
extern f32 rmxSizeWeightMultiplier;
extern s32 RMX_XN(rmxKnockbackStateTable)[];
extern u16 *rmxKnockbackRandomTable[];
extern s32 rmxAnnouncerToggle(void);
extern u64 rmxAnnouncerMain(s32 type, s32 count, u32 *calls);
extern u32 rmxKnockbackHighCalls[];
extern u32 rmxKnockbackMidCalls[];
extern u32 rmxDamageCalls[];
extern u32 rmxLittleDamageCall[];

/* PokemonAnnouncer.throw_hit_announcement_ returns the skip flag in v0
 * and the selected sound in v1 on big-endian O32. */
static void rmxThrowHitAnnouncement(f32 knockback, s32 damage)
{
    union
    {
        u64 both;
        struct { u32 v0, v1; } reg;
    } call;

    if (rmxAnnouncerToggle() != 0)
    {
        return;
    }
    if (knockback < 120.0F)
    {
        if (damage == 0)
        {
            return;
        }
        if (damage < 4)
        {
            call.both = RMX_HEAL_CALL(rmxAnnouncerMain, 3, 1, rmxLittleDamageCall);
        }
        else if (damage < 18)
        {
            return;
        }
        else call.both = RMX_HEAL_CALL(rmxAnnouncerMain, 3, 4, rmxDamageCalls);
    }
    else if (knockback < 175.0F)
    {
        call.both = RMX_HEAL_CALL(rmxAnnouncerMain, 3, 6, rmxKnockbackMidCalls);
    }
    else call.both = RMX_HEAL_CALL(rmxAnnouncerMain, 3, 18, rmxKnockbackHighCalls);

    if (call.reg.v0 == 0)
    {
        func_800269C0_275C0(call.reg.v1);
    }
}

void rmxHP_ftCommonThrownReleaseThrownUpdateStats(GObj *fighter_gobj, s32 lr, s32 script_id, sb32 is_proc_status)
{
    FTStruct *this_fp = ftGetStruct(fighter_gobj);
    GObj *capture_gobj = this_fp->capture_gobj;
    FTStruct *capture_fp = ftGetStruct(capture_gobj);
    FTThrowHitDesc *ft_throw;
    f32 knockback_final;
    s32 damage;
    f32 knockback_resist;
    f32 knockback_calc;
    f32 weight;
    s32 angle, status_id, element, player_num;

    knockback_resist = (this_fp->knockback_resist_status < this_fp->knockback_resist_passive) ? this_fp->knockback_resist_passive : this_fp->knockback_resist_status;
    sFTCommonThrownScriptID = script_id;

    if (this_fp->hitstatus != nGMHitStatusNormal)
    {
        ftParamSetHitStatusAll(fighter_gobj, nGMHitStatusNormal);
    }
    if (!(this_fp->is_catch_or_capture))
    {
        ftCommonThrownReleaseFighterLoseGrip(fighter_gobj);
    }
    mpCommonSetFighterAir(this_fp);
    ft_throw = RMX_THROW_DESC(capture_fp);

    /* Rage.throw publishes the thrower's percent for the knockback call. */
    if (rmxToggleRage[1] != 0)
    {
        rmxRageAttackerDamage = capture_fp->percent_damage;
    }
    /* Size.adjust_player_weight_5 scales the thrown fighter's weight. */
    weight = this_fp->attr->weight * (1.0F + rmxSizeWeightMultiplier * (rmxSizeMultiplierTable[this_fp->player] - 1.0F));
    knockback_calc = ftParamGetCommonKnockback(this_fp->percent_damage, ft_throw->damage, ft_throw->damage,
        ft_throw->knockback_weight, ft_throw->knockback_scale, ft_throw->knockback_base, weight, capture_fp->handicap, this_fp->handicap);

    knockback_final = knockback_calc - knockback_resist;
    if (knockback_calc <= knockback_resist)
    {
        knockback_final = 0.0F;
    }
    damage = ftParamGetStaledDamage(capture_fp->player, ft_throw->damage, capture_fp->motion_attack_id, capture_fp->motion_count);

    if (capture_fp->is_shield_catch)
    {
        damage = ((damage * 0.5F) + 0.999F);
    }
    if (ftParamGetBestHitStatusAll(fighter_gobj) != nGMHitStatusNormal)
    {
        damage = 0;
    }
    if (is_proc_status != FALSE)
    {
        this_fp->proc_status = ftCommonThrownProcStatus;
    }
    /* Knockback.get_angle_throw_ indexes the thrower's current action. */
    if (RMX_THROW_RANDOM(capture_fp))
    {
        angle = rmxKnockbackRandomTable[capture_fp->player][capture_fp->status_id];
    }
    else angle = ft_throw->angle;

    status_id = ft_throw->status_id;
    element = ft_throw->element;
    player_num = capture_fp->player_num;
    rmxThrowHitAnnouncement(knockback_final, damage);

    /* Remix restores sp before its delay-slot lw a2,0x10(sp). That slot
     * contains the selected angle. The actual damage at sp+0x50 still
     * drives the announcement, stats and rumble. */
    ftCommonDamageInitDamageVars(fighter_gobj, status_id, angle, knockback_final, angle, lr, 1, element, player_num, TRUE, TRUE, TRUE);
    ftParamUpdate1PGameDamageStats(this_fp, capture_fp->player, nFTHitLogObjectFighter, capture_fp->fkind, capture_fp->stat_flags.halfword, capture_fp->stat_count);

    if (damage != 0)
    {
        ftParamUpdateDamage(this_fp, damage);
        ftParamUpdatePlayerBattleStats(capture_fp->player, this_fp->player, damage);
        ftParamUpdateStaleQueue(capture_fp->player, this_fp->player, capture_fp->motion_attack_id, capture_fp->motion_count);

        if ((s32) ((damage * 0.75F) + 4.0F) > 0)
        {
            ftParamMakeRumble(this_fp, 0, (s32) ((damage * 0.75F) + 4.0F));
        }
        if ((s32) ((damage * 0.5F) + 2.0F) > 0)
        {
            ftParamMakeRumble(capture_fp, 5, (s32) ((damage * 0.5F) + 2.0F));
        }
    }
    this_fp->capture_gobj = NULL;
}
