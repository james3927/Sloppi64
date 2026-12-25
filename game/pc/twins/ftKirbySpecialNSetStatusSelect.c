/* SRD twin of src/remix/hook-parents/ftKirbySpecialNSetStatusSelect.c (written by make_twin.py).
 * source-sha256-lf: 4c614ec34a86db5c20c5518088b7791f770be26376d7b8eff1820f75db2e2705
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftKirbySpecialNSetStatusSelect -> BSR's ftKirbySpecialNSetStatusSelect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftKirbySpecialNSetStatusSelect (vanilla 0x80151060, ovl3, ROM 0x0CBAA0, 56 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftcommon/ftcommonspecialn.c, with the Remix 2.0.1 patches folded in:
//
//   0x80151070  Kirby.kirby_magic_hat (src/Kirby/Kirby.asm:651, site :653; jal, fragment 0x8058E008, 704 bytes up to
//       the jr ra at 0x8058E2C0). Grounded site; the aerial site 0x80150EE0 shares the fragment and is not folded here.
//   0x8015106C / 0x8015107C  inline patch: the status table is Character.kirby_ground_nsp.table (0x804984F0).
//
// "???" hat (read from the bytes): runs only if KirbyHats.magic_hat_on[port] and fp byte 0x980 (hat id) are non-zero.
// The previous power's ammo (0xAE8 for DONKEY 0x02, else 0xAE0) is stored in Kirby.magic_kirby_hat_charge (8-byte
// entries: 4 port bytes, s16 id at +4, s16 max at +6; id < 0 ends). If it is at max, the current power is kept and the
// stored byte cleared; otherwise ammo is cleared and a random id from KirbyHats.spawn_with_table_[1 + rand(0x29)],
// never 0x1C (NONE), is rolled and its stored charge loaded. Then BOWSER 0x34 gets 0x14 at 0xAE2, history and copy_id
// are written, the hat model is swapped (Character.kirby_inhale_struct.table, 12-byte entries, s16 at +2) and a white
// sparkle is made at joint 0x900, offset y 128.0, scale 1.25.
//
// Live-in: the fragment reads a1 as the fighter struct, which this parent never sets. The lead allows passing fp,
// because every caller has been shown to hold fp in a1 (docs/lanes/hook-parents-b.md, "Row 28 callers", 30 Nov):
//   no direct jal/j to 0x80151060 in either ROM. Its only pointers are in the vanilla table 0x80188C6C (no code reads
//   it in Remix) and the Remix table 0x80498680, whose only reader is 0x80151120-0x80151134 in
//   ftCommonSpecialNCheckInterruptCommon (jalr through 0x804E6598, which leaves a1 alone). There a1 = fp: loaded at
//   0x801510A0; the trampoline 0x80511048 either takes 0x80511104 only (writes t0/t1/v0) or saves and restores a1;
//   after jal 0x800E8044 it is reloaded from the stack (0x80151114). So every call holds fp in a1.
//
// The roll is a static helper so that this function keeps vanilla's 0x18 frame.
#include <ft/fighter.h>
#include <ef/effect.h>
#include <gm/gmcollision.h>
#include <sys/utils.h>
#define RMX_KH_HEADER
#include "rmx.h"

#define RMX_FTKIND_DONKEY 0x02
#define RMX_FTKIND_NONE 0x1C
#define RMX_FTKIND_BOWSER 0x34
#define RMX_TOTAL_HATS 0x29

typedef struct { u8 charge[4]; s16 id; s16 max; } RmxHatCharge;
typedef struct { s16 unk0; s16 modelpart_id; u8 pad[8]; } RmxKirbyInhale;

extern void (*rmxKirbyGroundNSPTable[])(GObj*);
extern s32 rmxMagicHatOn[];
extern s32 rmxMagicHatHistory[];
RMX_KH_CHARGE_DECL();
extern u8 rmxSpawnWithHatTable[];
RMX_KH_INHALE_DECL();

#define RMX_U8(fp, o) (*(u8*)((u8*)(fp) + (o)))
#define RMX_U16(fp, o) (*(u16*)((u8*)(fp) + (o)))
#define RMX_S32(fp, o) (*(s32*)((u8*)(fp) + (o)))

static s32 rmxKirbyMagicHat(FTStruct *fp)
{
    RMX_KH_ENTRY();
    RMX_KH_PICKED();
    Vec3f pos;
    s32 last;
    s32 ammo;
    s32 id;

    if ((RMX_KH_G_ON() == 0) || (RMX_AM(RMX_U8, fp, 0x980, modelpart_status[2].modelpart_id_base) == 0))
    {
        return RMX_KH_COPY();
    }
    last = rmxMagicHatHistory[RMX_AM(RMX_U8, fp, 0xD, player)];

    // goto loops, laid out as the fragment (the search loop first, the match's store after it), so that IDO neither
    // rotates them nor preloads the next entry's id: the static check then sees the fragment's offsets.
    RMX_KH_START();
search:
    if (RMX_KH_END())
    {
        goto clear;
    }
    if (RMX_KH_MATCH())
    {
        goto store;
    }
    entry++;
    goto search;
store:
    {
        u8 *slot = RMX_KH_G_SLOT();

        ammo = (last == RMX_FTKIND_DONKEY) ? RMX_KH_G_DONKEY() : RMX_KH_G_AMMO();
        *slot = ammo;
        id = RMX_KH_COPY();

        if (RMX_KH_MAX() == ammo)
        {
            *slot = 0;
            goto picked;
        }
    }
clear:
    RMX_KH_G_DONKEY() = 0;
    RMX_KH_G_AMMO() = 0;

    do
    {
        id = RMX_KH_ROLL();
    }
    while (id == RMX_FTKIND_NONE);

    RMX_KH_PICK();
search_picked:
    if (RMX_KH_PICK_END())
    {
        goto picked;
    }
    if (RMX_KH_MATCH_PICK())
    {
        ammo = RMX_KH_G_LOAD();

        if (id == RMX_FTKIND_DONKEY)
        {
            RMX_KH_G_DONKEY() = ammo;
        }
        else RMX_KH_G_AMMO() = ammo;

        goto picked;
    }
    picked_entry++;
    goto search_picked;

picked:
    if (id == RMX_FTKIND_BOWSER)
    {
        RMX_KH_G_FILL();
    }
    rmxMagicHatHistory[RMX_AM(RMX_U8, fp, 0xD, player)] = id;
    RMX_KH_COPY() = id;

    ftParamSetModelPartDefaultID(*(GObj**)(RMX_AT(fp, 4, fighter_gobj)), 6, RMX_KH_MODEL());
    ftParamResetModelPartAll(*(GObj**)(RMX_AT(fp, 4, fighter_gobj)));

    pos.x = 0.0F;
    pos.y = 128.0F;
    pos.z = 0.0F;

    RMX_KH_SPARK();

    return id;
}

void rmxHP_ftKirbySpecialNSetStatusSelect(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    RMX_KH_GROUND();  // kirby_magic_hat, kirby_ground_nsp.table
}
