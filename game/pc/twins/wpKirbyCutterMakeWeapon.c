/* SRD twin of src/remix/hook-parents/wpKirbyCutterMakeWeapon.c (written by make_twin.py).
 * source-sha256-lf: adf9a7f2fff0e8f27fd9c0302276626afa59931984fb13038c5827f3a93aa079
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpKirbyCutterMakeWeapon -> BSR's wpKirbyCutterMakeWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpKirbyCutterMakeWeapon (vanilla 0x8016BE8C, ovl3, ROM 0x0E68CC, 196 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/wp/wpkirby/wpkirbycutter.c, with the one Remix 2.0.1 patch folded in:
//
//   0x8016BEA0  JigglypuffKirbyShared.kirby_special_struct_fix  (src/jigglypuffkirbyshared.asm:223, fragment
//       0x8053D294, 64 bytes). Replaces `lui a1, 0x8019` / `addiu a1, a1, -0x6D60` (the weapon descriptor,
//       0x801892A0). Reads fkind (`lw t2, 8(t6)`, t6 = this function's fp); for J Kirby (`addiu t1, r0, 0x30`) a1 is
//       upspecial_struct_jkirby (0x8053D740), else the vanilla descriptor. j back to 0x8016BEA8.
//
// The fragment saves t1/t2 in a temporary 0x10 frame below sp and restores them. The only Remix j/jal into the
// parent's interior is the fragment's j-back.
#include <wp/weapon.h>
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_FTKIND_JKIRBY 0x30

extern WPDesc dWPKirbyCutterWeaponDesc;
extern WPDesc rmxKirbyCutterWeaponDescJKirby;

GObj* rmxHP_wpKirbyCutterMakeWeapon(GObj *fighter_gobj, Vec3f *pos)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    GObj *weapon_gobj = wpManagerMakeWeapon(fighter_gobj, (fp->fkind == RMX_FTKIND_JKIRBY) ? &rmxKirbyCutterWeaponDescJKirby : &dWPKirbyCutterWeaponDesc, pos, (WEAPON_FLAG_COLLPROJECT | WEAPON_FLAG_PARENT_FIGHTER));  // kirby_special_struct_fix
    WPStruct *wp;

    if (weapon_gobj == NULL)
    {
        return NULL;
    }
    wp = wpGetStruct(weapon_gobj);

    wp->lifetime = WPFINALCUTTER_LIFETIME;

    wp->physics.vel_air.x = wp->lr * WPFINALCUTTER_VEL;

    if (mpCollisionGetFCCommonFloor(fp->coll_data.floor_line_id, pos, NULL, NULL, &wp->coll_data.floor_angle) != FALSE)
    {
        wp->coll_data.floor_line_id = fp->coll_data.floor_line_id;

        wpMapSetGround(wp);
    }
    wpMainVelSetModelPitch(weapon_gobj);

    return weapon_gobj;
}
