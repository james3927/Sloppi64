/* SRD twin of src/remix/hook-parents/ftParamMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: 148ae625dc84fa6c6b02aebd482b742d2070dab8309ecd066d3eb15f20112cd5
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamMakeEffect -> BSR's ftParamMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamMakeEffect (vanilla 0x800EABDC, ovl2, ROM 0x0663DC, 1984 bytes). Fighter effect spawner: picks a
// joint position, then switches on effect_id (the GFX command id of a moveset script) and calls the efManager spawner.
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftparam.c with every Remix 2.0.1 patch inside it folded in:
//   0x800EABF4  Accessibility.ParamMakeEffect (Accessibility.asm:37) j 0x80517068: stores t7 (= fp, loaded by the parent at
//               0x800EABF0) into Accessibility.ParamMakeEffect.gobj (0x80517090), then the original addiu at,0x49.
//   0x800EB388  Accessibility.ParamMakeEffect.clear_gobj (Accessibility.asm:42) j 0x8051707C: stores zero to that word
//               before the epilogue (ra reload moved into the delay slot, s0 reload into the fragment). Only the paths
//               that branch to 0x800EB388 run it. The paths that branch to 0x800EB38C (QuakeMag0/1/2 on a demo fighter,
//               YoshiEggEscape on a fighter that is not a Yoshi) skip it and leave the word set: the C returns early
//               there. (They also skip the s0 reload, because Remix put "lw ra" at 0x800EB38C; s0 = &pos then leaks to the
//               caller. C cannot express that and no caller reads s0.)
//   0x800EAC10  DKShared.fully_charged_check_ (dkshared.asm:203) jal 0x8053BCE4: ChargeSparkle fkind switch, DK arm
//               (0x800EAC64) also for JDK (0x2C).
//   0x800EAC18  SamusShared.fully_charged_check_ (samusshared.asm:99) jal 0x8053E904: Samus arm (0x800EAC44) also for
//               DSAMUS 0x22, JSAMUS 0x24, ESAMUS 0x33, MTWO 0x39.
//   0x800EAC24  JigglypuffKirbyShared.fully_charged_check_ (jigglypuffkirbyshared.asm:644) jal 0x8053D5A8: Kirby arm
//               (0x800EAC84) also for JKIRBY 0x30.
//               (The three delay-slot words 0x800EAC14/1C/28 are nopped inline; the fragments set at / a3 themselves.)
//   0x800EAE98  inline: sltiu at,t8,0x5C -> sltiu at,t8,0x7D, so ids 0x5C..0x7C reach the jump-table code instead of
//               returning NULL.
//   0x800EAEA4  GFX.extend_gfx_command_jump_table_ (GFX.asm:72) j 0x804709EC: ids < 0x5C use the vanilla jump table
//               (0x8012FF64); ids 0x5C..0x7C store the id in GFX.current_gfx_id (0x804709A0) and jr through
//               GFX.extended_gfx_command_jump_table[id - 0x5C] (0x80485EE0, 33 words, written by write_gfx()). Every word is
//               either a vanilla arm address of this function (the table is built from the vanilla jump table entry of the
//               base gfx id) or, for id 0x64, GFX.gfx_assembly_9 (0x80485610, add_ground_effect_gfx: the ImpactWave arm
//               with a1 = 0x20 instead of 4, current_gfx_id cleared, and fp stored at effect+0x40; it jumps back to
//               0x800EB388). The C reads the table at run time and dispatches on the word. One word (id 0x72) is
//               0x3FC90FDB, a float: the real ROM would jr to it and crash; the C treats an unknown word as "no effect".
//               The vanilla arms the words point to (all end by branching to 0x800EB388 with v1 = result):
//                 0x800EAEE8 FlameLR  0x800EAF74 DustLight(2.0)  0x800EAF8C DustHeavyDouble(1.0)
//                 0x800EB050 DustExpandSmall  0x800EB064 DustDashSmall  0x800EB178 SparkleWhite  0x800EB1A8 SparkleWhiteScale
//                 0x800EB228 Psionic  0x800EB304 HealSparkles  0x800EB328 MusicNote  0x800EB33C EggBreak
//   0x800EB0E8 / 0x800EB0F8  Size.ground_gfx.save_player_struct_ ._grounded / ._aerial (Size.asm:1429): the ImpactWave
//               jal targets become 0x80505D80 / 0x80505D90, which call efManagerImpactWaveMakeEffect / ...AirWave... with
//               a frame and then store t0 = fp (reloaded from 0x54(sp)) at effect+0x40 when the effect is non-NULL.
//   0x800EB360  YoshiShared.yoshi_shield_fix_5 (yoshishared.asm:121) j 0x8053DBB0: YoshiEggEscape runs for fkind Yoshi (6)
//               and JYOSHI (0x31); others j 0x800EB38C (see clear_gobj above).
//
// Live-in registers: none. Every fragment reads values the parent itself set (t7 = fp = fighter_gobj->user_data,
// v0/t1 = fp->fkind, at = the constant compared with, t0 = fp at sp+0x54, s0 = &pos at sp+0x48), all derivable from C.
// Callers only pass the eight vanilla arguments.
#include <ft/fighter.h>
#include <it/item.h>
#include <sc/scene.h>
#include <ft/ftcommondata.h>
#include "rmx.h"

// Remix data (bound by the manifest's data_syms)
extern FTStruct *RMX_XN(rmxAccessParamEffectFighter);  // Accessibility.ParamMakeEffect.gobj
extern s32 RMX_XN(rmxGfxCurrentGfxID);                 // GFX.current_gfx_id
extern u32 RMX_XN(rmxGfxExtendedJumpTable)[];          // GFX.extended_gfx_command_jump_table, one arm address per id 0x5C..0x7C
extern u8 RMX_XN(rmxGfxGroundEffectArm)[];             // GFX.gfx_assembly_9 (a table word, compared, never called)

#define RMX_FTKIND_DSAMUS   0x22
#define RMX_FTKIND_JSAMUS   0x24
#define RMX_FTKIND_JDK      0x2C
#define RMX_FTKIND_ESAMUS   0x33
#define RMX_FTKIND_MTWO     0x39
#define RMX_FTKIND_JKIRBY   0x30
#define RMX_FTKIND_JYOSHI   0x31

// Vanilla case addresses inside the parent, as the extended table holds them
#define RMX_ARM_FLAMELR             RMX_GFX_ID_FLAMELR()
#define RMX_ARM_DUSTLIGHTRAPID      RMX_GFX_ID_DUSTLIGHTRAPID()
#define RMX_ARM_DUSTHEAVYDOUBLE     RMX_GFX_ID_DUSTHEAVYDOUBLE()
#define RMX_ARM_DUSTEXPANDSMALL     RMX_GFX_ID_DUSTEXPANDSMALL()
#define RMX_ARM_DUSTDASHSMALL       RMX_GFX_ID_DUSTDASHSMALL()
#define RMX_ARM_SPARKLEWHITE        RMX_GFX_ID_SPARKLEWHITE()
#define RMX_ARM_SPARKLEWHITESCALE   RMX_GFX_ID_SPARKLEWHITESCALE()
#define RMX_ARM_PSIONIC             RMX_GFX_ID_PSIONIC()
#define RMX_ARM_HEALSPARKLES        RMX_GFX_ID_HEALSPARKLES()
#define RMX_ARM_MUSICNOTE           RMX_GFX_ID_MUSICNOTE()
#define RMX_ARM_EGGBREAK            RMX_GFX_ID_EGGBREAK()

// 0x800EABDC
void* rmxHP_ftParamMakeEffect(GObj *fighter_gobj, s32 effect_id, s32 joint_id, Vec3f *effect_pos, Vec3f *effect_scatter, s32 lr, sb32 is_scale_pos, u32 arg7)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    Vec3f pos;
    Vec3f effect_pos_mod;
    void *effect;
    f32 scale;
    LBParticle *pc;
    RMX_GFX_LOCAL();

    effect = NULL;

    // Accessibility.ParamMakeEffect: save fp
    RMX_GFX_BEGIN();

    switch (effect_id)
    {
    case nEFKindChargeSparkle:
        switch (fp->fkind)
        {
        case nFTKindSamus:
        case RMX_FTKIND_DSAMUS:     // SamusShared.fully_charged_check_
        case RMX_FTKIND_JSAMUS:
        case RMX_FTKIND_ESAMUS:
        case RMX_FTKIND_MTWO:
            joint_id = FTSAMUS_CHARGE_EFFECT_JOINT;

            effect_pos_mod.z = effect_pos_mod.y = 0.0F;
            effect_pos_mod.x = 180.0F;

            effect_pos = &effect_pos_mod;
            break;

        case nFTKindDonkey:
        case RMX_FTKIND_JDK:        // DKShared.fully_charged_check_
            joint_id = FTDONKEY_CHARGE_EFFECT_JOINT;

            effect_pos_mod.z = effect_pos_mod.y = 0.0F;
            effect_pos_mod.x = 100.0F;

            effect_pos = &effect_pos_mod;
            break;

        case nFTKindKirby:
        case RMX_FTKIND_JKIRBY:     // JigglypuffKirbyShared.fully_charged_check_
            joint_id = FTKIRBY_CHARGE_EFFECT_JOINT;

            effect_pos_mod.z = effect_pos_mod.y = 0.0F;
            effect_pos_mod.x = 50.0F;

            effect_pos = &effect_pos_mod;
            break;

        case nFTKindGDonkey:
            joint_id = FTDONKEY_CHARGE_EFFECT_JOINT;

            effect_pos_mod.z = effect_pos_mod.y = 0.0F;
            effect_pos_mod.x = 100.0F;

        default: // Falthrough for final case; effect_pos becomes uninitialized data if jumping straight to default
            effect_pos = &effect_pos_mod;
            break;
        }
        break;

    default:
        break;
    }
    if (joint_id != -1)
    {
        if (effect_pos != NULL)
        {
            pos = *effect_pos;
        }
        else pos.x = pos.y = pos.z = 0.0F;

        if (effect_scatter != NULL)
        {
            if (effect_scatter->x != 0)
            {
                pos.x += (syUtilsRandFloat() - 0.5F) * (effect_scatter->x * 2.0F);
            }
            if (effect_scatter->y != 0)
            {
                pos.y += (syUtilsRandFloat() - 0.5F) * (effect_scatter->y * 2.0F);
            }
            if (effect_scatter->z != 0)
            {
                pos.z += (syUtilsRandFloat() - 0.5F) * (effect_scatter->z * 2.0F);
            }
        }
        if (is_scale_pos != FALSE)
        {
            scale = 1.0F / fp->attr->size;

            pos.x *= scale;
            pos.y *= scale;
            pos.z *= scale;
        }
        RMX_GFX_JOINT();
    }
    // inline patch 0x800EAE98: the bound is 0x7D instead of 0x5C
    switch (effect_id)
    {
    case nEFKindDamageNormal:
        ftParamGetEffectJointPosition(fp, &pos);
        effect = efManagerDamageNormalLightMakeEffect(&pos, fp->player, 10, FALSE);
        break;

    case nEFKindFlameLR:
        ftParamGetEffectJointPosition(fp, &pos);
        effect = efManagerFlameLRMakeEffect(&pos, lr);
        break;

    case nEFKindFlameRandom:
        ftParamGetEffectJointPosition(fp, &pos);
        effect = RMX_GFX_FLAME();
        break;

    case nEFKindFlameStatic:
        ftParamGetEffectJointPosition(fp, &pos);
        effect = efManagerFlameStaticMakeEffect(&pos);
        break;

    case nEFKindShockSmall:
        ftParamGetEffectJointPosition(fp, &pos);
        effect = efManagerShockSmallMakeEffect(&pos);
        break;

    case nEFKindDustLight:
        effect = efManagerDustLightMakeEffect(&pos, lr, 1.0F);
        break;

    case nEFKindDustLightRapid:
        effect = efManagerDustLightMakeEffect(&pos, lr, 2.0F);
        break;

    case nEFKindDustHeavyDouble:
        effect = efManagerDustHeavyDoubleMakeEffect(&pos, lr, 1.0F);
        break;

    case nEFKindDustHeavyDoubleRapid:
        effect = efManagerDustHeavyDoubleMakeEffect(&pos, lr, 1.7F);
        break;

    case nEFKindDustHeavy:
        effect = efManagerDustHeavyMakeEffect(&pos, lr);
        break;

    case nEFKindDustHeavyReverse:
        effect = efManagerDustHeavyMakeEffect(&pos, -lr);
        break;

    case nEFKindDustExpandLarge:
        pos.x += ((syUtilsRandFloat() * 160.0F) - 80.0F);
        pos.y += ((syUtilsRandFloat() * 160.0F) - 80.0F);

        effect = efManagerDustExpandLargeMakeEffect(&pos);
        break;

    case nEFKindDustExpandSmall:
        effect = efManagerDustExpandSmallMakeEffect(&pos, 1.0F);
        break;

    case nEFKindDustDashSmall:
        effect = efManagerDustDashMakeEffect(&pos, lr, 1.0F);
        break;

    case nEFKindDustDashLarge:
        effect = efManagerDustDashMakeEffect(&pos, lr, 1.5F);
        break;

    case nEFKindDamageFlyOrbs:
        effect = efManagerDamageSpawnOrbsMakeEffect(&pos);
        break;

    case nEFKindImpactWave:
        if ((fp->ga == nMPKineticsGround) && (fp->coll_data.floor_line_id != -1) && (fp->coll_data.floor_line_id != -2))
        {
            effect = efManagerImpactWaveMakeEffect(&pos, 4, syUtilsArcTan2(-fp->coll_data.floor_angle.x, fp->coll_data.floor_angle.y));
        }
        else effect = efManagerImpactAirWaveMakeEffect(&pos, 4);

        // Size.ground_gfx.save_player_struct_._grounded / ._aerial: remember fp in the effect
        if (effect != NULL)
        {
            RMX_GFX_OWNER();
        }
        break;

    case nEFKindStarRodSpark:
        effect = efManagerStarRodSparkMakeEffect(&pos, -lr);
        break;

    case nEFKindDamageFlySparks:
        effect = efManagerDamageSpawnSparksMakeEffect(&pos, lr);
        break;

    case nEFKindDamageFlySparksReverse:
        effect = efManagerDamageSpawnSparksMakeEffect(&pos, -lr);
        break;

    case nEFKindDamageFlyMDust:
        effect = efManagerDamageSpawnMDustMakeEffect(&pos, lr);
        break;

    case nEFKindDamageFlyMDustReverse:
        effect = efManagerDamageSpawnMDustMakeEffect(&pos, -lr);
        break;

    case nEFKindSparkleWhite:
        effect = efManagerSparkleWhiteMakeEffect(&pos);
        break;

    case nEFKindSparkleWhiteMultiExplode:
        effect = efManagerSparkleWhiteMultiExplodeMakeEffect(&pos);
        break;

    case nEFKindSparkleWhiteMulti:
        effect = efManagerSparkleWhiteMultiMakeEffect(&pos);
        break;

    case nEFKindSparkleWhiteScale:
        effect = efManagerSparkleWhiteScaleMakeEffect(&pos, 1.0F);
        break;

    case nEFKindQuakeMag0:
        if (fp->pkind == nFTPlayerKindDemo)
        {
            RMX_GFX_EARLY(); // branches to 0x800EB38C: skips clear_gobj
        }
        effect = efManagerQuakeMakeEffect(0);
        break;

    case nEFKindQuakeMag1:
        if (fp->pkind == nFTPlayerKindDemo)
        {
            RMX_GFX_EARLY(); // 0x800EB38C
        }
        effect = efManagerQuakeMakeEffect(1);
        break;

    case nEFKindQuakeMag2:
        if (fp->pkind == nFTPlayerKindDemo)
        {
            RMX_GFX_EARLY(); // 0x800EB38C
        }
        effect = efManagerQuakeMakeEffect(2);
        break;

    case nEFKindPsionic:
        effect = efManagerPsionicMakeEffect(&pos);
        break;

    case nEFKindFlashSmall:
        effect = efManagerFlashSmallMakeEffect(&pos);
        break;

    case nEFKindFlashMiddle:
        effect = efManagerFlashMiddleMakeEffect(&pos);
        break;

    case nEFKindFlashLarge:
        effect = efManagerFlashLargeMakeEffect(&pos);
        break;

    case nEFKindFuraSparkle:
        effect = efManagerFuraSparkleMakeEffect(&pos);
        break;

    case nEFKindKirbyStar:
        effect = efManagerKirbyStarMakeEffect(&pos);
        break;

    case nEFKindCrashTheGame:
        effect = func_ovl2_8010183C(&pos, arg7);
        break;

    case nEFKindChargeSparkle:
        pc = efManagerSparkleWhiteScaleMakeEffect(&pos, 0.7F);

        if (pc != NULL)
        {
            pc->primcolor.a = 0xC0;
        }
        break;

    case nEFKindThunderAmp:
        effect = RMX_GFX_THUNDER();
        break;

    case nEFKindRipple:
        effect = efManagerRippleMakeEffect(&pos);
        break;

    case 0x4C:
        effect = func_ovl2_801031E0(&pos);
        break;

    case 0x4D:
        effect = func_ovl2_80103280(&pos);
        break;

    case nEFKindHealSparkles:
        effect = efManagerHealSparklesMakeEffect(&pos);
        break;

    case nEFKindBoxSmash:
        itBoxContainerSmashMakeEffect(&pos);
        break;

    case nEFKindMusicNote:
        efManagerMusicNoteMakeEffect(&pos);
        break;

    case nEFKindEggBreak:
        efManagerEggBreakMakeEffect(&pos);
        break;

    case nEFKindYoshiEggEscape:
        if ((fp->fkind != nFTKindYoshi) && (fp->fkind != RMX_FTKIND_JYOSHI)) // YoshiShared.yoshi_shield_fix_5
        {
            RMX_GFX_EARLY(); // 0x800EB38C: skips clear_gobj
        }
        efManagerYoshiEggEscapeMakeEffect(fighter_gobj);
        break;

    case nEFKindFireSpark:
        efManagerFireSparkMakeEffect(fighter_gobj);
        break;

    // GFX.extend_gfx_command_jump_table_: ids 0x5C..0x7C
    case 0x5C: case 0x5D: case 0x5E: case 0x5F: case 0x60: case 0x61: case 0x62: case 0x63:
    case 0x64: case 0x65: case 0x66: case 0x67: case 0x68: case 0x69: case 0x6A: case 0x6B:
    case 0x6C: case 0x6D: case 0x6E: case 0x6F: case 0x70: case 0x71: case 0x72: case 0x73:
    case 0x74: case 0x75: case 0x76: case 0x77: case 0x78: case 0x79: case 0x7A: case 0x7B:
    case 0x7C:
        RMX_GFX_DISPATCH(); // lw t8; jr t8

        if (arm == RMX_ARM_SPARKLEWHITE)
        {
            effect = efManagerSparkleWhiteMakeEffect(&pos);
        }
        else if (arm == RMX_ARM_PSIONIC)
        {
            effect = efManagerPsionicMakeEffect(&pos);
        }
        else if (arm == RMX_ARM_MUSICNOTE)
        {
            efManagerMusicNoteMakeEffect(&pos);
        }
        else if (arm == RMX_ARM_FLAMELR)
        {
            ftParamGetEffectJointPosition(fp, &pos);
            effect = efManagerFlameLRMakeEffect(&pos, lr);
        }
        else if (arm == RMX_ARM_SPARKLEWHITESCALE)
        {
            effect = efManagerSparkleWhiteScaleMakeEffect(&pos, 1.0F);
        }
        else if (arm == RMX_ARM_DUSTEXPANDSMALL)
        {
            effect = efManagerDustExpandSmallMakeEffect(&pos, 1.0F);
        }
        else if (arm == RMX_ARM_DUSTDASHSMALL)
        {
            effect = efManagerDustDashMakeEffect(&pos, lr, 1.0F);
        }
        else if (arm == RMX_ARM_DUSTLIGHTRAPID)
        {
            effect = efManagerDustLightMakeEffect(&pos, lr, 2.0F);
        }
        else if (arm == RMX_ARM_DUSTHEAVYDOUBLE)
        {
            effect = efManagerDustHeavyDoubleMakeEffect(&pos, lr, 1.0F);
        }
        else if (arm == RMX_ARM_HEALSPARKLES)
        {
            effect = efManagerHealSparklesMakeEffect(&pos);
        }
        else if (arm == RMX_ARM_EGGBREAK)
        {
            efManagerEggBreakMakeEffect(&pos);
        }
        else if (arm == RMX_GFX_GROUND())
        {
            // GFX.gfx_assembly_9 (add_ground_effect_gfx, color 0x20): the ImpactWave arm with index 0x20
            RMX_GFX_RESET();

            if ((fp->ga == nMPKineticsGround) && (fp->coll_data.floor_line_id != -1) && (fp->coll_data.floor_line_id != -2))
            {
                effect = efManagerImpactWaveMakeEffect(&pos, 0x20, syUtilsArcTan2(-fp->coll_data.floor_angle.x, fp->coll_data.floor_angle.y));
            }
            else effect = efManagerImpactAirWaveMakeEffect(&pos, 0x20);

            if (effect != NULL)
            {
                RMX_GFX_OWNER();
            }
        }
        break;
    }
    // Accessibility.ParamMakeEffect.clear_gobj
    RMX_GFX_FINISH();

    return effect;
}
