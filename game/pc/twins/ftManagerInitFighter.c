/* SRD twin of src/remix/hook-parents/ftManagerInitFighter.c (written by make_twin.py).
 * source-sha256-lf: 29452800afbdd87028c3740e1d6c9580a708a66cbc78812f1d841ea36a159ffc
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftManagerInitFighter -> BSR's ftManagerInitFighter through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <stddef.h>
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

extern u32 gFTManagerPlayersNum;
extern u8 rmxMakeFighterReturn[];
extern u32 rmxSinglePlayerModeFlag;
extern u32 rmxSinglePlayerEnemyPort;
extern s32 rmxAllStarPercent;
extern s32 rmxAllStarLimbo;
extern s32 RMX_XN(rmxDebugDamageTable)[];
extern s32 *RMX_XN(rmxTrainingStructTable)[];
extern s32 *RMX_XN(rmxTrainingToggleTable)[];

extern f32 rmxSizeBaseMultiplierTable[];
extern s32 rmxSizeMatchStateTable[];
extern s32 RMX_XN(rmxEnvColorOverrideTable)[];
extern s32 RMX_XN(rmxEnvColorStateTable)[];
extern u8 rmxAirDashPlayerPortArray[];
extern const u8 *RMX_XN(rmxInitialScriptTable)[];
extern const u8 RMX_XN(rmxMetalMarioInitialScript)[];
extern const u8 RMX_XN(rmxMarioInitialScript)[];
extern const u8 RMX_XN(rmxGiantDonkeyInitialScript)[];
extern const u8 RMX_XN(rmxDonkeyInitialScript)[];
extern const u8 RMX_XN(rmxSamusInitialScript)[];
extern const u8 RMX_XN(rmxLuigiInitialScript)[];
extern const u8 RMX_XN(rmxCaptainInitialScript)[];
extern const u8 RMX_XN(rmxKirbyInitialScript)[];
extern const u8 RMX_XN(rmxLinkInitialScript)[];
extern const u8 RMX_XN(rmxPurinInitialScript)[];
extern const u8 RMX_XN(rmxBossInitialScript)[];
extern const u8 RMX_XN(rmxGBowserInitialScript)[];
extern const u8 RMX_XN(rmxDededeInitialScript)[];
extern const u8 RMX_XN(rmxMetalLuigiInitialScript)[];

extern s32 rmxSpawnWithHat[];
extern s32 rmxMagicHatOn[];
extern s32 rmxTauntLosesPower[];
extern u8 rmxSpawnWithTable[];
extern FTKirbyCopy rmxKirbyInhaleTable[];

typedef struct
{
    u8 charge[4];
    s16 kind;
    s16 limit;
} RmxMagicCharge;

extern RmxMagicCharge RMX_XN(rmxMagicHatCharge)[];

/* Only ftManagerMakeFighter sets debug damage and training spawns.
 * The other caller, rebirth, must keep its own descriptor values. */
static FTAttributes *rmxInitDamage(FTStruct *fp, FTDesc *desc, u8 *caller)
{
    s32 damage = desc->damage;
    s32 player = fp->player;
    u8 scene = gSCManagerSceneData.scene_curr;
    FTAttributes *attr;

    /* SinglePlayerModes.player_percent */
    if ((rmxSinglePlayerModeFlag == 5) && (fp->pkind == nFTPlayerKindMan))
    {
        s32 port = gSCManagerSceneData.player;

        if ((rmxSinglePlayerEnemyPort == 0) || (player != ((port == 3) ? 0 : port + 1)))
        {
            damage = rmxAllStarPercent;
        }
    }
    fp->lr = desc->lr;

    /* CharacterSelectDebugMenu.Damage.char_init_ */
    if ((damage == 0) && ((scene == nSCKindVSBattle) || (scene == 1) || (scene == 0x77) || (scene == 0x35)) &&
        (rmxSinglePlayerModeFlag != 5) && (caller == rmxMakeFighterReturn))
    {
        damage = RMX_INIT_PANEL();
    }
    attr = fp->attr;

    /* Training.init_character_ */
    if ((scene == nSCKind1PTrainingMode) && (caller == rmxMakeFighterReturn))
    {
        s32 *training = RMX_INIT_TRAINING();

        if (training[4] >= 4)
        {
            fp->lr = training[7];
            if (training[8] >= 0)
            {
                fp->coll_data.cliff_id = training[8];
            }
        }
        if (rmxTrainingToggleTable[player][1] != 0)
        {
            damage = training[3];
        }
    }
    fp->percent_damage = damage;
    if (fp->pkind != nFTPlayerKindDemo)
    {
        gSCManagerBattleState->players[player].stock_damage_all = damage;
    }
    return attr;
}

