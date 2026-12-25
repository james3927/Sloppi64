/* SRD twin of src/remix/hook-parents/wpPikachuThunderJoltAirMakeWeapon.c (written by make_twin.py).
 * source-sha256-lf: c8e4543c4fc90792496d9b4d67b444152129d3dd54d124bcce4aaa97ee8684d7
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpPikachuThunderJoltAirMakeWeapon -> BSR's wpPikachuThunderJoltAirMakeWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpPikachuThunderJoltAirMakeWeapon (vanilla 0x801695E4, ovl3, 104 bytes).
// Vanilla body from ref/ssb-decomp-re wp/wppikachu/wppikachuthunderjolt.c with two Remix 2.0.1 patches folded in:
//   0x801695F8  PikaShared.get_thunder_jolt_special_struct_1 (src/pikashared.asm, fragment 0x8053E444, 88 bytes), `j`
//               replacing `lui a1, 0x8019; addiu a1, 0x90B0`: for J Pika (kind 0x32) the weapon desc is 0x8053E760.
//   0x8016961C  JPika.thunderjolt_duration_ (fragment 0x8054D880, 56 bytes), `j`: J Pika's Thunder Jolt lives 0x78
//               frames instead of the vanilla 0x64.
// Both read the thrower's kind: Kirby (8) and J Kirby (0x30) use the copied power's kind, the word at FTStruct +
// 0xADC. Live-in: s1 = the thrower's fp, set by the caller (this is that fighter's own fp).
#include <wp/weapon.h>
#include <ft/fighter.h>
#include <reloc_data.h>
#include "rmx.h"

extern WPDesc dWPPikachuThunderJoltAirWeaponDesc;

#define RMX_FKIND_KIRBY  8
#define RMX_FKIND_JKIRBY 0x30
#define RMX_FKIND_JPIKA  0x32

GObj* rmxHP_wpPikachuThunderJoltAirMakeWeapon(GObj *fighter_gobj, Vec3f *pos, Vec3f *vel)
{
    FTStruct *fp;
    GObj *weapon_gobj;
    WPStruct *wp;
    WPDesc *desc;
    s32 kind;

    // PikaShared.get_thunder_jolt_special_struct_1
    fp = ftGetStruct(fighter_gobj);
    kind = fp->fkind;

    if (kind == RMX_FKIND_KIRBY)
    {
        kind = *(s32*)(RMX_AT(fp, 0xADC, passive_vars.mario.is_expend_tornado));
    }
    if (kind == RMX_FKIND_JKIRBY)
    {
        kind = *(s32*)(RMX_AT(fp, 0xADC, passive_vars.mario.is_expend_tornado));
    }
    if (kind == RMX_FKIND_JPIKA)
    {
        desc = (WPDesc*)RMX_RA(0x8053E760);
    }
    else desc = &dWPPikachuThunderJoltAirWeaponDesc;

    weapon_gobj = wpManagerMakeWeapon(fighter_gobj, desc, pos, (WEAPON_FLAG_COLLPROJECT | WEAPON_FLAG_PARENT_FIGHTER));

    if (weapon_gobj == NULL)
    {
        return NULL;
    }
    wp = wpGetStruct(weapon_gobj);

    // JPika.thunderjolt_duration_
    fp = ftGetStruct(fighter_gobj);
    kind = fp->fkind;

    if (kind == RMX_FKIND_KIRBY)
    {
        kind = *(s32*)(RMX_AT(fp, 0xADC, passive_vars.mario.is_expend_tornado));
    }
    if (kind == RMX_FKIND_JKIRBY)
    {
        kind = *(s32*)(RMX_AT(fp, 0xADC, passive_vars.mario.is_expend_tornado));
    }
    wp->lifetime = (kind == RMX_FKIND_JPIKA) ? 0x78 : WPPIKACHUJOLT_LIFETIME;

    wp->physics.vel_air = *vel;

    return weapon_gobj;
}
