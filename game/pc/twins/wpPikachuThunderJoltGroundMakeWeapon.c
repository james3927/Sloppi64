/* SRD twin of src/remix/hook-parents/wpPikachuThunderJoltGroundMakeWeapon.c (written by make_twin.py).
 * source-sha256-lf: 2b7c49f45f85f17b945538ad4d90de0ecf9f2a7249453dd9617b6be10354610a
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpPikachuThunderJoltGroundMakeWeapon -> BSR's wpPikachuThunderJoltGroundMakeWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpPikachuThunderJoltGroundMakeWeapon (vanilla 0x8016A42C, ovl3). One Remix patch: PikaShared.get_thunder_jolt_special_struct_2 at 0x8016A454 picks the weapon desc 0x8053E7B0 when the previous weapon's word at WPStruct + 0x78 is 0x32 (J Pika). Live-in s1 = the previous weapon's struct (the caller's `lw s1, 0x84(a0)`).
#include <wp/weapon.h>
#include <ft/fighter.h>
#include <reloc_data.h>
#include "rmx.h"

extern WPDesc dWPPikachuThunderJoltGroundWeaponDesc;

#define RMX_FTKIND_JPIKA 0x32

GObj *rmxHP_wpPikachuThunderJoltGroundMakeWeapon(GObj *prev_gobj, Vec3f *pos, s32 coll_type)
{
    s32 unused[2];
    WPStruct *prev_wp = wpGetStruct(prev_gobj);
    WPStruct *new_wp;
    GObj *new_gobj;

    if (*(s32*)(RMX_SX(prev_wp, 0x78, weapon_vars, 16)) == RMX_FTKIND_JPIKA)
    {
        new_gobj = wpManagerMakeWeapon(prev_gobj, (WPDesc *)RMX_RA(0x8053E7B0), pos, (WEAPON_FLAG_COLLPROJECT | WEAPON_FLAG_PARENT_WEAPON));
    }
    else
    {
        new_gobj = wpManagerMakeWeapon(prev_gobj, &dWPPikachuThunderJoltGroundWeaponDesc, pos, (WEAPON_FLAG_COLLPROJECT | WEAPON_FLAG_PARENT_WEAPON));
    }

    if (new_gobj == NULL)
    {
        return NULL;
    }
    new_wp = wpGetStruct(new_gobj);

    new_wp->weapon_vars.thunder_jolt.line_type = coll_type;

    new_wp->lifetime = prev_wp->lifetime;

    new_wp->coll_data.floor_line_id = prev_wp->coll_data.floor_line_id;
    new_wp->coll_data.lwall_line_id = prev_wp->coll_data.lwall_line_id;
    new_wp->coll_data.rwall_line_id = prev_wp->coll_data.rwall_line_id;

    gcSetAllAnimSpeed(new_gobj, 0.5F);
    wpPikachuThunderJoltGroundProcMap(new_gobj);

    switch (new_wp->weapon_vars.thunder_jolt.line_type)
    {
    case nMPLineKindFloor:
        new_wp->lr = (prev_wp->physics.vel_air.x >= 0.0F) ? +1 : -1;

        DObjGetStruct(new_gobj)->rotate.vec.f.y = (new_wp->lr >= 0.0F) ? F_CST_DTOR32(180.0F) : F_CST_DTOR32(0.0F);
        break;

    case nMPLineKindLWall:
        if (syUtilsArcTan2(new_wp->weapon_vars.thunder_jolt.rotate.y, new_wp->weapon_vars.thunder_jolt.rotate.x) > F_CST_DTOR32(135.0F)) // 2.3561945F
        {
            DObjGetStruct(new_gobj)->rotate.vec.f.y = F_CST_DTOR32(0.0F);
            new_wp->lr = 3;
        }
        else
        {
            DObjGetStruct(new_gobj)->rotate.vec.f.y = F_CST_DTOR32(180.0F);
            new_wp->lr = 2;
        }
        break;

    case nMPLineKindRWall:
        if (syUtilsArcTan2(new_wp->weapon_vars.thunder_jolt.rotate.y, new_wp->weapon_vars.thunder_jolt.rotate.x) > F_CST_DTOR32(45.0F))
        {
            DObjGetStruct(new_gobj)->rotate.vec.f.y = F_CST_DTOR32(0.0F);
            new_wp->lr = 2;
        }
        else
        {
            DObjGetStruct(new_gobj)->rotate.vec.f.y = F_CST_DTOR32(180.0F);
            new_wp->lr = 3;
        }
        break;
    }
    efManagerPikachuThunderJoltMakeEffect(&DObjGetStruct(new_gobj)->translate.vec.f, DObjGetStruct(new_gobj)->rotate.vec.f.z);
    wpMainPlayFGM(new_wp, nSYAudioFGMPikachuElectricLoop); // Bruh

    return new_gobj;
}
