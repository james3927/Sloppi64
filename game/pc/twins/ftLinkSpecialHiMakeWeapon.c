/* SRD twin of src/remix/hook-parents/ftLinkSpecialHiMakeWeapon.c (written by make_twin.py).
 * source-sha256-lf: 2289465b454c6a363f3a0964dde682131d0d2402853dd5f651f86260fd7018ae
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftLinkSpecialHiMakeWeapon -> BSR's ftLinkSpecialHiMakeWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftLinkSpecialHiMakeWeapon
#include <ft/fighter.h>
#include <wp/weapon.h>
#include "rmx.h"

// 0x80163D94
void rmxHP_ftLinkSpecialHiMakeWeapon(GObj *fighter_gobj, sb32 is_skip_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    GObj *spin_attack_gobj;
    GObj *effect_gobj;
    Vec3f pos;

    if ((fp->motion_vars.flags.flag0 != 0) && (fp->status_vars.link.specialhi.spin_attack_gobj == NULL))
    {
        fp->motion_vars.flags.flag0 = 0;

        effect_gobj = efManagerLinkSpinAttackMakeEffect(fighter_gobj);
        if (effect_gobj != NULL)
        {
            fp->is_effect_attach = TRUE;

            // Size.link.adjust_usp_gfx_size_ (0x805060F8): replaces the `lbu t9, 0x18f(s1)` site.
            // v0 = the effect GObj returned by efManagerLinkSpinAttackMakeEffect.
            // It patches the effect's render routine pointer (DObj + 0x2C) to a Remix wrapper.
            RMX_LINK_SPIN_EFFECT();
        }
        if (is_skip_gobj == FALSE)
        {
            pos.x = pos.y = pos.z = 0.0F;

            gmCollisionGetFighterPartsWorldPosition(fp->joints[FTLINK_SPINATTACK_SPAWN_JOINT], &pos);

            fp->status_vars.link.specialhi.spin_attack_gobj = wpLinkSpinAttackMakeWeapon(fighter_gobj, &pos);

            if (fp->status_vars.link.specialhi.spin_attack_gobj != NULL)
            {
                WPStruct *wp = wpGetStruct(fp->status_vars.link.specialhi.spin_attack_gobj);
                s32 i;

                // Size.link.adjust_usp_projectile_size_ (0x80506094): replaces the `lw v1, 0x84(v0)` site.
                // v0 = the weapon GObj returned by wpLinkSpinAttackMakeWeapon.
                // It patches the weapon's render routine pointer (DObj + 0x2C) to a Remix wrapper.
                RMX_LINK_SPIN_WEAPON();

                wp->attack_coll.attack_state = nGMAttackStateOff;

                for (i = 0; i < WPSPINATTACK_EXTEND_POS_COUNT; i++)
                {
                    wp->weapon_vars.spin_attack.pos_x[i] = (s16) DObjGetStruct(fighter_gobj)->translate.vec.f.x;
                    wp->weapon_vars.spin_attack.pos_y[i] = (s16) DObjGetStruct(fighter_gobj)->translate.vec.f.y;
                }
            }
        }
    }
}
