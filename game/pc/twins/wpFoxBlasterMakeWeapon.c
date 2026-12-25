/* SRD twin of src/remix/hook-parents/wpFoxBlasterMakeWeapon.c (written by make_twin.py).
 * source-sha256-lf: 54ba2fc77be6f0a315dec4b93307c22357b70bbf103b82c95cee5b0d0d256b84
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpFoxBlasterMakeWeapon -> BSR's wpFoxBlasterMakeWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpFoxBlasterMakeWeapon
#include <wp/weapon.h>
#include <ft/fighter.h>
#include <reloc_data.h>
#include "rmx.h"

extern WPDesc dWPFoxBlasterWeaponDesc;

GObj* rmxHP_wpFoxBlasterMakeWeapon(GObj *fighter_gobj, Vec3f *pos)
{
    WPStruct *wp;
    GObj *weapon_gobj;
    RMX_FOX_DESC(wpdesc);
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 id = RMX_F(fp, s32, 8);
    s32 check = (id == 8) ? *(s32 *)(RMX_FWP(s32, fp, 0xADC)) : id;
    if (check == 0x30)
    {
        check = *(s32 *)(RMX_FWP(s32, fp, 0xADC));
    }
    if (check == 0x29)
    {
        wpdesc = (WPDesc *)RMX_DATA(rmxJFoxLaserDesc);
    }
    else
    {
        wpdesc = &dWPFoxBlasterWeaponDesc;
    }
    weapon_gobj = wpManagerMakeWeapon(fighter_gobj, wpdesc, pos, (WEAPON_FLAG_COLLPROJECT | WEAPON_FLAG_PARENT_FIGHTER));

    if (weapon_gobj == NULL)
    {
        return NULL;
    }
    wp = wpGetStruct(weapon_gobj);

    wp->physics.vel_air.x = wp->lr * WPBLASTER_VEL_X;

    DObjGetStruct(weapon_gobj)->rotate.vec.f.z = syUtilsArcTan2(wp->physics.vel_air.y, wp->physics.vel_air.x);

    efManagerFoxBlasterGlowMakeEffect(pos);

    return weapon_gobj;
}
