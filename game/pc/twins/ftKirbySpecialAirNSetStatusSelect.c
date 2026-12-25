/* SRD twin of src/remix/hook-parents/ftKirbySpecialAirNSetStatusSelect.c (written by make_twin.py).
 * source-sha256-lf: 63ce4445aa5fde4edef62a8c4f7613fd83a9ac6fc9627a6f8790044c3a9f05b3
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftKirbySpecialAirNSetStatusSelect -> BSR's ftKirbySpecialAirNSetStatusSelect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftKirbySpecialAirNSetStatusSelect (vanilla 0x80150ED0, ovl3, ROM 0x0CB910, 56 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftcommon/ftcommonspecialair.c, with the Remix 2.0.1 patches folded in:
//
//   0x80150EE0  Kirby.kirby_magic_hat (src/Kirby/Kirby.asm:659; jal, fragment 0x8058E008, 704 bytes). Aerial site of
//       the fragment whose grounded site is folded in ftKirbySpecialNSetStatusSelect.c; the helper is the same.
//   0x80150EDC / 0x80150EEC  inline patch: the status table is Character.kirby_air_nsp.table (0x80497EB0).
//
// Live-in: the fragment reads a1 (the caller's register) as the fighter struct for the port, hat id, ammo and copy id,
// and v0 (fp, loaded by the parent) for the returned / stored copy id and the model swap. Here a1 is a real second
// parameter, so nothing is assumed about the caller, and it is passed on to the status function as the asm leaves it.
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

RMX_KH_AIR_TABLE();
extern s32 rmxMagicHatOn[];
extern s32 rmxMagicHatHistory[];
RMX_KH_CHARGE_DECL();
extern u8 rmxSpawnWithHatTable[];
RMX_KH_INHALE_DECL();

#define RMX_U8(fp, o) (*(u8*)((u8*)(fp) + (o)))
#define RMX_U16(fp, o) (*(u16*)((u8*)(fp) + (o)))
#define RMX_S32(fp, o) (*(s32*)((u8*)(fp) + (o)))

static s32 rmxKirbyMagicHat(FTStruct *fp, FTStruct *a1fp)
{
    RMX_KH_ENTRY();
    RMX_KH_PICKED();
    Vec3f pos;
    s32 last;
    s32 ammo;
    s32 id;

    if ((RMX_KH_A_ON() == 0) || (RMX_AM(RMX_U8, a1fp, 0x980, modelpart_status[2].modelpart_id_base) == 0))
    {
        return RMX_KH_COPY();
    }
    last = rmxMagicHatHistory[RMX_AM(RMX_U8, a1fp, 0xD, player)];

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
        u8 *slot = RMX_KH_A_SLOT();

        ammo = (last == RMX_FTKIND_DONKEY) ? RMX_KH_A_DONKEY() : RMX_KH_A_AMMO();
        *slot = ammo;
        id = RMX_KH_AIR_COPY();

        if (RMX_KH_MAX() == ammo)
        {
            *slot = 0;
            goto picked;
        }
    }
clear:
    RMX_KH_A_DONKEY() = 0;
    RMX_KH_A_AMMO() = 0;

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
        ammo = RMX_KH_A_LOAD();

        if (id == RMX_FTKIND_DONKEY)
        {
            RMX_KH_A_DONKEY() = ammo;
        }
        else RMX_KH_A_AMMO() = ammo;

        goto picked;
    }
    picked_entry++;
    goto search_picked;

picked:
    if (id == RMX_FTKIND_BOWSER)
    {
        RMX_KH_A_FILL();
    }
    rmxMagicHatHistory[RMX_AM(RMX_U8, a1fp, 0xD, player)] = id;
    RMX_KH_COPY() = id;

    ftParamSetModelPartDefaultID(*(GObj**)(RMX_AT(fp, 4, fighter_gobj)), 6, RMX_KH_MODEL());
    ftParamResetModelPartAll(*(GObj**)(RMX_AT(fp, 4, fighter_gobj)));

    pos.x = 0.0F;
    pos.y = 128.0F;
    pos.z = 0.0F;

    RMX_KH_SPARK();

    return id;
}

void rmxHP_ftKirbySpecialAirNSetStatusSelect(RMX_KH_AIR_ARGS())
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    RMX_KH_AIR();  // kirby_magic_hat, kirby_air_nsp.table
}
