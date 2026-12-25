/* SRD twin of src/remix/hook-parents/wpPikachuThunderHeadMakeWeapon.c (written by make_twin.py).
 * source-sha256-lf: b549bcf24dae4ef2835f1fa0ec19c81e5809fa670b491d5f3b3e74e964deff74
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpPikachuThunderHeadMakeWeapon -> BSR's wpPikachuThunderHeadMakeWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpPikachuThunderHeadMakeWeapon (vanilla 0x8016A80C, ovl3). One Remix patch: PikaShared.get_thunder_special_struct_1 at 0x8016A820 picks the weapon desc by fighter kind (0x2D -> 0x8053E5C0, 0x32 -> 0x8053E690, else the vanilla desc); the fragment reads the fighter struct from the caller frame slot sp+0x5C, which is the caller's fp for this fighter.
#include <wp/weapon.h>
#include <ft/fighter.h>
#include <reloc_data.h>
#include "rmx.h"

extern WPDesc dWPPikachuThunderHeadWeaponDesc;

GObj* rmxHP_wpPikachuThunderHeadMakeWeapon(GObj *fighter_gobj, Vec3f *pos, Vec3f *vel)
{
    s32 unused;
    GObj *weapon_gobj;
    WPStruct *wp;
    WPDesc *desc;
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->fkind == 0x2D)
    {
        desc = (WPDesc *)RMX_RA(0x8053E5C0);
    }
    else if (fp->fkind == 0x32)
    {
        desc = (WPDesc *)RMX_RA(0x8053E690);
    }
    else
    {
        desc = &dWPPikachuThunderHeadWeaponDesc;
    }

    weapon_gobj = wpManagerMakeWeapon(fighter_gobj, desc, pos, WEAPON_FLAG_PARENT_FIGHTER);

    if (weapon_gobj == NULL)
    {
        return NULL;
    }
    wp = wpGetStruct(weapon_gobj);

    wp->proc_dead = wpPikachuThunderHeadProcDead;

    wp->lifetime = WPPIKACHUTHUNDER_SPAWN_LIFETIME;

    wp->physics.vel_air = *vel;

    wp->attack_coll.attack_state = nGMAttackStateOff;
    wp->weapon_vars.thunder.thunder_state = nWPPikachuThunderStatusActive;

    wp->group_id = wpManagerGetGroupID();

    DObjGetStruct(weapon_gobj)->mobj->texture_id_curr = 3;

    DObjGetStruct(weapon_gobj)->scale.vec.f.x = 0.5F;
    DObjGetStruct(weapon_gobj)->scale.vec.f.y = 0.5F;
    DObjGetStruct(weapon_gobj)->scale.vec.f.z = 0.5F;

    return weapon_gobj;
}
