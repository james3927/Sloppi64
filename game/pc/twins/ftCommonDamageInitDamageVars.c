/* SRD twin of src/remix/hook-parents/ftCommonDamageInitDamageVars.c (written by make_twin.py).
 * source-sha256-lf: 01898c5b20257c53d4f16756ba9de87c8e3710357cd78fa2c6e99b7ec398d9b8
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonDamageInitDamageVars -> BSR's ftCommonDamageInitDamageVars through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <ft/fighter.h>
#include <it/item.h>
#include <sc/scene.h>
#include "rmx.h"

#ifdef PORT
/* rmx_pc_decls.h supplies the native audio prototype. */
#else
extern alSoundEffect *func_800269C0_275C0(u16 id);
#endif
extern s32 dFTCommonDamageStatusGroundIDs[][3];
extern s32 dFTCommonDamageStatusAirIDs[][3];
extern void ftCommonDamageSetDustEffectInterval(FTStruct *fp);

#ifdef PORT
#include <ft/ftremix/ftremixfields.h>
#include <ft/ftremix/ftremixhooks.h>
#include <gm/gmremixtoggle.h>
#include <gm/gmremixtugofwar.h>
#include <gr/grremix/grremixbowserbombs.h>
#include <if/ifscreenflash.h>
#else
extern GObj *rmxObjectHitByTable[];
extern u32 rmxEntryJabLock[];
extern u32 rmxEntrySpecialZoom[];
extern s32 rmxDecisiveStockFlag;
extern void rmxCheckDecisiveStock(FTStruct *fp);
extern void rmxUpdateZoomOffset(void);
extern void rmxCheckKO(void);
extern void rmxCheckSpecialZoom(void);
extern void rmxApplyZoom(void);
extern u32 rmxVsModeFlag;
extern s32 rmxTugOfWarIs1v1;
extern u8 rmxLastHitByPort[];

/* Hazards.bomb_hitstun_ checks the live item list before dereferencing
 * the last hitter. The scaled float also determines the damage level. */
static f32 rmxBombHitstun(FTStruct *fp, f32 tics)
{
    GObj *item;
    GObj *hitter;

    if (gSCManagerBattleState->gkind == 0x43)
    {
        hitter = rmxObjectHitByTable[fp->player];
        for (item = gGCCommonLinks[nGCCommonLinkIDItem]; item != NULL; item = item->link_next)
        {
            if (item == hitter)
            {
                if (item->id == nGCCommonKindItem)
                {
                    s32 kind = itGetStruct(item)->kind;

                    if ((kind == nITKindTaruBomb) || (kind == 0x11A))
                    {
                        tics *= 9.0F / (fp->attr->gravity + 4.0F);
                    }
                }
                break;
            }
        }
    }
    return tics;
}

/* The Zoom subroutines use s0 for the victim and v0 for the zoom type.
 * update_offset and check_special_zoom load the attacker number from
 * different caller slots. Supply both without depending on IDO's spills. */
static s32 rmxCallZoom(FTStruct *fp, void (*proc)(void), s32 attacker, s32 type)
{
    typedef s32 (*ZoomCall)(FTStruct *, void (*)(void), s32, s32);
    static const u32 call[] =
    {
        0x27BDFF38,  /* addiu sp,sp,-0xC8 */
        0xAFB00010,  /* sw    s0,0x10(sp) */
        0xAFBF0014,  /* sw    ra,0x14(sp) */
        0xAFA600A0,  /* sw    a2,0xA0(sp) */
        0xAFA600C0,  /* sw    a2,0xC0(sp) */
        0x00808025,  /* move  s0,a0 */
        0x00A0F809,  /* jalr  a1 */
        0x00E01025,  /* move  v0,a3 */
        0x8FBF0014,  /* lw    ra,0x14(sp) */
        0x8FB00010,  /* lw    s0,0x10(sp) */
        0x03E00008,  /* jr    ra */
        0x27BD00C8   /* addiu sp,sp,0xC8 */
    };

    return ((ZoomCall)call)(fp, proc, attacker, type);
}

/* Zoom.final_knockback_was_set. A predicted KO takes precedence over
 * the special move check. Both paths resume at the hitstun flag store. */
