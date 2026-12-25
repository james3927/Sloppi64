/* SRD twin of src/remix/hook-parents/wpYoshiEggThrowMakeWeapon.c (written by make_twin.py).
 * source-sha256-lf: ce0c679b5bd26aa600767add7c78bc8279985bab72d21bd72ce97123dd4878df
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpYoshiEggThrowMakeWeapon -> BSR's wpYoshiEggThrowMakeWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpYoshiEggThrowMakeWeapon (vanilla 0x8016C498, ovl3, ROM 0x0E6ED8, 168 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/wp/wpyoshi/wpyoshieggthrow.c with Remix 2.0.1 patch folded in:
//   0x8016C4A8  YoshiShared.up_special_struct_fix (fragment 0x8053DCE8, 64 bytes, inline 0x8016C4AC nop):
//               selects YoshiShared.upspecial_struct_jyoshi (0x8053DD80) when fp->fkind == 0x31 (JYOSHI),
//               else vanilla dWPYoshiEggThrowWeaponDesc (0x801892E0).
// Live-in registers: none (s0 = fp loaded by parent before the hook).
#include <wp/weapon.h>
#include <ft/fighter.h>
#include "rmx.h"

extern WPDesc dWPYoshiEggThrowWeaponDesc;
extern WPDesc rmxYoshiEggThrowJYoshiDesc;         // YoshiShared.upspecial_struct_jyoshi (0x8053DD80)
extern void wpYoshiEggThrowProcDisplay(GObj *weapon_gobj);
extern sb32 wpYoshiEggThrowProcDead(GObj *weapon_gobj);

// 0x8016C498
GObj* rmxHP_wpYoshiEggThrowMakeWeapon(GObj *fighter_gobj, Vec3f *pos)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    WPDesc *desc = (fp->fkind == 0x31) ? &rmxYoshiEggThrowJYoshiDesc : &dWPYoshiEggThrowWeaponDesc;
    GObj *weapon_gobj = wpManagerMakeWeapon(fighter_gobj, desc, pos, WEAPON_FLAG_PARENT_FIGHTER);
    WPStruct *wp;

    if (weapon_gobj == NULL)
    {
        return NULL;
    }

    wp = wpGetStruct(weapon_gobj);

    weapon_gobj->proc_display = wpYoshiEggThrowProcDisplay;

    wp->weapon_vars.egg_throw.is_throw = FALSE;

    wp->proc_dead = wpYoshiEggThrowProcDead;

    wp->lifetime = WPEGGTHROW_LIFETIME;

    wp->attack_coll.attack_state = nGMAttackStateOff;

    wp->is_camera_follow = TRUE;

    wp->physics.vel_air.x = wp->physics.vel_air.y = 0.0F;

    wp->weapon_vars.egg_throw.is_spin = wp->weapon_vars.egg_throw.is_throw;
    wp->weapon_vars.egg_throw.lr = fp->lr;

    return weapon_gobj;
}
