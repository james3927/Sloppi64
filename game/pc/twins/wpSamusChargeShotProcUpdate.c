/* SRD twin of src/remix/hook-parents/wpSamusChargeShotProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: 1792ec9c89908834085e9716b7ce0e7627ed2fb07c70b25f2415684eba448a17
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpSamusChargeShotProcUpdate -> BSR's wpSamusChargeShotProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpSamusChargeShotProcUpdate (vanilla 0x80168BFC, ovl3, ROM 0x0E363C, 200 bytes).
// Vanilla body from ref/ssb-decomp-re wpsamuschargeshot.c with one Remix 2.0.1 patch (fragment 0x80547ED0, `jal`
// at 0x80168C64 replacing `jal wpSamusChargeShotLaunch`; wpSamusChargeShotMakeWeapon enters the same fragment
// and is a different parent). Live-in: a0 = weapon_gobj.
#include <wp/weapon.h>
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_FKIND_DSAMUS      0x22
#define RMX_KIRBY_HAT_DSAMUS  0x13

extern wpSamusChargeShotAttributes dWPSamusChargeShotWeaponAttributes[];
extern void wpSamusChargeShotLaunch(GObj *weapon_gobj);
extern void rmxDSamusApplyChargeLevel(GObj *weapon_gobj);   // DSamusNSP.apply_charge_level_

sb32 rmxHP_wpSamusChargeShotProcUpdate(GObj *weapon_gobj)
{
    WPStruct *wp = wpGetStruct(weapon_gobj);
    GObj *owner_gobj;
    FTStruct *fp;

    if (wp->weapon_vars.charge_shot.is_release == FALSE)
    {
        DObjGetStruct(weapon_gobj)->scale.vec.f.x =
        DObjGetStruct(weapon_gobj)->scale.vec.f.y = dWPSamusChargeShotWeaponAttributes[wp->weapon_vars.charge_shot.charge_size].gfx_size / WPCHARGESHOT_GFX_SIZE_DIV;

        if (wp->weapon_vars.charge_shot.is_full_charge != FALSE)
        {
            wp->weapon_vars.charge_shot.is_release = TRUE;

            // DSamusNSP.charge_level_patch_ (DSamusSpecial.asm:542): owner Dark Samus, or Kirby wearing her hat
            owner_gobj = wpGetStruct(weapon_gobj)->owner_gobj;
            fp = (owner_gobj != NULL) ? ftGetStruct(owner_gobj) : NULL;

            if ((fp != NULL) && ((fp->fkind == RMX_FKIND_DSAMUS) || (RMX_BYTE_IX(((s8*)fp), 0x980, FTStruct, modelpart_status[2].modelpart_id_base) == RMX_KIRBY_HAT_DSAMUS)))
            {
                rmxDSamusApplyChargeLevel(weapon_gobj);
            }
            else wpSamusChargeShotLaunch(weapon_gobj);

            wp->attack_coll.attack_state = nGMAttackStateNew;
            wpProcessUpdateHitPositions(weapon_gobj);
        }
    }
    DObjGetStruct(weapon_gobj)->rotate.vec.f.z -= WPCHARGESHOT_ROTATE_SPEED * wp->lr;

    return FALSE;
}