/* Size.initialize_base_multiplier_table_ also initializes the hat flags. */
static void rmxInitSize(s32 player, FTDesc *desc, f32 scale, f32 *base)
{
    /* Size.multiplier_table is one four-port row before the base scales. */
    f32 *multiplier = RMX_INIT_MULTIPLIER();
    s32 hat;
    s32 state;
    u8 scene;

    *base = scale;
    hat = rmxSpawnWithHat[player];
    rmxMagicHatOn[player] = (desc->copy_kind == 0x1C) || (hat == 0x29);
    rmxTauntLosesPower[player] = (hat == 0);

    state = rmxSizeMatchStateTable[player];
    scene = gSCManagerSceneData.scene_curr;
    if ((state != 0) && ((scene == 0x77) || (scene < 0x3C)))
    {
        *multiplier = (state == 1) ? 2.25F : 0.5F;
    }
    else *multiplier = 1.0F;
}

/* CharEnvColor.initialize_override_table_ runs between the Z and Y stores. */
static void rmxInitEnvColor(s32 player)
{
    s32 state = rmxEnvColorStateTable[player];
    u8 scene = gSCManagerSceneData.scene_curr;
    s32 color = 0;

    if ((state != 0) && ((scene == 0x77) || (scene < 0x3C)))
    {
        if (state == 2) color = -255;
        else if (state == 3) color = 255;
        else color = -240;
    }
    rmxEnvColorOverrideTable[player] = color;
}

/* KirbyHats.kirby_hat_select_ */
static s32 rmxSelectHat(s32 player, FTDesc *desc)
{
    s32 hat = rmxSpawnWithHat[player];
    s32 kind;

    if (hat == 0x2A)
    {
        u8 scene = gSCManagerSceneData.scene_curr;

        if (scene == 1)
        {
            if (gSCManagerBattleState->players[0].stock_count < 0)
            {
                return desc->copy_kind;
            }
        }
        else if ((scene < 0x15) || (scene == 0x18))
        {
            return desc->copy_kind;
        }
        hat = syUtilsRandIntRange(40) + 1;
    }
    else if (hat == 0x29)
    {
        /* Kirby.clear_magic_hat_charge clears the sentinel row too. */
        RMX_INIT_CHARGE();
    }
    kind = rmxSpawnWithTable[hat];
    return (kind == nFTKindKirby) ? desc->copy_kind : kind;
}

/* The hook supplies the table base in t9. The parent indexes a row and
 * loads a signed halfword at the field offset. */
static s16 rmxInhaleHalfword(s32 copy_id, size_t offset)
{
    return RMX_INIT_INHALE();
}

/* Character.initial_script.table holds jump destinations inside the
 * original parent, plus three Remix scripts that jump back to its tail. */
