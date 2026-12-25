/* SRD twin of src/remix/hook-parents/wpNessPKFireMakeWeapon.c (written by make_twin.py).
 * source-sha256-lf: 006dd2c19837ee97869ea6884a12f6f201c241c9feab809bd595193851408a64
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpNessPKFireMakeWeapon -> BSR's wpNessPKFireMakeWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpNessPKFireMakeWeapon (vanilla 0x8016AC78, ovl3, ROM 0x0E56B8, 184 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/wp/wpness/wpnesspkfire.c, with Remix 2.0.1 patch folded in:
//   0x8016AC90  NessShared.get_pkfire_pointer_ (src/nessshared.asm:75, fragment 0x8053C10C), `j` (0x8016AC94 nopped):
//               resolves power kind (fp->fkind, or fp->passive_vars.kirby.copy_id for Kirby 0x08 / JKirby 0x30),
//               writes power kind to offset 0x78 of the next-to-be-allocated WPStruct (*sWPManagerStructsAllocFree),
//               and selects NessShared.pkfire1_struct (JNess 0x25), NessShared.pkfire1_struct_lucas (Lucas 0x26),
//               or vanilla dWPNessPKFireWeaponDesc.
//
// Note: fragment reads lw t1, 8($s1) assuming $s1 = fp (true for both callers ftNessSpecialNProcAccessory and
// ftKirbyCopyNessSpecialNProcAccessory); C derives fp = ftGetStruct(fighter_gobj).
#include <wp/weapon.h>
#include <ft/fighter.h>
#include <reloc_data.h>
#include "rmx.h"

extern WPDesc dWPNessPKFireWeaponDesc;
extern WPStruct *sWPManagerStructsAllocFree;
extern WPDesc rmxJNessPKFireWeaponDesc;     // NessShared.pkfire1_struct (0x8053C1F0)
extern WPDesc rmxLucasPKFireWeaponDesc;     // NessShared.pkfire1_struct_lucas (0x8053C250)

#define RMX_FTKIND_JNESS    0x25
#define RMX_FTKIND_LUCAS    0x26
#define RMX_FTKIND_JKIRBY   0x30

static WPDesc* rmx_pkfire_desc(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    WPStruct *free_wp = sWPManagerStructsAllocFree;
    s32 kind;

    // NessShared.get_pkfire_pointer_ (0x8053C10C)
    kind = fp->fkind;
    if (kind == nFTKindKirby)
    {
        kind = fp->passive_vars.kirby.copy_id;
    }
    if (kind == RMX_FTKIND_JKIRBY)
    {
        kind = fp->passive_vars.kirby.copy_id;
    }
    *(s32 *)(RMX_SX(free_wp, 0x78, weapon_vars, 0)) = kind;

    if (kind == RMX_FTKIND_JNESS)
    {
        return &rmxJNessPKFireWeaponDesc;
    }
    else if (kind == RMX_FTKIND_LUCAS)
    {
        return &rmxLucasPKFireWeaponDesc;
    }
    return &dWPNessPKFireWeaponDesc;
}

GObj* rmxHP_wpNessPKFireMakeWeapon(GObj *fighter_gobj, Vec3f *pos, Vec3f *vel, f32 angle)
{
    s32 unused;
    GObj *weapon_gobj;
    WPStruct *wp;

    weapon_gobj = wpManagerMakeWeapon(fighter_gobj, rmx_pkfire_desc(fighter_gobj), pos, (WEAPON_FLAG_COLLPROJECT | WEAPON_FLAG_PARENT_FIGHTER));

    if (weapon_gobj == NULL)
    {
        return NULL;
    }
    wp = wpGetStruct(weapon_gobj);

    wp->lifetime = WPPKFIRE_LIFETIME;

    wp->physics.vel_air = *vel;

    wpMainVelSetLR(weapon_gobj);

    DObjGetStruct(weapon_gobj)->rotate.vec.f.z = (angle + F_CST_DTOR32(90.0F)) * wp->lr;

    return weapon_gobj;
}
