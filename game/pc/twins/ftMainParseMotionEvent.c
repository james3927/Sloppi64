/* SRD twin of src/remix/hook-parents/ftMainParseMotionEvent.c (written by make_twin.py).
 * source-sha256-lf: 3c651a6c433dc6192dd5660ba9ace1e8a5a4b7591166fd67863d644a8e50d7af
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainParseMotionEvent -> BSR's ftMainParseMotionEvent through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftMainParseMotionEvent (vanilla 0x800DF0F0, ovl2, ROM 0x05A8F0, 4536 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftmain.c, with all 12 Remix 2.0.1 hooks folded in:
//
//   0x800DF1F0  Command.create_hitbox_ (src/Command.asm), fragment 0x80470038, 116 bytes.
//               Resets Command hitbox_dir_table[port][attack_id] = 0 and hitbox_fgm_table[port][attack_id] = -1.
//   0x800DF34C  Size.fix_damage_ (src/Size.asm), fragment 0x805053B4, 268 bytes.
//               Applies Charged Smash multiplier (1.0F + charge * 0x3BDA740E, cvt.w.s) when
//               Toggles.entry_charged_smashes[1] != 0 and status_id in [202, 208] or (item_gobj != NULL and
//               status_id in {128, 136, 140}), then scales damage by 0x3F330000 (<= 1.0) or 0x3FA60000 (> 1.0)
//               when Size.multiplier_table[port] != 1.0F (cvt.w.s).
//   0x800DF394  Size.fix_size_._create_hitbox (src/Size.asm), fragment 0x80505304, 88 bytes.
//               Scales MakeAttack2 size by Size.multiplier_table[port] (trunc.w.s) before * 0.5F.
//   0x800DF424  Knockback.get_angle_hitbox_ (src/Knockback.asm), fragment 0x8050BB40, 88 bytes.
//               When Knockback.state_table[port] != 0, reads angle from Knockback.random_table[port][status_id].
//   0x800DF6AC  Size.fix_size_._change_hitbox_size (src/Size.asm), fragment 0x8050535C, 88 bytes.
//               Scales SetAttackCollSize size by Size.multiplier_table[port] (trunc.w.s) before * 0.5F.
//   0x800DF864  SFXReplace.sfx_replace (src/SFXReplace.asm), fragment 0x8051812C, 280 bytes.
//               On screens {0x16, 0x36, 0x77} and stages {0x32, 0x62}, replaces FGM IDs matching
//               STEP/LAND/HARDLAND_SOUND_TABLE with 0x602/0x603/0x604.
//   0x800DF86C  Japan.japanese_sfx_ (src/Japan.asm), fragment 0x804E7E88, 216 bytes.
//               Remaps 9 vanilla FGM IDs to Japanese equivalents when Toggles.entry_japanese_sounds == 1 or
//               (default && Character.sound_type.table[fkind_lo] == 1).
//   0x800DF874  Sonic.classic_fgm_patch_1_ (src/Sonic/Sonic.asm), fragment 0x80563728, 132 bytes.
//               For Classic Sonic (fkind == 0x3B && Sonic.classic_table[port] != 0), remaps 6 FGM IDs.
//   0x800DF8C4  Sonic.classic_fgm_patch_2_ (src/Sonic/Sonic.asm), fragment 0x805637AC, 84 bytes.
//               For Classic Sonic in PlayLoopSFXStoreInfo, remaps 0x3D8 -> 0x3DE and 0x3DA -> 0x3E2.
//   0x800DF940  Sonic.classic_voice_patch_1_ (src/Sonic/Sonic.asm), fragment 0x80563800, 60 bytes.
//               Skips ftParamPlayVoice for Classic Sonic.
//   0x800DF9A4  Sonic.classic_voice_patch_2_ (src/Sonic/Sonic.asm), fragment 0x8056383C, 60 bytes.
//               Skips ftParamPlayLoopSFX (loop voice) for Classic Sonic.
//   0x800DFE7C  Character.setup.thrown_redirect_fix_ (src/Character.asm), fragment 0x80497114, 52 bytes.
//               Redirects fp->throw_fkind through Character.thrown_hitbox.table in SetDamageThrown.
//
// Remix `j`/`jal` into [0x800DF0F0, 0x800E02A8): only the folded fragments' own returns. Zero external interior jumps.
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

extern u32 *rmxCommandHitboxDirTable[];         // Command.hitbox_direction_.apply_direction_.hitbox_dir_table
extern s16 *rmxCommandHitboxFGMTable[];         // Command.set_hitbox_fgm_.apply_fgm_.hitbox_fgm_table
extern u32 rmxToggleEntryChargedSmashes[];      // Toggles.entry_charged_smashes
extern s32 rmxChargeSmashFighterArray[];        // ChargeSmashAttacks.charged_smash_fighter_array (stride 2 s32s/port)
extern f32 rmxSizeMultiplierTable[];            // Size.multiplier_table
extern u32 rmxKnockbackStateTable[];            // Knockback.state_table
extern u16 *rmxKnockbackRandomTable[];          // Knockback.random_table
extern u32 rmxSfxReplaceStepTable[];            // SFXReplace.STEP_SOUND_TABLE
extern u32 rmxSfxReplaceLandTable[];            // SFXReplace.LAND_SOUND_TABLE
extern u32 rmxSfxReplaceHardlandTable[];        // SFXReplace.HARDLAND_SOUND_TABLE
extern u32 rmxToggleEntryJapaneseSounds[];      // Toggles.entry_japanese_sounds
extern u8 rmxCharacterSoundTypeTable[];         // Character.sound_type.table
extern u8 rmxSonicClassicTable[];               // Sonic.classic_table
extern s32 rmxCharacterThrownHitboxTable[];     // Character.thrown_hitbox.table

#define RMX_CHARGE_SMASH_SCALE 0.006666666828095913F // 0x3BDA740E
#define RMX_SIZE_DMG_TINY      0.69921875F           // 0x3F330000
#define RMX_SIZE_DMG_GIANT     1.296875F             // 0x3FA60000
#define RMX_FTKIND_SONIC       0x3B

static s32 rmxPmeFixDamage(FTStruct *fp, s32 dmg);
static u32 rmxPmeFilterFgm(FTStruct *fp, u32 sfx_id);

// 0x800DF0F0
void rmxHP_ftMainParseMotionEvent(GObj *fighter_gobj, FTStruct *fp, FTMotionScript *ms, u32 ev_kind)
{
    s32 unused1;
    s32 effect_id;
    s32 i, j;
    s32 unused2;
    FTAttackColl *attack_coll;
    s32 attack_id;
    s32 group_id;
    u32 sfx_id;
    s32 joint_id;
    Vec3f effect_offset;
    Vec3f effect_scatter;
    u32 flag;
    Vec3f damage_coll_offset;
    Vec3f damage_coll_size;
    FTAttributes *attr;
    FTMotionDamageScript *p_damage;
    s32 fkind;
    s32 script_id;
    s32 slope_contour;
    sb32 unused3;

    switch (ev_kind)
    {
    case nFTMotionEventEnd:
        ms->p_script = NULL;
        break;

    case nFTMotionEventSyncWait:
        ms->script_wait += ftMotionEventCast(ms, FTMotionEventDefault)->value;

        ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventAsyncWait:
        ms->script_wait = ftMotionEventCast(ms, FTMotionEventDefault)->value - fighter_gobj->anim_frame;

        ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventMakeAttackColl:
    case nFTMotionEventMakeAttackCollScaled:
        if (fp->pkind != nFTPlayerKindDemo)
        {
            sb32 is_scale = (ev_kind == nFTMotionEventMakeAttackCollScaled) ? TRUE : FALSE;

            attack_id = ftMotionEventCast(ms, FTMotionEventMakeAttack1)->attack_id;

            // Command.create_hitbox_ (0x80470038)
            rmxCommandHitboxDirTable[fp->player][attack_id] = 0;
            rmxCommandHitboxFGMTable[fp->player][attack_id] = -1;

            attack_coll = &fp->attack_colls[attack_id];

            if ((attack_coll->attack_state == nGMAttackStateOff) || (attack_coll->group_id != ftMotionEventCast(ms, FTMotionEventMakeAttack1)->group_id))
            {
                attack_coll->group_id = ftMotionEventCast(ms, FTMotionEventMakeAttack1)->group_id;
                attack_coll->attack_state = nGMAttackStateNew;
                fp->is_attack_active = TRUE;

                for (i = 0; i < ARRAY_COUNT(fp->attack_colls); i++)
                {
                    if ((i != attack_id) && (fp->attack_colls[i].attack_state != nGMAttackStateOff) && (attack_coll->group_id == fp->attack_colls[i].group_id))
                    {
                        for (j = 0; j < ARRAY_COUNT(attack_coll->attack_records); j++)
                        {
                            attack_coll->attack_records[j] = fp->attack_colls[i].attack_records[j];
                        }
                        break;
                    }
                }
                if (i == ARRAY_COUNT(fp->attack_colls))
                {
                    ftParamClearAttackRecordID(fp, attack_id);
                }
            }
            attack_coll->joint_id = ftParamGetJointID(fp, ftMotionEventCast(ms, FTMotionEventMakeAttack1)->joint_id);
            attack_coll->joint = fp->joints[attack_coll->joint_id];

            // Size.fix_damage_ (0x805053B4)
            attack_coll->damage = rmxPmeFixDamage(fp, ftMotionEventCast(ms, FTMotionEventMakeAttack1)->damage);

            attack_coll->can_rebound = ftMotionEventCast(ms, FTMotionEventMakeAttack1)->can_rebound;
            attack_coll->element = ftMotionEventCast(ms, FTMotionEventMakeAttack1)->element;

            ftMotionEventAdvance(ms, FTMotionEventMakeAttack1);

            // Size.fix_size_._create_hitbox (0x80505304)
            attack_coll->size = (f32)(s32)((f32)(s32)ftMotionEventCast(ms, FTMotionEventMakeAttack2)->size * rmxSizeMultiplierTable[fp->player]) * 0.5F;
            attack_coll->offset.x = ftMotionEventCast(ms, FTMotionEventMakeAttack2)->off_x;

            ftMotionEventAdvance(ms, FTMotionEventMakeAttack2);

            attack_coll->offset.y = ftMotionEventCast(ms, FTMotionEventMakeAttack3)->off_y;
            attack_coll->offset.z = ftMotionEventCast(ms, FTMotionEventMakeAttack3)->off_z;

            ftMotionEventAdvance(ms, FTMotionEventMakeAttack3);

            // Knockback.get_angle_hitbox_ (0x8050BB40)
            if (rmxKnockbackStateTable[fp->player] != 0)
            {
                attack_coll->angle = rmxKnockbackRandomTable[fp->player][fp->status_id];
            }
            else
            {
                attack_coll->angle = ftMotionEventCast(ms, FTMotionEventMakeAttack4)->angle;
            }
            attack_coll->knockback_scale = ftMotionEventCast(ms, FTMotionEventMakeAttack4)->knockback_scale;
            attack_coll->knockback_weight = ftMotionEventCast(ms, FTMotionEventMakeAttack4)->knockback_weight;

            attack_coll->is_hit_air = ftMotionEventCast(ms, FTMotionEventMakeAttack4)->is_hit_ground_air & 1;
            attack_coll->is_hit_ground = (ftMotionEventCast(ms, FTMotionEventMakeAttack4)->is_hit_ground_air & 2) >> 1;

            ftMotionEventAdvance(ms, FTMotionEventMakeAttack4);

            attack_coll->shield_damage = ftMotionEventCast(ms, FTMotionEventMakeAttack5)->shield_damage;

            attack_coll->fgm_level = ftMotionEventCast(ms, FTMotionEventMakeAttack5)->fgm_level;
            attack_coll->fgm_kind = ftMotionEventCast(ms, FTMotionEventMakeAttack5)->fgm_kind;

            attack_coll->knockback_base = ftMotionEventCast(ms, FTMotionEventMakeAttack5)->knockback_base;

            ftMotionEventAdvance(ms, FTMotionEventMakeAttack5);

            attack_coll->is_scale_pos = is_scale;

            attack_coll->motion_attack_id = fp->motion_attack_id;

            attack_coll->motion_count = fp->motion_count;

            attack_coll->damage = ftParamGetStaledDamage(fp->player, attack_coll->damage, attack_coll->motion_attack_id, attack_coll->motion_count);
        }
        else ftMotionEventAdvance(ms, FTMotionEventMakeAttack);
        break;

    case nFTMotionEventSetAttackCollOffset:
        attack_id = ftMotionEventCast(ms, FTMotionEventSetAttackOffset1)->attack_id;

        attack_coll = &fp->attack_colls[attack_id];

        attack_coll->offset.x = ftMotionEventCast(ms, FTMotionEventSetAttackOffset1)->off_x;

        ftMotionEventAdvance(ms, FTMotionEventSetAttackOffset1);

        attack_coll->offset.y = ftMotionEventCast(ms, FTMotionEventSetAttackOffset2)->off_y;
        attack_coll->offset.z = ftMotionEventCast(ms, FTMotionEventSetAttackOffset2)->off_z;

        ftMotionEventAdvance(ms, FTMotionEventSetAttackOffset2);
        break;

    case nFTMotionEventSetAttackCollDamage:
        if (fp->pkind != nFTPlayerKindDemo)
        {
            attack_id = ftMotionEventCast(ms, FTMotionEventSetAttackCollDamage)->attack_id;

            fp->attack_colls[attack_id].damage = ftMotionEventCast(ms, FTMotionEventSetAttackCollDamage)->damage;

            ftMotionEventAdvance(ms, FTMotionEventSetAttackCollDamage);

            fp->attack_colls[attack_id].damage = ftParamGetStaledDamage(fp->player, fp->attack_colls[attack_id].damage, fp->attack_colls[attack_id].motion_attack_id, fp->attack_colls[attack_id].motion_count);
        }
        else ftMotionEventAdvance(ms, FTMotionEventSetAttackCollDamage);
        break;

    case nFTMotionEventSetAttackCollSize:
        attack_id = ftMotionEventCast(ms, FTMotionEventSetAttackCollSize)->attack_id;

        // Size.fix_size_._change_hitbox_size (0x8050535C)
        fp->attack_colls[attack_id].size = (f32)(s32)((f32)(s32)ftMotionEventCast(ms, FTMotionEventSetAttackCollSize)->size * rmxSizeMultiplierTable[fp->player]) * 0.5F;

        ftMotionEventAdvance(ms, FTMotionEventSetAttackCollSize);
        break;

    case nFTMotionEventSetAttackCollSoundLevel:
        attack_id = ftMotionEventCast(ms, FTMotionEventSetAttackCollSound)->attack_id;

        fp->attack_colls[attack_id].fgm_level = ftMotionEventCast(ms, FTMotionEventSetAttackCollSound)->fgm_level;

        ftMotionEventAdvance(ms, FTMotionEventSetAttackCollSound);
        break;

    case nFTMotionEventRefreshAttackCollID:
        attack_id = ftMotionEventCast(ms, FTMotionEventDefault)->value;

        ftMotionEventAdvance(ms, FTMotionEventDefault);

        ftParamRefreshAttackCollID(fighter_gobj, attack_id);
        break;

    case nFTMotionEventClearAttackCollID:
        attack_id = ftMotionEventCast(ms, FTMotionEventDefault)->value;

        ftMotionEventAdvance(ms, FTMotionEventDefault);

        fp->attack_colls[attack_id].attack_state = nGMAttackStateOff;
        break;

    case nFTMotionEventClearAttackCollAll:
        ftParamClearAttackCollAll(fighter_gobj);

        ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventSetThrow:
        ftMotionEventAdvance(ms, FTMotionEventSetThrow1);

        fp->throw_desc = RMX_RT(FTThrowHitDesc *, ftMotionEventCast(ms, FTMotionEventSetThrow2)->throw_desc);

        ftMotionEventAdvance(ms, FTMotionEventSetThrow2);
        break;

    case nFTMotionEventPlayFGMStoreInfo:
        if (!(fp->is_muted))
        {
            fp->p_sfx = func_800269C0_275C0(ftMotionEventCastAdvance(ms, FTMotionEventDefault)->value);

            fp->sfx_id = (fp->p_sfx != NULL) ? fp->p_sfx->sfx_id : 0;
        }
        else ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventPlayFGM:
        if (!(fp->is_muted))
        {
            sfx_id = ftMotionEventCastAdvance(ms, FTMotionEventDefault)->value & 0xFFFF;
            sfx_id = rmxPmeFilterFgm(fp, sfx_id);
            func_800269C0_275C0(sfx_id);
        }
        else ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventPlayLoopSFXStoreInfo:
        if (!(fp->is_muted))
        {
            sfx_id = ftMotionEventCastAdvance(ms, FTMotionEventDefault)->value & 0xFFFF;

            // Sonic.classic_fgm_patch_2_ (0x805637AC)
            if ((fp->fkind == RMX_FTKIND_SONIC) && (rmxSonicClassicTable[fp->player] != 0))
            {
                if (sfx_id == 0x3D8) sfx_id = 0x3DE;
                else if (sfx_id == 0x3DA) sfx_id = 0x3E2;
            }
            ftParamPlayLoopSFX(fp, sfx_id);
        }
        else ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventStopLoopSFX:
        ftParamStopLoopSFX(fp), ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventPlayVoiceStoreInfo:
        if (!(fp->is_muted) && (fp->attr->is_have_voice))
        {
            sfx_id = ftMotionEventCastAdvance(ms, FTMotionEventDefault)->value & 0xFFFF;

            // Sonic.classic_voice_patch_1_ (0x80563800)
            if (!((fp->fkind == RMX_FTKIND_SONIC) && (rmxSonicClassicTable[fp->player] != 0)))
            {
                ftParamPlayVoice(fp, sfx_id);
            }
        }
        else ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventPlayLoopVoiceStoreInfo:
        if (!(fp->is_muted) && (fp->attr->is_have_voice))
        {
            sfx_id = ftMotionEventCastAdvance(ms, FTMotionEventDefault)->value & 0xFFFF;

            // Sonic.classic_voice_patch_2_ (0x8056383C)
            if (!((fp->fkind == RMX_FTKIND_SONIC) && (rmxSonicClassicTable[fp->player] != 0)))
            {
                ftParamPlayLoopSFX(fp, sfx_id);
            }
        }
        else ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventPlaySmashVoice:
        if (!(fp->is_muted))
        {
            ftParamPlayVoice(fp, fp->attr->smash_sfx[syUtilsRandIntRange(ARRAY_COUNT(fp->attr->smash_sfx))]);

            ftMotionEventAdvance(ms, FTMotionEventDefault);
        }
        else ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventSetAirJumpAdd:
        fp->ga = nMPKineticsAir;

        fp->physics.vel_air.z = DObjGetStruct(fighter_gobj)->translate.vec.f.z = 0.0F;

        fp->jumps_used++;

        ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventSetAirJumpMax:
        attr = fp->attr;

        fp->ga = nMPKineticsAir;

        fp->physics.vel_air.z = DObjGetStruct(fighter_gobj)->translate.vec.f.z = 0.0F;

        fp->jumps_used = attr->jumps_max;

        ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventEffect:
    case nFTMotionEventEffectItemHold:
        if (!(fp->is_effect_skip))
        {
            sb32 is_hold = (ev_kind == nFTMotionEventEffectItemHold) ? TRUE : FALSE;

            joint_id = ftParamGetJointID(fp, ftMotionEventCast(ms, FTMotionEventMakeEffect1)->joint_id);
            effect_id = ftMotionEventCast(ms, FTMotionEventMakeEffect1)->effect_id;
            flag = ftMotionEventCast(ms, FTMotionEventMakeEffect1)->flag;

            ftMotionEventAdvance(ms, FTMotionEventMakeEffect1);

            effect_offset.x = ftMotionEventCast(ms, FTMotionEventMakeEffect2)->off_x;
            effect_offset.y = ftMotionEventCast(ms, FTMotionEventMakeEffect2)->off_y;

            ftMotionEventAdvance(ms, FTMotionEventMakeEffect2);

            effect_offset.z = ftMotionEventCast(ms, FTMotionEventMakeEffect3)->off_z;
            effect_scatter.x = ftMotionEventCast(ms, FTMotionEventMakeEffect3)->rng_x;

            ftMotionEventAdvance(ms, FTMotionEventMakeEffect3);

            effect_scatter.y = ftMotionEventCast(ms, FTMotionEventMakeEffect4)->rng_y;
            effect_scatter.z = ftMotionEventCast(ms, FTMotionEventMakeEffect4)->rng_z;

            ftMotionEventAdvance(ms, FTMotionEventMakeEffect4);

            ftParamMakeEffect(fighter_gobj, effect_id, joint_id, &effect_offset, &effect_scatter, fp->lr, is_hold, flag);
        }
        else ftMotionEventAdvance(ms, FTMotionEventMakeEffect);
        break;

    case nFTMotionEventSetHitStatusPartAll:
        ftParamSetHitStatusPartAll(fighter_gobj, ftMotionEventCast(ms, FTMotionEventDefault)->value);

        ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventSetHitStatusPartID:
        ftParamSetHitStatusPartID(fighter_gobj, ftParamGetJointID(fp, ftMotionEventCast(ms, FTMotionEventSetHitStatusPartID)->joint_id), ftMotionEventCast(ms, FTMotionEventSetHitStatusPartID)->hitstatus);

        ftMotionEventAdvance(ms, FTMotionEventSetHitStatusPartID);
        break;

    case nFTMotionEventSetHitStatusAll:
        ftParamSetHitStatusAll(fighter_gobj, ftMotionEventCast(ms, FTMotionEventDefault)->value);

        ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventResetDamageCollPartAll:
        ftParamResetFighterDamageCollsAll(fighter_gobj);

        ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventSetDamageCollPartID:
        joint_id = ftParamGetJointID(fp, ftMotionEventCast(ms, FTMotionEventSetDamageCollPartID1)->joint_id);

        ftMotionEventAdvance(ms, FTMotionEventSetDamageCollPartID1);

        damage_coll_offset.x = ftMotionEventCast(ms, FTMotionEventSetDamageCollPartID2)->off_x;
        damage_coll_offset.y = ftMotionEventCast(ms, FTMotionEventSetDamageCollPartID2)->off_y;

        ftMotionEventAdvance(ms, FTMotionEventSetDamageCollPartID2);

        damage_coll_offset.z = ftMotionEventCast(ms, FTMotionEventSetDamageCollPartID3)->off_z;
        damage_coll_size.x = ftMotionEventCast(ms, FTMotionEventSetDamageCollPartID3)->size_x;

        ftMotionEventAdvance(ms, FTMotionEventSetDamageCollPartID3);

        damage_coll_size.y = ftMotionEventCast(ms, FTMotionEventSetDamageCollPartID4)->size_y;
        damage_coll_size.z = ftMotionEventCast(ms, FTMotionEventSetDamageCollPartID4)->size_z;

        ftMotionEventAdvance(ms, FTMotionEventSetDamageCollPartID4);

        ftParamModifyDamageCollID(fighter_gobj, joint_id, &damage_coll_offset, &damage_coll_size);
        break;

    case nFTMotionEventLoopBegin:
        ms->p_goto[ms->script_id] = lbRelocGetFileData(void*, ms->p_script, sizeof(FTMotionEventDefault));

        ms->script_id++;

        ms->loop_count[ms->script_id++ - 1] = ftMotionEventCast(ms, FTMotionEventDefault)->value, ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventLoopEnd:
        RMX_LE(ms)
        if (--ms->loop_count[ms->script_id - 2] != 0)
        {
            ms->p_script = ms->p_goto[ms->script_id - 2];
        }
        else ftMotionEventAdvance(ms, FTMotionEventDefault), ms->script_id -= 2;
        break;

    case nFTMotionEventSubroutine:
        ftMotionEventAdvance(ms, FTMotionEventSubroutine1);

        ms->p_goto[ms->script_id] = lbRelocGetFileData(void*, ms->p_script, sizeof(FTMotionEventSubroutine2));

        ms->script_id++;

        ms->p_script = RMX_RT(void *, ftMotionEventCast(ms, FTMotionEventSubroutine2)->p_goto);
        break;

    case nFTMotionEventSetDamageThrown:
        if (fp->throw_gobj != NULL)
        {
            // Character.setup.thrown_redirect_fix_ (0x80497114)
            fkind = rmxCharacterThrownHitboxTable[fp->throw_fkind];

            ftMotionEventAdvance(ms, FTMotionEventSetDamageThrown1);

            p_damage = RMX_RT(void *, ftMotionEventCast(ms, FTMotionEventSetDamageThrown2)->p_subroutine);

            if (RMX_RT(void *, p_damage->p_script[fp->status_vars.common.damage.script_id][fkind]) != NULL)
            {
                ms->p_goto[ms->script_id] = lbRelocGetFileData(void*, ms->p_script, sizeof(FTMotionEventSetDamageThrown2));

                ms->script_id++;

                ms->p_script = RMX_RT(void *, p_damage->p_script[fp->status_vars.common.damage.script_id][fkind]);
            }
            else ftMotionEventAdvance(ms, FTMotionEventSetDamageThrown2);
        }
        else ftMotionEventAdvance(ms, FTMotionEventSetDamageThrown);
        break;

    case nFTMotionEventReturn:
        ms->p_script = ms->p_goto[--ms->script_id];
        break;

    case nFTMotionEventGoto:
        ftMotionEventAdvance(ms, FTMotionEventGoto1);

        ms->p_script = RMX_RT(void *, ftMotionEventCast(ms, FTMotionEventGoto2)->p_goto);
        break;

    case nFTMotionEventSetParallelScript:
        ftMotionEventAdvance(ms, FTMotionEventParallel1);

        if (fp->motion_scripts[0][1].p_script == NULL)
        {
            fp->motion_scripts[0][1].p_script = fp->motion_scripts[1][1].p_script = RMX_RT(void *, ftMotionEventCast(ms, FTMotionEventParallel2)->p_goto);
            fp->motion_scripts[0][1].script_wait = fp->motion_scripts[1][1].script_wait = DObjGetStruct(fighter_gobj)->anim_speed - fighter_gobj->anim_frame;
            fp->motion_scripts[0][1].script_id = fp->motion_scripts[1][1].script_id = 0;
        }
        ftMotionEventAdvance(ms, FTMotionEventParallel2);
        break;

    case nFTMotionEventPauseScript:
        ftMotionEventAdvance(ms, FTMotionEventDefault);

        ms->script_wait = F32_MAX;
        break;

    case nFTMotionEventSetModelPartID:
        ftParamSetModelPartID
        (
            fighter_gobj,
            ftParamGetJointID(fp, ftMotionEventCast(ms, FTMotionEventSetModelPartID)->joint_id),
            ftMotionEventCast(ms, FTMotionEventSetModelPartID)->modelpart_id
        );
        ftMotionEventAdvance(ms, FTMotionEventSetModelPartID);
        break;

    case nFTMotionEventResetModelPartAll:
        ftParamResetModelPartAll(fighter_gobj);

        ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventHideModelPartAll:
        ftParamHideModelPartAll(fighter_gobj);

        ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventSetTexturePartID:
        ftParamSetTexturePartID
        (
            fighter_gobj,
            ftMotionEventCast(ms, FTMotionEventSetTexturePartID)->texturepart_id,
            ftMotionEventCast(ms, FTMotionEventSetTexturePartID)->frame
        );
        ftMotionEventAdvance(ms, FTMotionEventSetTexturePartID);
        break;

    case nFTMotionEventSetColAnim:
        ftParamCheckSetFighterColAnimID
        (
            fighter_gobj,
            ftMotionEventCast(ms, FTMotionEventSetColAnimID)->colanim_id,
            ftMotionEventCast(ms, FTMotionEventSetColAnimID)->length
        );
        ftMotionEventAdvance(ms, FTMotionEventSetColAnimID);
        break;

    case nFTMotionEventResetColAnim:
        ftParamResetStatUpdateColAnim(fighter_gobj);

        ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventSetFlag0:
        fp->motion_vars.flags.flag0 = ftMotionEventCast(ms, FTMotionEventDefault)->value;

        ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventSetFlag1:
        fp->motion_vars.flags.flag1 = ftMotionEventCast(ms, FTMotionEventDefault)->value;

        ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventSetFlag2:
        fp->motion_vars.flags.flag2 = ftMotionEventCast(ms, FTMotionEventDefault)->value;

        ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventSetFlag3:
        fp->motion_vars.flags.flag3 = ftMotionEventCast(ms, FTMotionEventDefault)->value;

        ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventSetSlopeContour:
        slope_contour = fp->slope_contour;

        fp->slope_contour = ftMotionEventCastAdvance(ms, FTMotionEventSetSlopeContour)->flags;

        if (!(slope_contour & fp->slope_contour & FTSLOPECONTOUR_FLAG_FULL))
        {
            DObjGetStruct(fighter_gobj)->rotate.vec.f.x = F_CLC_DTOR32(0.0F);
        }
        break;

    case nFTMotionEventHideItem:
        fp->is_item_show = ftMotionEventCast(ms, FTMotionEventDefault)->value;

        ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;

    case nFTMotionEventSetAfterImage:
        fp->afterimage.is_itemswing = ftMotionEventCast(ms, FTMotionEventSetAfterImage)->is_itemswing;
        fp->afterimage.drawstatus = ftMotionEventCast(ms, FTMotionEventSetAfterImage)->drawstatus;

        ftMotionEventAdvance(ms, FTMotionEventSetAfterImage);
        break;

    case nFTMotionEventMakeRumble:
        if (fp->pkind != nFTPlayerKindDemo)
        {
            ftParamMakeRumble
            (
                fp,
                ftMotionEventCast(ms, FTMotionEventMakeRumble)->rumble_id,
                ftMotionEventCast(ms, FTMotionEventMakeRumble)->length
            );
        }
        ftMotionEventAdvance(ms, FTMotionEventMakeRumble);
        break;

    case nFTMotionEventStopRumble:
        if (fp->pkind != nFTPlayerKindDemo)
        {
            gmRumbleStopRumbleID(fp->player, ftMotionEventCast(ms, FTMotionEventDefault)->value);
        }
        ftMotionEventAdvance(ms, FTMotionEventDefault);
        break;
    }
}

static s32 rmxCvtWS(f32 x)
{
    s32 neg = 0;
    s32 n;
    f32 frac;

    if (x < 0.0F)
    {
        neg = 1;
        x = -x;
    }
    n = (s32)x;
    frac = x - (f32)n;
    if ((frac > 0.5F) || ((frac == 0.5F) && (n & 1)))
    {
        n++;
    }
    return neg ? -n : n;
}

static s32 rmxPmeFixDamage(FTStruct *fp, s32 dmg)
{
    s32 charge;
    f32 scale;
    f32 dmg_mul;

    if (rmxToggleEntryChargedSmashes[1] != 0)
    {
        if (((fp->status_id >= 202) && (fp->status_id < 209)) ||
            ((fp->item_gobj != NULL) && ((fp->status_id == 128) || (fp->status_id == 136) || (fp->status_id == 140))))
        {
            charge = rmxChargeSmashFighterArray[fp->player * 2];
            if (charge != 0)
            {
                dmg_mul = 1.0F + ((f32)charge * RMX_CHARGE_SMASH_SCALE);
                dmg = rmxCvtWS((f32)dmg * dmg_mul);
            }
        }
    }
    scale = rmxSizeMultiplierTable[fp->player];
    if (scale != 1.0F)
    {
        dmg_mul = (scale <= 1.0F) ? RMX_SIZE_DMG_TINY : RMX_SIZE_DMG_GIANT;
        dmg = rmxCvtWS(dmg_mul * (f32)dmg);
    }
    return dmg;
}

static u32 rmxPmeFilterFgm(FTStruct *fp, u32 sfx_id)
{
    u32 raw_sfx;
    u8 screen;
    u8 stage;
    u32 *tbl;
    u32 jp_delta;
    u32 jp_toggle;

    // SFXReplace.sfx_replace (0x8051812C)
    screen = gSCManagerSceneData.scene_curr;
    if ((screen == 0x16) || (screen == 0x36) || (screen == 0x77))
    {
        stage = gSCManagerBattleState->gkind;
        if ((stage == 0x32) || (stage == 0x62))
        {
            raw_sfx = sfx_id;
            for (tbl = rmxSfxReplaceStepTable; *tbl != 0; tbl++)
            {
                if (*tbl == raw_sfx)
                {
                    sfx_id = 0x602;
                    goto sfx_replace_done;
                }
            }
            for (tbl = rmxSfxReplaceLandTable; *tbl != 0; tbl++)
            {
                if (*tbl == raw_sfx)
                {
                    sfx_id = 0x603;
                    goto sfx_replace_done;
                }
            }
            for (tbl = rmxSfxReplaceHardlandTable; *tbl != 0; tbl++)
            {
                if (*tbl == raw_sfx)
                {
                    sfx_id = 0x604;
                    break;
                }
            }
        }
    }
sfx_replace_done:
    // Japan.japanese_sfx_ (0x804E7E88)
    jp_delta = 0;
    if ((s32)sfx_id < 0x43)
    {
        if (sfx_id == 0x28) jp_delta = 0x6B;
        else if ((sfx_id == 0x26) || (sfx_id == 0x25)) jp_delta = 0x6C;
        else if (sfx_id == 0x22) jp_delta = 0x6E;
        else if ((sfx_id == 0x20) || (sfx_id == 0x1F)) jp_delta = 0x6F;
    }
    else if ((sfx_id == 0x45) || (sfx_id == 0x44) || (sfx_id == 0x43))
    {
        jp_delta = 0x2DE;
    }
    if (jp_delta != 0)
    {
        jp_toggle = rmxToggleEntryJapaneseSounds[1];
        if (jp_toggle == 1)
        {
            sfx_id = (sfx_id + jp_delta) & 0xFFFF;
        }
        else if ((jp_toggle != 2) && (rmxCharacterSoundTypeTable[RMX_IF(fp, fkind, 3, fkind, 0)] == 1))
        {
            sfx_id = (sfx_id + jp_delta) & 0xFFFF;
        }
    }

    // Sonic.classic_fgm_patch_1_ (0x80563728)
    if ((fp->fkind == RMX_FTKIND_SONIC) && (rmxSonicClassicTable[fp->player] != 0))
    {
        if (sfx_id == 0x3D8) sfx_id = 0x3DE;
        else if ((sfx_id == 0x3D9) || (sfx_id == 0x3DB)) sfx_id = 0x3E3;
        else if (sfx_id == 0x3DC) sfx_id = 0x3E0;
        else if (sfx_id == 0x3DD) sfx_id = 0x3E1;
        else if (sfx_id == 0x3FC) sfx_id = 0x3FD;
    }
    return sfx_id;
}
