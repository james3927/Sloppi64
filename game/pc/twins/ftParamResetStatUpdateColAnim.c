/* SRD twin of src/remix/hook-parents/ftParamResetStatUpdateColAnim.c (written by make_twin.py).
 * source-sha256-lf: aed6e364b3c3bb06f4b8795cba5ad87f211752432e712e4033f77c859260aae2
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamResetStatUpdateColAnim -> BSR's ftParamResetStatUpdateColAnim through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamResetStatUpdateColAnim (vanilla 0x800E98D4, ovl2, ROM 0x0650D4, 544 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftparam.c (resets the fighter's colour animation, then re-arms the
// standing ones: hit status, charge flashes, Ness absorb, heal, star, no-damage, hammer), with every Remix 2.0.1
// patch inside it folded in. ROM diff base vs Remix over the parent: exactly these words.
//
//   0x800E9948..60  Character.setup.get_gfx_routine_end_ (Character.asm:1620), inline, 7 words: the fkind switch no
//                   longer reads the vanilla .rodata jump table (fkind - 2 < 25, else default); it reads
//                   Character.gfx_routine_end.table[fkind] (0x804992F0, 97 words, one per Remix fkind, no bound
//                   check) and `jr` to the word. Words are vanilla case addresses or Remix routines:
//                     0x800E996C  DK arm        fkind 0x02 0x10 0x1A 0x2C
//                     0x800E9994  Samus arm     fkind 0x03 0x11 0x22 0x24 0x33 0x57
//                     0x800E99BC  Kirby arm     fkind 0x08 0x30
//                     0x800E9A40  Ness arm      fkind 0x0B 0x19 0x25
//                     0x8055C660  Mewtwo.charge_gfx_routine_  (Mewtwo.asm:547)  fkind 0x39
//                     0x80568514  Sheik.charge_gfx_routine_   (Sheik.asm:566)   fkind 0x3E
//                     0x8056C31C  Marina.charge_gfx_routine_  (Marina.asm:701)  fkind 0x3F
//                     0x8056FF80  Dedede.charge_gfx_routine_  (Dedede.asm:708)  fkind 0x40
//                     0x80575F30  Peppy.charge_gfx_routine_   (Peppy.asm:313)   fkind 0x42
//                     0x800E9A60  default (after the switch), all other fkinds; 0 at fkind 0x1C (asm would jr 0;
//                                 that fkind never reaches here, the C treats any other word as the default)
//                   The C reads the table at run time and dispatches on the word, so the table stays Remix data.
//   0x800E99C4  SamusShared.kirby_power_check_flash_ (samusshared.asm:128) jal 0x8053E93C; Kirby copy: Samus arm
//               += DSAMUS JSAMUS ESAMUS, new arms for MTWO, SHEIK, DEDEDE, PEPPY copies (each re-enters 0x800E99E8
//               with its own colanim ID, or skips to 0x800E99FC)
//   0x800E9A00  DKShared.kirby_power_check_flash_ (dkshared.asm:225) jal 0x8053BD04; Kirby copy: DK arm += JDK
//   0x800E9AE4  GFXRoutine.port_override.extend_gfx_check_ (GFXRoutine.asm:487) j 0x8050A0C0; at the epilogue:
//               a per-port override colanim (GFXRoutine.port_override.override_table[fp->player], set by the
//               Franklin Badge, P-Wing, Stopwatch and Poison code), then ftHammerCheckStatusHammerAll again (its
//               result is dropped)
//
// Live-in registers: none. The fragments read a3 = fp (the parent reloads it from sp+0x1C before every one of them),
// v1 = fp->passive_vars.kirby.copy_id and at (set by the parent just before each jal), sp+0x20 = fighter_gobj (the
// parent's own frame). Callers (vanilla ft code, Remix FranklinBadge/Pwing/Stopwatch) only pass a0.
// Callee side: the only Remix hook in a callee is GFXRoutine.extend_gfx_routine_table_ inside
// ftParamCheckSetColAnimID, which reads its own arguments and locals only.
#include <ft/fighter.h>
#include "rmx.h"

// Remix data (bound by the manifest's data_syms)
extern u32 rmxCharacterGfxRoutineEndTable[];  // Character.gfx_routine_end.table, one jump word per fkind
RMX_COL_OVERRIDE_DECL();  // GFXRoutine.port_override.override_table, one colanim ID per port
extern u8 rmxMewtwoChargeGfxRoutine[];        // Mewtwo.charge_gfx_routine_ (a table word, compared, never called)
extern u8 rmxSheikChargeGfxRoutine[];         // Sheik.charge_gfx_routine_
extern u8 rmxMarinaChargeGfxRoutine[];        // Marina.charge_gfx_routine_
extern u8 rmxDededeChargeGfxRoutine[];        // Dedede.charge_gfx_routine_
extern u8 rmxPeppyChargeGfxRoutine[];         // Peppy.charge_gfx_routine_

// Vanilla case addresses inside the parent, as they appear in the table
#define RMX_ARM_DONKEY  0x800E996C
#define RMX_ARM_SAMUS   0x800E9994
#define RMX_ARM_KIRBY   0x800E99BC
#define RMX_ARM_NESS    0x800E9A40

#define RMX_FTKIND_DSAMUS   0x22
#define RMX_FTKIND_JSAMUS   0x24
#define RMX_FTKIND_JDK      0x2C
#define RMX_FTKIND_ESAMUS   0x33
#define RMX_FTKIND_MTWO     0x39
#define RMX_FTKIND_SHEIK    0x3E
#define RMX_FTKIND_DEDEDE   0x40
#define RMX_FTKIND_PEPPY    0x42

// GFXRoutine.id values (read from the fragment bytes)
#define RMX_COLANIM_MEWTWO_CHARGE       0x58
#define RMX_COLANIM_KIRBY_MTWO_CHARGE   0x64
#define RMX_COLANIM_SHEIK_CHARGE        0x6D
#define RMX_COLANIM_MARINA_CHARGE       0x72
#define RMX_COLANIM_DEDEDE_CHARGE       0x74

// The Remix fighters keep their charge in the first passive_vars words (0xADC, 0xAE0, 0xAE4)
#define RMX_PASSIVE_WORD(fp, i) (((s32*)&(fp)->passive_vars)[i])

void rmxHP_ftParamResetStatUpdateColAnim(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u32 arm;
    s32 copy_id;
    s32 override;

    ftParamResetFighterColAnim(fighter_gobj);

    switch (ftParamGetBestHitStatusPart(fighter_gobj))
    {
    case nGMHitStatusInvincible:
        ftParamCheckSetFighterColAnimID(fighter_gobj, nGMColAnimFighterHitStatusInvincible, 0);
        break;

    case nGMHitStatusIntangible:
        ftParamCheckSetFighterColAnimID(fighter_gobj, nGMColAnimFighterHitStatusIntangible, 0);
        break;
    }
    // Character.setup.get_gfx_routine_end_: lw t7, gfx_routine_end.table(fkind * 4); jr t7
    arm = rmxCharacterGfxRoutineEndTable[fp->fkind];

    if (arm == RMX_ARM_DONKEY)
    {
        if (fp->passive_vars.donkey.charge_level == FTDONKEY_GIANTPUNCH_CHARGE_MAX)
        {
            ftParamCheckSetFighterColAnimID(fighter_gobj, nGMColAnimFighterCommonSpecialNCharge, 0);
        }
    }
    else if (arm == RMX_ARM_SAMUS)
    {
        if (fp->passive_vars.samus.charge_level == FTSAMUS_CHARGE_MAX)
        {
            ftParamCheckSetFighterColAnimID(fighter_gobj, nGMColAnimFighterCommonSpecialNCharge, 0);
        }
    }
    else if (arm == RMX_ARM_KIRBY)
    {
        copy_id = fp->passive_vars.kirby.copy_id;

        // SamusShared.kirby_power_check_flash_ (jal 0x8053E93C at 0x800E99C4)
        if ((copy_id == nFTKindSamus) || (copy_id == RMX_FTKIND_DSAMUS) || (copy_id == RMX_FTKIND_JSAMUS) ||
            (copy_id == RMX_FTKIND_ESAMUS) || (copy_id == nFTKindNSamus))
        {
            // vanilla Samus copy arm (0x800E99D4)
            if (fp->passive_vars.kirby.copysamus_charge_level == FTKIRBY_COPYSAMUS_CHARGE_MAX)
            {
                ftParamCheckSetFighterColAnimID(fighter_gobj, nGMColAnimFighterCommonSpecialNCharge, 0);
            }
        }
        else if (copy_id == RMX_FTKIND_MTWO)
        {
            // _mewtwo: lw t0, 0xAE0(a3); at = 7; a1 = KIRBY_MTWO_CHARGE; j 0x800E99E8
            if (fp->passive_vars.kirby.copysamus_charge_level == 7)
            {
                ftParamCheckSetFighterColAnimID(fighter_gobj, RMX_COLANIM_KIRBY_MTWO_CHARGE, 0);
            }
        }
        else if (copy_id == RMX_FTKIND_SHEIK)
        {
            // _sheik: lw t0, 0xAE0(a3); at = 6; a1 = SHEIK_CHARGE
            if (fp->passive_vars.kirby.copysamus_charge_level == 6)
            {
                ftParamCheckSetFighterColAnimID(fighter_gobj, RMX_COLANIM_SHEIK_CHARGE, 0);
            }
        }
        else if (copy_id == RMX_FTKIND_DEDEDE)
        {
            // _dedede: lw t0, 0xAE4(a3); at = 2; a1 = DEDEDE_CHARGE
            if (fp->passive_vars.kirby.copysamus_charge_recoil == 2)
            {
                ftParamCheckSetFighterColAnimID(fighter_gobj, RMX_COLANIM_DEDEDE_CHARGE, 0);
            }
        }
        else if (copy_id == RMX_FTKIND_PEPPY)
        {
            // _peppy: lw t0, 0xAE0(a3); at = 6; a1 = SHEIK_CHARGE
            if (fp->passive_vars.kirby.copysamus_charge_level == 6)
            {
                ftParamCheckSetFighterColAnimID(fighter_gobj, RMX_COLANIM_SHEIK_CHARGE, 0);
            }
        }
        // DKShared.kirby_power_check_flash_ (jal 0x8053BD04 at 0x800E9A00); v1 reloaded from 0xADC at 0x800E99F8
        copy_id = fp->passive_vars.kirby.copy_id;

        if ((copy_id == nFTKindDonkey) || (copy_id == RMX_FTKIND_JDK) || (copy_id == nFTKindNDonkey) ||
            (copy_id == nFTKindGDonkey))
        {
            if (fp->passive_vars.kirby.copydonkey_charge_level == FTKIRBY_COPYDONKEY_GIANTPUNCH_CHARGE_MAX)
            {
                ftParamCheckSetFighterColAnimID(fighter_gobj, nGMColAnimFighterCommonSpecialNCharge, 0);
            }
        }
    }
    else if (arm == RMX_ARM_NESS)
    {
        if (fp->is_absorb)
        {
            ftParamCheckSetFighterColAnimID(fighter_gobj, nGMColAnimFighterNessSpecialLwHold, 0);
        }
    }
    else if (arm == RMX_JAB_TAG(rmxMewtwoChargeGfxRoutine))
    {
        // Mewtwo.charge_gfx_routine_: lw t9, 0xADC(a3); at = 7; a1 = MEWTWO_CHARGE; j 0x800E9A60
        if (RMX_FWMO(RMX_PASSIVE_WORD, s32, fp, 0, 0xADC) == 7)
        {
            ftParamCheckSetFighterColAnimID(fighter_gobj, RMX_COLANIM_MEWTWO_CHARGE, 0);
        }
    }
    else if (arm == RMX_JAB_TAG(rmxSheikChargeGfxRoutine))
    {
        // Sheik.charge_gfx_routine_: lw t9, 0xAE0(a3); at = 6; a1 = SHEIK_CHARGE
        if (RMX_FWMO(RMX_PASSIVE_WORD, s32, fp, 1, 0xAE0) == 6)
        {
            ftParamCheckSetFighterColAnimID(fighter_gobj, RMX_COLANIM_SHEIK_CHARGE, 0);
        }
    }
    else if (arm == RMX_JAB_TAG(rmxMarinaChargeGfxRoutine))
    {
        // Marina.charge_gfx_routine_: lw t9, 0xADC(a3); at = MarinaDSP.MAX_CHARGE (4); a1 = MARINA_CHARGE
        if (RMX_FWMO(RMX_PASSIVE_WORD, s32, fp, 0, 0xADC) == 4)
        {
            ftParamCheckSetFighterColAnimID(fighter_gobj, RMX_COLANIM_MARINA_CHARGE, 0);
        }
    }
    else if (arm == RMX_JAB_TAG(rmxDededeChargeGfxRoutine))
    {
        // Dedede.charge_gfx_routine_: lw t9, 0xAE4(a3); at = 2; a1 = DEDEDE_CHARGE
        if (RMX_FWMO(RMX_PASSIVE_WORD, s32, fp, 2, 0xAE4) == 2)
        {
            ftParamCheckSetFighterColAnimID(fighter_gobj, RMX_COLANIM_DEDEDE_CHARGE, 0);
        }
    }
    else if (arm == RMX_JAB_TAG(rmxPeppyChargeGfxRoutine))
    {
        // Peppy.charge_gfx_routine_: lw t9, 0xAE0(a3); at = 5; a1 = SHEIK_CHARGE
        if (RMX_FWMO(RMX_PASSIVE_WORD, s32, fp, 1, 0xAE0) == 5)
        {
            ftParamCheckSetFighterColAnimID(fighter_gobj, RMX_COLANIM_SHEIK_CHARGE, 0);
        }
    }
    // 0x800E9A60: the default arm and where every arm ends
    if (fp->damage_heal != 0)
    {
        ftParamCheckSetFighterColAnimID(fighter_gobj, nGMColAnimFighterHeal, 0);
    }
    if (fp->star_invincible_tics != 0)
    {
        ftParamCheckSetFighterColAnimID(fighter_gobj, nGMColAnimFighterStar, 0);
    }
    if ((fp->invincible_tics != 0) || (fp->intangible_tics != 0))
    {
        ftParamCheckSetFighterColAnimID(fighter_gobj, nGMColAnimFighterNoDamage, 0);
    }
    if (ftHammerCheckStatusHammerAll(fighter_gobj) != FALSE)
    {
        ftParamCheckSetFighterColAnimID(fighter_gobj, nGMColAnimFighterHammer, 0);
    }
    // GFXRoutine.port_override.extend_gfx_check_ (j 0x8050A0C0 at 0x800E9AE4)
    override = RMX_COL_OVERRIDE(fp->player);   // lbu t1, 0xD(a3); lw a1, override_table(t1 * 4)

    if (override != 0)
    {
        ftParamCheckSetFighterColAnimID(fighter_gobj, override, 0);
        ftHammerCheckStatusHammerAll(fighter_gobj);                 // jal 0x800F37CC, v0 unused
    }
}
