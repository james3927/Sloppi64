/* SRD twin of src/remix/hook-parents/wpMarioFireballProcHit.c (written by make_twin.py).
 * source-sha256-lf: ddfa3f6749f864c4c701e13f79e8f5667e5eac193d1bdb216a005e1d1320403e
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpMarioFireballProcHit -> BSR's wpMarioFireballProcHit through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpMarioFireballProcHit (vanilla 0x801686C0, ovl3, ROM 0x0E3100, 56 bytes).
// Vanilla body from ref/ssb-decomp-re wp/wpmario/wpmariofireball.c with one Remix 2.0.1 patch folded in:
//   0x801686CC  Fireball.hit_effect_ (src/Fireball.asm, fragment 0x80536718, 484 bytes), `j`:
//               dispatches hit SFX/GFX by wp->weapon_vars.fireball.index (4 = Dr. Mario/Dr. Luigi pill,
//               3 = Piano note, else vanilla Mario/Luigi fireball sparkle).
#include <wp/weapon.h>
#include <ef/efmanager.h>
#include "rmx.h"

extern u8 dEFManagerDamageNormalLightIDs[];

sb32 rmxHP_wpMarioFireballProcHit(GObj *weapon_gobj)
{
    WPStruct *wp = wpGetStruct(weapon_gobj);
    s32 elem = *(s32 *)(RMX_AT(wp, 0x10C, attack_coll.element));

    if (elem == 4)
    {
        func_800269C0_275C0(0x2C7);
        dEFManagerDamageNormalLightIDs[0] = (*(s32 *)(RMX_AT(wp, 0x2A0, weapon_vars.charge_shot.is_full_charge)) == 1) ? 0x97 : 0x81;
        efManagerDamageNormalLightMakeEffect(&DObjGetStruct(weapon_gobj)->translate.vec.f, 0, *(s32 *)(RMX_AT(wp, 0x234, hit_normal_damage)), 0);
        dEFManagerDamageNormalLightIDs[0] = 0x49;
        return TRUE;
    }

    if (elem == 3)
    {
        func_800269C0_275C0(0x1F);
        efManagerDamageSpawnMDustMakeEffect(&DObjGetStruct(weapon_gobj)->translate.vec.f, wp->lr);
        efManagerDamageNormalLightMakeEffect(&DObjGetStruct(weapon_gobj)->translate.vec.f, 0, *(s32 *)(RMX_AT(wp, 0x234, hit_normal_damage)), 0);
        return TRUE;
    }

    if (wp->kind == 0x21)
    {
        func_800269C0_275C0(nSYAudioFGMExplodeS);
    }
    else
    {
        func_800269C0_275C0(nSYAudioFGMExplodeS);
    }
    efManagerSparkleWhiteMakeEffect(&DObjGetStruct(weapon_gobj)->translate.vec.f);
    return TRUE;
}