static void rmxFinalKnockback(FTStruct *fp, s32 attacker)
{
    u8 scene = gSCManagerSceneData.scene_curr;
    u32 mode;
    s32 type = 0;

    if ((scene != nSCKindVSBattle) && (scene != nSCKind1PTrainingMode) && (scene != 0x77) && (scene != 1))
    {
        return;
    }
    if (gSCManagerTransferBattleState.game_rules == 5)
    {
        return;
    }

    rmxCheckDecisiveStock(fp);
    rmxCallZoom(fp, rmxUpdateZoomOffset, attacker, 0);
    mode = rmxEntrySpecialZoom[1];
    if ((mode == 2) || ((mode == 1) && (rmxDecisiveStockFlag == 1)))
    {
        type = rmxCallZoom(fp, rmxCheckKO, attacker, 0);
    }
    else if (mode != 1)
    {
        return;
    }
    if (type == 0)
    {
        type = rmxCallZoom(fp, rmxCheckSpecialZoom, attacker, 0);
    }
    if (type != 0)
    {
        rmxCallZoom(fp, rmxApplyZoom, attacker, type);
    }
}
#endif

/* Keep the individual comparisons from the two hooks. The volatile
 * arguments are local copies, so each hook still samples its input once. */
static sb32 rmxUsesElectricAction(volatile s32 element)
{
    /* Damage.stun_electric_action_ sends every bne to the same skip.
     * Only Electric succeeds. The other path requires all four matches. */
    return (element == nGMHitElementElectric) ||
           ((element == 11) && (element == 10) && (element == 8) && (element == 12));
}

static sb32 rmxLankyInflated(volatile s32 action)
{
    /* Ground start, air start, turn and move in LankyUSP.damage_patch_. */
    return (action == 0xE5) || (action == 0xE6) || (action == 0xE7) || (action == 0xE8);
}

