/* SRD twin of src/remix/hook-parents/wpNessPKFireProcHit.c (written by make_twin.py).
 * source-sha256-lf: 525f28341a985d0c6c42d9ad5c09cb12ceac7f4f0a7ac977faf16de1d53cdb66
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpNessPKFireProcHit -> BSR's wpNessPKFireProcHit through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpNessPKFireProcHit (vanilla 0x8016AACC, ovl3, ROM 0x0E550C, 184 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/wp/wpness/wpnesspkfire.c, with Remix 2.0.1 patch folded in:
//   0x8016AB68  Lucas.pkfire_explosion (src/Lucas/Lucas.asm:292, fragment 0x8054B540), `j` (0x8016AB6C nopped):
//               reads the power kind stashed at wp+0x78 (written by NessShared.get_pkfire_pointer_ in
//               wpNessPKFireMakeWeapon); if == Lucas (0x26), spawns efManagerSparkleWhiteMakeEffect(&pos)
//               instead of itNessPKFireMakeItem(weapon_gobj, &pos, &vel).
#include <wp/weapon.h>
#include <ef/effect.h>
#include "rmx.h"

#define RMX_FTKIND_LUCAS 0x26

sb32 rmxHP_wpNessPKFireProcHit(GObj *weapon_gobj)
{
    WPStruct *wp = wpGetStruct(weapon_gobj);
    Vec3f pos;
    Vec3f vel;

    vel.x = 0.0F;
    vel.y = 0.0F;
    vel.z = 0.0F;

    pos = wp->physics.vel_air;

    syVectorNorm3D(&pos);

    pos.x = (pos.x * WPPKFIRE_POS_MUL) + DObjGetStruct(weapon_gobj)->translate.vec.f.x;
    pos.y = (pos.y * WPPKFIRE_POS_MUL) + DObjGetStruct(weapon_gobj)->translate.vec.f.y;
    pos.z = (pos.z * WPPKFIRE_POS_MUL) + DObjGetStruct(weapon_gobj)->translate.vec.f.z;

    // Lucas.pkfire_explosion (0x8054B540)
    if (*(s32 *)(RMX_SX(wp, 0x78, weapon_vars, 0)) == RMX_FTKIND_LUCAS)
    {
        efManagerSparkleWhiteMakeEffect(&pos);
    }
    else
    {
        itNessPKFireMakeItem(weapon_gobj, &pos, &vel);
    }

    return TRUE;
}