static void rmxInitialScript(GObj *fighter_gobj, FTStruct *fp, FTDesc *desc)
{
    RMX_INIT_SCRIPT();
    u8 *air_dash = RMX_INIT_PORT();

    /* AirDodge.reset_air_dash_initial_ leaves the slot in t0 and the
     * array base in t1. The Kirby and boss paths still store those values. */
    RMX_INIT_RESET();
    if (script == rmxGBowserInitialScript)
    {
        fp->knockback_resist_passive = 55.0F;
        fp->passive_vars.donkey.charge_level = 0;
        return;
    }
    if (script == rmxDededeInitialScript)
    {
        /* Two minion pointers followed by the ammo count. */
        RMX_INIT_MINIONS();
        return;
    }
    if ((script == rmxMetalLuigiInitialScript) || (script == rmxMetalMarioInitialScript))
    {
        fp->knockback_resist_passive = 30.0F;
        fp->passive_vars.mario.is_expend_tornado = FALSE;
    }
    else if ((script == rmxMarioInitialScript) || (script == rmxLuigiInitialScript))
    {
        fp->passive_vars.mario.is_expend_tornado = FALSE;
    }
    else if ((script == rmxGiantDonkeyInitialScript) || (script == rmxDonkeyInitialScript))
    {
        if (script == rmxGiantDonkeyInitialScript)
        {
            fp->knockback_resist_passive = 48.0F;
        }
        fp->passive_vars.donkey.charge_level = 0;
    }
    else if (script == rmxSamusInitialScript)
    {
        fp->passive_vars.samus.charge_level = 0;
        fp->passive_vars.samus.charge_recoil = 0;
    }
    else if (script == rmxCaptainInitialScript)
    {
        fp->passive_vars.captain.falcon_punch_unk = 0;
    }
    else if (script == rmxKirbyInitialScript)
    {
        RMX_INIT_COPY();
        RMX_INIT_KIRBY();
        fp->passive_vars.kirby.copysamus_charge_recoil = 0;
        fp->passive_vars.kirby.copydonkey_charge_level = 0;
        fp->passive_vars.kirby.copycaptain_falcon_punch_unk = 0;
        fp->passive_vars.kirby.copypurin_unk = 0;
        fp->passive_vars.kirby.copylink_boomerang_gobj = NULL;

        fp->passive_vars.kirby.is_ignore_losecopy = (desc->copy_kind == nFTKindKirby) ? FALSE : RMX_INIT_IGNORE();

        /* JigglypuffKirbyShared.kirby_load_with_hat_fix_ and
         * Character.setup.get_extended_inhale_struct_ */
        if ((fp->fkind == nFTKindKirby) || (fp->fkind == 0x30))
        {
            s32 id = fp->passive_vars.kirby.copy_id;
            s16 part = rmxInhaleHalfword(id, offsetof(FTKirbyCopy, copy_modelpart_id));

            ftParamSetModelPartDefaultID(fighter_gobj, FTKIRBY_COPY_MODELPARTS_JOINT, part);
        }
    }
    else if (script == rmxLinkInitialScript)
    {
        fp->passive_vars.link.boomerang_gobj = NULL;
        RMX_INIT_LINK()
        ftParamSetModelPartDefaultID(fighter_gobj, 19, 0);
    }
    else if (script == rmxPurinInitialScript)
    {
        fp->passive_vars.purin.unk_0x0 = 0;
    }
    else if (script == rmxBossInitialScript)
    {
        fp->passive_vars.boss.p = &fp->passive_vars.boss.s;
        fp->passive_vars.boss.p->wait_div = 1.0F;
        fp->passive_vars.boss.p->status_id = RMX_INIT_BOSS();
        fp->passive_vars.boss.p->status_id_random = RMX_INIT_BOSS();
        fp->passive_vars.boss.p->status_id_guard = 0;

        if (fp->pkind != nFTPlayerKindDemo)
        {
            ftBossCommonSetNextAttackWait(fighter_gobj);
            ftBossCommonSetDefaultLineID(fighter_gobj);
        }
    }
}

