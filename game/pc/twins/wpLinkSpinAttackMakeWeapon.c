/* SRD twin of src/remix/hook-parents/wpLinkSpinAttackMakeWeapon.c (written by make_twin.py).
 * source-sha256-lf: 3e844ab175d7a24a5c7eefd15e68437d0f90d6a0f3dda397e29dfce7a0bfb81e
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpLinkSpinAttackMakeWeapon -> BSR's wpLinkSpinAttackMakeWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpLinkSpinAttackMakeWeapon (vanilla 0x8016CB1C, ovl3, ROM 0x0E755C, 292 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/wp/wplink/wplinkspinattack.c, with Remix 2.0.1 patch folded in:
//   0x8016CB54  LinkShared.up_special_fix_ (src/linkshared.asm:590, fragment 0x8053AFD8), `j` (0x8016CB58 nopped):
//               selects the per-character up-special WPDesc struct for YLink (0x1F), ELink (0x23), JLink (0x27),
//               or vanilla dWPLinkSpinAttackWeaponDesc otherwise.
//
// Note: reads ftGetStruct(fighter_gobj) locally without keeping fp live across wpManagerMakeWeapon so the C
// compiles to the exact vanilla 0x40 stack frame (27bdffc0 afbf001c).
#include <wp/weapon.h>
#include <ft/fighter.h>
#include <reloc_data.h>
#include "rmx.h"

extern WPDesc dWPLinkSpinAttackWeaponDesc;
extern WPDesc rmxYLinkSpinAttackWeaponDesc;
extern WPDesc rmxELinkSpinAttackWeaponDesc;
extern WPDesc rmxJLinkSpinAttackWeaponDesc;

GObj* rmxHP_wpLinkSpinAttackMakeWeapon(GObj *fighter_gobj, Vec3f *pos)
{
    GObj *weapon_gobj;
    WPStruct *wp;
    Vec3f offset = *pos;
    WPDesc *desc;
    s32 fkind = ftGetStruct(fighter_gobj)->fkind;

    offset.y += WPSPINATTACK_OFF_Y;

    if (fkind == 0x1F)
    {
        desc = &rmxYLinkSpinAttackWeaponDesc;
    }
    else if (fkind == 0x23)
    {
        desc = &rmxELinkSpinAttackWeaponDesc;
    }
    else if (fkind == 0x27)
    {
        desc = &rmxJLinkSpinAttackWeaponDesc;
    }
    else
    {
        desc = &dWPLinkSpinAttackWeaponDesc;
    }
    weapon_gobj = wpManagerMakeWeapon(fighter_gobj, desc, &offset, WEAPON_FLAG_PARENT_FIGHTER);

    if (weapon_gobj == NULL)
    {
        return NULL;
    }
    wp = wpGetStruct(weapon_gobj);

    wp->attack_coll.offsets[0].x = WPSPINATTACK_OFF_X;
    wp->attack_coll.offsets[0].y = 0.0F;
    wp->attack_coll.offsets[1].x = -WPSPINATTACK_OFF_X;
    wp->attack_coll.offsets[1].y = 0.0F;

    wp->lr = ftGetStruct(fighter_gobj)->lr;

    wp->lifetime = WPSPINATTACK_LIFETIME;

    wp->proc_dead = wpLinkSpinAttackProcDead;

    bzero(&wp->weapon_vars.spin_attack, sizeof(wp->weapon_vars));

    wp->weapon_vars.spin_attack.vel.x = __cosf(WPSPINATTACK_ANGLE) * WPSPINATTACK_VEL;
    wp->weapon_vars.spin_attack.vel.y = __sinf(WPSPINATTACK_ANGLE) * WPSPINATTACK_VEL;

    wp->physics.vel_air.x = wp->physics.vel_air.y = wp->physics.vel_air.z = 0.0F;

    wpProcessUpdateHitPositions(weapon_gobj);

    return weapon_gobj;
}
