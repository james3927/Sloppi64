/* SRD twin of src/remix/hook-parents/wpSamusBombMakeWeapon.c (written by make_twin.py).
 * source-sha256-lf: 135d5baa9052af1fb3ac3eb3fa6db8789f80ecf106b60627f4d918ee295c2581
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpSamusBombMakeWeapon -> BSR's wpSamusBombMakeWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpSamusBombMakeWeapon (wp/wpsamus/wpsamusbomb.c, ovl3 vram 0x80169328, rom 0x0E3D68, 104 bytes).
// Folds Remix 2.0.1 hook:
//   0x80169334 j 0x8053E7FC SamusShared.get_bombinstructions_struct_ (DSamus/JSamus/ESamus WPDesc)
#include <wp/weapon.h>
#include <ft/fighter.h>
#include "rmx.h"

extern WPDesc dWPSamusBombWeaponDesc;
extern WPDesc rmxSamusBombDescDSamus;
extern WPDesc rmxSamusBombDescJSamus;
extern WPDesc rmxSamusBombDescESamus;

GObj* rmxHP_wpSamusBombMakeWeapon(GObj *fighter_gobj, Vec3f *pos)
{
    s32 fkind = ftGetStruct(fighter_gobj)->fkind;
    WPDesc *desc;
    GObj *weapon_gobj;
    WPStruct *wp;

    if (fkind == 0x22) desc = &rmxSamusBombDescDSamus;
    else if (fkind == 0x24) desc = &rmxSamusBombDescJSamus;
    else if (fkind == 0x33) desc = &rmxSamusBombDescESamus;
    else desc = &dWPSamusBombWeaponDesc;

    weapon_gobj = wpManagerMakeWeapon(fighter_gobj, desc, pos, (WEAPON_FLAG_COLLPROJECT | WEAPON_FLAG_PARENT_FIGHTER));

    if (weapon_gobj == NULL)
    {
        return NULL;
    }
    wp = wpGetStruct(weapon_gobj);

    wp->lifetime = WPSAMUSBOMB_WAIT_LIFETIME;

    wp->weapon_vars.samus_bomb.bomb_blink_timer = WPSAMUSBOMB_WAIT_BLINK_TIMER_SLOW;

    wp->physics.vel_air.y = WPSAMUSBOMB_WAIT_VEL_Y;

    return weapon_gobj;
}