static void rmxInitFighter(GObj *fighter_gobj, FTDesc *desc, u8 *caller)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = rmxInitDamage(fp, desc, caller);
    f32 scale;

    /* SinglePlayerModes.limbo_clear writes the low halfword only. */
    if (((fp->fkind == nFTKindKirby) || (fp->fkind == 0x30)) && (fp->passive_vars.kirby.copy_id == 0x34))
    {
        RMX_INIT_AMMO_KIRBY();
    }
    else if (fp->fkind == 0x34)
    {
        RMX_INIT_AMMO_BOWSER();
    }
    RMX_INIT_LIMBO();
    fp->shield_health = (fp->fkind == nFTKindYoshi) ? 55 : 55;

    RMX_INIT_FIGHTER();
    fp->hitlag_tics = 0;
    fp->is_knockback_paused = FALSE;

    ftPhysicsStopVelAll(fighter_gobj);

    fp->jumps_used = 0;
    fp->is_reflect = FALSE;
    fp->is_absorb = FALSE;
    fp->is_shield = FALSE;
    fp->is_effect_attach = FALSE;
    fp->is_jostle_ignore = FALSE;

    fp->cliffcatch_wait = 0;
    fp->tics_since_last_z = 0;

    fp->acid_wait = fp->twister_wait = fp->tarucann_wait = fp->damagefloor_wait = 0;

    fp->unk_ft_0x7AC = 0;
    fp->attack_damage = 0;
    fp->attack_count = 0;
    fp->attack_shield_push = 0;
    fp->shield_damage = 0;
    fp->damage_lag = 0;
    fp->damage_queue = 0;
    fp->damage_player = -1;
    fp->damage_object_class = 0;
    fp->damage_object_kind = 0;
    fp->damage_count = 0;
    fp->damage_kind = nFTDamageKindDefault;
    fp->damage_heal = 0;
    fp->damage_joint_id = 0;
    fp->invincible_tics = 0;
    fp->intangible_tics = 0;
    fp->star_invincible_tics = 0;

    fp->hitstatus = nGMHitStatusNormal;
    fp->star_hitstatus = nGMHitStatusNormal;
    fp->special_hitstatus = nGMHitStatusNormal;

    fp->throw_gobj = NULL;
    fp->catch_gobj = NULL;
    fp->capture_gobj = NULL;
    fp->is_catch_or_capture = FALSE;

    fp->item_gobj = NULL;

    fp->reflect_lr = 0;
    fp->absorb_lr = 0;

    fp->reflect_damage = 0;

    fp->special_coll = NULL;

    fp->attack1_followup_frames = 0.0F;
    fp->unk_ft_0x7A0 = 0.0F;
    fp->attack_knockback = 0.0F;
    fp->attack_rebound = 0.0F;
    fp->damage_knockback_stack = 0.0F;
    fp->knockback_resist_status = 0.0F;
    fp->knockback_resist_passive = 0.0F;
    fp->damage_knockback = 0.0F;
    fp->hitlag_mul = 1.0F;
    fp->shield_heal_wait = 10.0F;

    fp->is_fastfall = FALSE;

    fp->player_num = gFTManagerPlayersNum++;

    fp->public_knockback = 0.0F;

    fp->is_hitstun = FALSE;
    fp->is_use_animlocks = FALSE;

    fp->shuffle_frame_index = fp->shuffle_index_max = 0;

    fp->is_use_fogcolor = FALSE;

    fp->is_shuffle_electric = FALSE;
    fp->shuffle_tics = 0;

    fp->motion_attack_id = nFTMotionAttackIDNone;
    fp->motion_count = 0;
    fp->stat_flags.attack_id = nFTStatusAttackIDNone;
    fp->stat_flags.is_smash_attack = fp->stat_flags.ga = fp->stat_flags.is_projectile = 0;

    fp->stat_count = fp->damage_stat_count = 0;
    fp->damage_stat_flags = fp->stat_flags;

    fp->afterimage.desc_id = 0;

    DObjGetStruct(fighter_gobj)->translate.vec.f = desc->pos;
    scale = attr->size;
    RMX_INIT_SIZE();
    DObjGetStruct(fighter_gobj)->scale.vec.f.z = scale;
    RMX_INIT_COLOR();
    DObjGetStruct(fighter_gobj)->scale.vec.f.y = scale;
    DObjGetStruct(fighter_gobj)->scale.vec.f.x = scale;

    if (fp->pkind != nFTPlayerKindDemo)
    {
        sb32 is_collide_floor = mpCollisionCheckProjectFloor
        (
            &DObjGetStruct(fighter_gobj)->translate.vec.f,
            &fp->coll_data.floor_line_id,
            &fp->coll_data.floor_dist,
            &fp->coll_data.floor_flags,
            &fp->coll_data.floor_angle
        );

        if (is_collide_floor == FALSE)
        {
            fp->coll_data.floor_line_id = -1;
        }
        if ((is_collide_floor != FALSE) && (fp->coll_data.floor_dist > -300.0F) && (fp->fkind != nFTKindBoss))
        {
            fp->ga = nMPKineticsGround;

            DObjGetStruct(fighter_gobj)->translate.vec.f.y += fp->coll_data.floor_dist;

            fp->coll_data.floor_dist = 0;
        }
        else
        {
            fp->ga = nMPKineticsAir;
            fp->jumps_used = 1;
        }
    }
    else
    {
        fp->ga = nMPKineticsAir;
        fp->jumps_used = 1;
    }
    fp->coll_data.pos_prev = DObjGetStruct(fighter_gobj)->translate.vec.f;

    if ((u32)fp->fkind < 97)
    {
        rmxInitialScript(fighter_gobj, fp, desc);
    }
    ftParamClearAttackCollAll(fighter_gobj);
    ftParamSetHitStatusPartAll(fighter_gobj, nGMHitStatusNormal);
    ftParamResetFighterColAnim(fighter_gobj);
}

/* Keep the caller check independent of the large body's spills. This
 * single-call O32 wrapper saves only ra, directly below a0's home slot. */
void rmxHP_ftManagerInitFighter(GObj *fighter_gobj, FTDesc *desc)
{
    rmxInitFighter(fighter_gobj, desc, RMX_INIT_CALLER());
}
