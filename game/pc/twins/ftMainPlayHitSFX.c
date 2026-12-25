/* SRD twin of src/remix/hook-parents/ftMainPlayHitSFX.c (written by make_twin.py).
 * source-sha256-lf: e6692cff6be7478f8d106a75a375b50c57dbc0d46703bf3aad837e9890394630
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainPlayHitSFX -> BSR's ftMainPlayHitSFX through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftMainPlayHitSFX (vanilla 0x800E2C24, ovl2, ROM 0x05E424, 156 bytes). Plays the hit sound effect.
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftmain.c, with both Remix 2.0.1 patches inside the function folded in.
// They are chained: the first fragment returns to the second patch site.
//
//   0x800E2CA0  Character.sound_type_J.apply_sound_type_  (src/Character.asm:2483), fragment 0x8049C930, 104 bytes.
//               Replaces `addu t3, t0, t2; addu a0, a0, t3` with `j fragment; nop`. The fragment picks the sound
//               table base: the Japanese table Character.sound_type_J.table when Toggles.entry_japanese_sounds is
//               1 (always), or when it is 0 (default) and Character.sound_type.table[fkind] != U (0); otherwise the
//               vanilla dFTMainHitCollisionFGMs (lui a0, 0x8013). It then does the two displaced adds and `j 0x800E2CA8`.
//   0x800E2CA8  Command.set_hitbox_fgm_.apply_fgm_  (src/Command.asm:921), fragment 0x8047070C, 152 bytes of code
//               (the hitbox_fgm_table and p1..p4_hitbox_fgm data after it stay in place; the set_hitbox_fgm_ command
//               writes them). Replaces `jal lbCommonMakePositionFGM; lhu a0, -0x7300(a0)` with `j fragment; nop`.
//               It looks up the per-port, per-hitbox override fgm_id: -1 plays the original sound, bit 15 set plays
//               the original and then (id & 0x7FFF), otherwise plays id instead. All paths `j 0x800E2CB0`.
//
// Registers the fragments read: a3 = fp, t7 = attack_coll (reloaded from 0x1C(sp)), t0 = fgm_kind * 6,
// t2 = fgm_level * 2, a0 (table base), a1 = joints[TopN]->translate.x bits. All are set by this parent before the
// sites, so there are no external live-ins. The two callers (ftMainUpdateAttackStatFighter, ROM 0x5E6E4, and
// itProcessUpdateAttackStatFighter, ROM 0xEA76C) pass a fighter and one of its own attack_colls.
// Remix `j`/`jal` into [0x800E2C24, 0x800E2CC0): only the fragments' returns (0x80470768/78C/79C -> 0x800E2CB0,
// 0x8049C990 -> 0x800E2CA8), both folded. Callees: func_80026738_27338 is unpatched; lbCommonMakePositionFGM has
// Stereo.fix_sfx_pan_ (0x800C86C4), which reads only registers it sets itself (no reverse live-in).
#include <ft/fighter.h>
#include <wp/weapon.h>
#include <it/item.h>
#include <sc/scene.h>
#include "rmx.h"

extern u16 dFTMainHitCollisionFGMs[][nGMHitLevelEnumCount];

extern u32 rmxToggleEntryJapaneseSounds[];       // Toggles.entry_japanese_sounds; [1] = 0 default, 1 always, 2 never
extern u8 rmxCharacterSoundTypeTable[];          // Character.sound_type.table, by fkind; 0 = U
extern u16 rmxCharacterSoundTypeJTable[][nGMHitLevelEnumCount]; // Character.sound_type_J.table (copy of the vanilla table, J punch/kick)
RMX_HITBOX_SOUND_DECL();          // Command.set_hitbox_fgm_.apply_fgm_.hitbox_fgm_table, by port; 4 ids each

#define RMX_JSOUNDS_ALWAYS       1
#define RMX_JSOUNDS_NEVER        2
#define RMX_SOUND_TYPE_U         0
#define RMX_HITBOX_STRUCT_BASE   0x294   // Command.asm HITBOX_STRUCT_BASE (offsetof attack_colls)
#define RMX_HITBOX_STRUCT_SIZE   0xC4    // Command.asm HITBOX_STRUCT_SIZE (sizeof FTAttackColl)

// 0x800E2C24
void rmxHP_ftMainPlayHitSFX(FTStruct *fp, FTAttackColl *attack_coll)
{
    u16 (*table)[nGMHitLevelEnumCount];
    u32 toggle;
    u16 fgm_id;
    s16 hitbox_fgm_id;
    u32 hitbox_id;
    f32 pos;

    if ((fp->p_sfx != NULL) && (fp->p_sfx->sfx_id != 0) && (fp->p_sfx->sfx_id == fp->sfx_id))
    {
        func_80026738_27338(fp->p_sfx);
    }
    fp->p_sfx = NULL, fp->sfx_id = 0;

    pos = fp->joints[nFTPartsJointTopN]->translate.vec.f.x;

    // Character.sound_type_J.apply_sound_type_ (Character.asm:2483): `lw a0, 0x4(entry_japanese_sounds)`,
    // `beq a0, 1, _j_sounds_on`, `beq a0, 2, _original`, then `lbu t3, 0xB(a3)` (fkind low byte) into
    // sound_type.table, `beq t3, U, _original`. _j_sounds_on: a0 = sound_type_J.table; _original: lui a0, 0x8013.
    toggle = rmxToggleEntryJapaneseSounds[1];

    if (toggle == RMX_JSOUNDS_ALWAYS)
    {
        table = rmxCharacterSoundTypeJTable;
    }
    else if (toggle == RMX_JSOUNDS_NEVER)
    {
        table = dFTMainHitCollisionFGMs;
    }
    else if (rmxCharacterSoundTypeTable[RMX_IF(fp, fkind, 3, fkind, 0)] == RMX_SOUND_TYPE_U)
    {
        table = dFTMainHitCollisionFGMs;
    }
    else table = rmxCharacterSoundTypeJTable;

    // original lines: `addu t3, t0, t2; addu a0, a0, t3`, then the apply_fgm_ site `lhu a0, -0x7300(a0)`.
    fgm_id = table[attack_coll->fgm_kind][attack_coll->fgm_level];

    // Command.set_hitbox_fgm_.apply_fgm_ (Command.asm:921): t0 = hitbox_fgm_table[port] (`lbu t1, 0xD(a3)`),
    // hitbox id = ((t7 - a3) - HITBOX_STRUCT_BASE) / HITBOX_STRUCT_SIZE (`divu`), `lh t1, 0(t0 + id * 2)`.
    hitbox_id = RMX_HITBOX_INDEX(fp, attack_coll);
    hitbox_fgm_id = RMX_HITBOX_SOUND(fp->player, hitbox_id);

    if (hitbox_fgm_id == -1)
    {
        // _original: `jal 0x800C8654; lhu a0, 0x8D00(a0)`
        lbCommonMakePositionFGM(fgm_id, pos);
    }
    else
    {
        if (hitbox_fgm_id & 0x8000)
        {
            // _play_both: the original sound first, then the override below with a1 restored from 0x2C(sp)
            lbCommonMakePositionFGM(fgm_id, pos);
        }
        // _play_both: `andi a0, a0, 0x7FFF`. _override: `addu a0, r0, t1`; bit 15 is clear on that path, so the
        // mask leaves the id unchanged (and spares IDO's u16 `andi 0xFFFF`).
        lbCommonMakePositionFGM(hitbox_fgm_id & 0x7FFF, pos);
    }
}