void rmxHP_ftCommonDamageInitDamageVars(GObj *this_gobj, s32 status_id_replace, s32 damage, f32 knockback, s32 angle_start, s32 damage_lr,
s32 damage_index, s32 element, s32 damage_player_num, sb32 is_rumble, sb32 is_force_damage_sfx, sb32 is_allow_losecopy)
{
    FTStruct *this_fp = ftGetStruct(this_gobj);
    GObj *attacker_gobj;
    f32 angle_end = ftCommonDamageGetKnockbackAngle(angle_start, this_fp->ga, knockback);
    f32 vel_x = __cosf(angle_end) * knockback;
    s32 unused2;
    f32 vel_y = __sinf(angle_end) * knockback;
    f32 hitstun_tics = ftParamGetHitStun(knockback);
    s32 unused1;
    s32 damage_level;
    s32 status_id_set;
    s32 status_id_var;
    Vec3f vel_damage;
    f32 angle_diff;
    s32 unused3;

#ifdef PORT
    hitstun_tics = grRemixBowserBombsHitstunTics(this_fp, hitstun_tics);
#else
    hitstun_tics = rmxBombHitstun(this_fp, hitstun_tics);
#endif
    this_fp->status_vars.common.damage.hitstun_tics = hitstun_tics;

    if (this_fp->status_vars.common.damage.hitstun_tics == 0)
    {
        this_fp->status_vars.common.damage.hitstun_tics = 1;
    }
    damage_level = ftCommonDamageGetDamageLevel(hitstun_tics);

    if (status_id_replace != -1)
    {
        damage_level = 3;
    }
    this_fp->lr = damage_lr;

    if (this_fp->ga == nMPKineticsAir)
    {
        status_id_var = status_id_set = dFTCommonDamageStatusAirIDs[damage_level][damage_index];

        this_fp->physics.vel_damage_air.x = -vel_x * this_fp->lr;
        this_fp->physics.vel_damage_air.y = vel_y;
        this_fp->physics.vel_damage_ground = 0.0F;
    }
    else
    {
        vel_damage.x = -vel_x * this_fp->lr;
        vel_damage.y = vel_y;
        vel_damage.z = 0.0F;

        angle_diff = syVectorAngleDiff3D(&this_fp->coll_data.floor_angle, &vel_damage);

        if (angle_diff < F_CST_DTOR32(90.0F))
        {
            status_id_var = status_id_set = dFTCommonDamageStatusGroundIDs[damage_level][damage_index];

            mpCommonSetFighterAir(this_fp);

            this_fp->physics.vel_damage_air.x = vel_damage.x;
            this_fp->physics.vel_damage_air.y = vel_damage.y;
            this_fp->physics.vel_damage_ground = 0.0F;
        }
        else if (damage_level == 3)
        {
            mpCommonSetFighterAir(this_fp);

            status_id_var = status_id_set = dFTCommonDamageStatusGroundIDs[damage_level][damage_index];

            if (angle_diff > F_CST_DTOR32(100.0F))
            {
                this_fp->physics.vel_damage_air.x = vel_damage.x;
                this_fp->physics.vel_damage_air.y = -vel_damage.y * 0.8F;
                this_fp->physics.vel_damage_ground = 0.0F;

                ftParamMakeEffect(this_gobj, nEFKindImpactWave, nFTPartsJointTopN, NULL, NULL, this_fp->lr, 0, 0);
                ftParamMakeEffect(this_gobj, nEFKindQuakeMag0, nFTPartsJointTopN, NULL, NULL, this_fp->lr, 0, 0);
            }
            else
            {
                this_fp->physics.vel_damage_air.x = vel_damage.x;
                this_fp->physics.vel_damage_air.y = vel_damage.y;
                this_fp->physics.vel_damage_ground = 0.0F;
            }
        }
        else
        {
            status_id_var = status_id_set = dFTCommonDamageStatusGroundIDs[damage_level][damage_index];

            this_fp->physics.vel_damage_ground = (-vel_x * this_fp->lr);
            this_fp->physics.vel_damage_air.x = this_fp->coll_data.floor_angle.y * (-vel_x * this_fp->lr);
            this_fp->physics.vel_damage_air.y = -this_fp->coll_data.floor_angle.x * (-vel_x * this_fp->lr);
        }
    }
    this_fp->physics.vel_air.x = this_fp->physics.vel_air.y = this_fp->physics.vel_air.z = this_fp->physics.vel_ground.x = 0.0F;

    if ((damage_level == 3) && (this_fp->ga == nMPKineticsAir))
    {
        if ((angle_end > FTCOMMON_DAMAGE_FIGHTER_FLYTOP_ANGLE_LOW) && (angle_end < FTCOMMON_DAMAGE_FIGHTER_FLYTOP_ANGLE_HIGH))
        {
            status_id_var = status_id_set = nFTCommonStatusDamageFlyTop;
        }
        else if ((this_fp->percent_damage >= FTCOMMON_DAMAGE_FIGHTER_FLYROLL_DAMAGE_MIN) && (syUtilsRandFloat() < FTCOMMON_DAMAGE_FIGHTER_FLYROLL_RANDOM_CHANCE))
        {
            status_id_var = status_id_set = nFTCommonStatusDamageFlyRoll;
        }
    }
    if (status_id_replace != -1)
    {
        status_id_set = status_id_replace;
    }

    if (rmxUsesElectricAction(element) && (status_id_set >= nFTCommonStatusDamageStart) &&
        (status_id_set <= nFTCommonStatusDamageEnd))
    {
        status_id_var = status_id_set;

        status_id_set = (damage_level == 3) ? nFTCommonStatusDamageE2 : nFTCommonStatusDamageE1;
    }
    this_fp->damage_player_num = damage_player_num;

    ftCommonDamageSetPublic(this_fp, knockback, angle_end);

    if (damage != 0)
    {
        ftCommonDamageCheckElementSetColAnim(this_gobj, element, damage_level);
    }
    ftCommonDamageCheckMakeScreenFlash(knockback, element);

    if ((damage_level == 3) && (is_allow_losecopy != FALSE))
    {
        ftKirbySpecialNDamageCheckLoseCopy(this_gobj);
    }
    /* JabLock.handle_lock_ restarts a down bounce on weak damage. */
#ifdef PORT
    if (gmRemixToggle(jab_lock) &&
#else
    if ((rmxEntryJabLock[1] != 0) &&
#endif
        ((this_fp->status_id == nFTCommonStatusDownBounceD) || (this_fp->status_id == nFTCommonStatusDownBounceU)) &&
        ((u32)status_id_set < nFTCommonStatusDamageE2))
    {
        status_id_set = this_fp->status_id;
#ifdef PORT
        *ftRemixFighterWord(this_fp, 0x0B28) = TRUE;
#else
        *(s32 *)((u8 *)this_fp + 0xB28) = TRUE;
#endif
    }

    /* LankyUSP.damage_patch_ changes the deferred action for electric
     * launch, or the immediate action for ordinary launch. */
    if ((this_fp->fkind == 0x4C) && rmxLankyInflated(this_fp->status_id))
    {
        if (status_id_set == nFTCommonStatusDamageE2)
        {
            if ((status_id_var >= nFTCommonStatusDamageFlyHi) && (status_id_var <= nFTCommonStatusDamageFlyRoll))
            {
                status_id_var = 0xEA;
            }
        }
        else if ((status_id_set >= nFTCommonStatusDamageFlyHi) && (status_id_set <= nFTCommonStatusDamageFlyRoll))
        {
            status_id_set = 0xEA;
        }
    }
    ftMainSetStatus(this_gobj, status_id_set, 0.0F, 1.0F, FTSTATUS_PRESERVE_DAMAGEPLAYER);
    ftMainPlayAnimEventsAll(this_gobj);

    if (knockback >= 65000.0F)
    {
        this_fp->status_vars.common.damage.is_knockback_over = TRUE;
    }
    else this_fp->status_vars.common.damage.is_knockback_over = FALSE;

    if ((this_fp->status_id == nFTCommonStatusDamageE1) || (this_fp->status_id == nFTCommonStatusDamageE2))
    {
        this_fp->proc_passive = ftCommonDamageSetStatus;
        this_fp->status_vars.common.damage.status_id = status_id_var;
    }
    else this_fp->proc_passive = ftCommonDamageCheckSetInvincible;

    this_fp->proc_lagupdate = ftCommonDamageCommonProcLagUpdate;

    this_fp->tap_stick_x = this_fp->tap_stick_y = FTINPUT_STICKBUFFER_TICS_MAX;

    this_fp->damage_knockback_stack = knockback;

    if ((damage_level == 3) || (is_rumble != FALSE))
    {
        ftParamMakeRumble(this_fp, 2, 0);
    }
    if (this_fp->status_id == nFTCommonStatusDamageFlyRoll)
    {
        ftCommonDamageFlyRollUpdateModelPitch(this_gobj);
    }
    ftCommonDamageSetDustEffectInterval(this_fp);

    if (this_fp->status_vars.common.damage.dust_effect_int != 0)
    {
        this_fp->status_vars.common.damage.dust_effect_int = 1;
    }
    if (((hitstun_tics >= FTCOMMON_DAMAGE_FIGHTER_DAMAGEVOICE_MIN) && (this_fp->attr->damage_sfx != nSYAudioFGMVoiceEnd)) ||
        (is_force_damage_sfx != FALSE))
    {
        func_800269C0_275C0(this_fp->attr->damage_sfx);
    }

    this_fp->tics_since_last_z = FTINPUT_ZTRIGLAST_TICS_MAX;
#ifdef PORT
    ftRemixSpecialZoomFinalKnockback(this_fp, damage_player_num);
#else
    if (rmxEntrySpecialZoom[1] != 0)
    {
        rmxFinalKnockback(this_fp, damage_player_num);
    }
#endif
    this_fp->is_hitstun = TRUE;

    if ((damage_level == 3) && (knockback >= FTCOMMON_DAMAGE_FIGHTER_PLAYERTAG_KNOCKBACK_MIN))
    {
        ftParamSetPlayerTagWait(this_gobj, FTCOMMON_DAMAGE_FIGHTER_PLAYERTAG_HIDE_FRAMES);
    }
    this_fp->status_vars.common.damage.coll_mask_curr = 0;

    attacker_gobj = ftParamGetPlayerNumGObj(damage_player_num);

    if (attacker_gobj != NULL)
    {
        FTStruct *attacker_fp = ftGetStruct(attacker_gobj);

        /* TugOfWar.update_last_hit_by_ */
#ifdef PORT
        gmRemixTugOfWarRecordDamage(this_fp, attacker_fp);
#else
        if ((rmxVsModeFlag == 5) && (rmxTugOfWarIs1v1 == FALSE) &&
            (attacker_fp->team != this_fp->team) && (attacker_fp->player < 4))
        {
            rmxLastHitByPort[this_fp->player] = attacker_fp->player;
        }
#endif
        attacker_fp->attack_count++;
        attacker_fp->attack_knockback = knockback;
    }
}
