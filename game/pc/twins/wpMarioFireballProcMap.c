/* SRD twin of src/remix/hook-parents/wpMarioFireballProcMap.c (written by make_twin.py).
 * source-sha256-lf: 1228b4f8072ccd2caaad1394c5503947c28e978a8d9f96034fe81ad5e29ba751
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpMarioFireballProcMap -> BSR's wpMarioFireballProcMap through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <wp/weapon.h>
#include <ef/efmanager.h>
#include "rmx.h"

extern void RMX_XN(func_800269C0_275C0)(u32 sfx_id);
extern wpMarioFireballAttributes dWPMarioFireballWeaponAttributes[];

sb32 rmxHP_wpMarioFireballProcMap(GObj *weapon_gobj)
{
    WPStruct *wp = wpGetStruct(weapon_gobj);
    Vec3f pos;
    f32 vel_min;

    wpMapTestAll(weapon_gobj);

    if (wpMapCheckAllRebound(weapon_gobj, MAP_FLAG_MAIN_MASK,
                             dWPMarioFireballWeaponAttributes[wp->weapon_vars.fireball.index].collide_rebound,
                             &pos) != FALSE)
    {
        if (wp->kind == 0x21)
        {
            vel_min = ((RMX_BOUNCE_MASK() & 0x21) != 0) ? -1280.0F : 20.0F;
        }
        else
        {
            vel_min = dWPMarioFireballWeaponAttributes[wp->weapon_vars.fireball.index].vel_min;
        }

        if (lbCommonMag2D(&wp->physics.vel_air) < vel_min)
        {
            efManagerDustExpandSmallMakeEffect(&DObjGetStruct(weapon_gobj)->translate.vec.f, 1.0F);
            return TRUE;
        }

        wpMainVelSetModelPitch(weapon_gobj);

        if ((wp->attack_coll.element == 4) || (wp->attack_coll.element == 3))
        {
            RMX_BOUNCE_DUST();
        }
        else if (wp->kind == 0x21)
        {
            func_800269C0_275C0(0x506);
        }
        else
        {
            efManagerFireGrindMakeEffect(&DObjGetStruct(weapon_gobj)->translate.vec.f);
        }
    }

    return FALSE;
}
