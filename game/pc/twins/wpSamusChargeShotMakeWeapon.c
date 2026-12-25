/* SRD twin of src/remix/hook-parents/wpSamusChargeShotMakeWeapon.c (written by make_twin.py).
 * source-sha256-lf: 108b302bbdf80a1fe315a54b61c6bcbed7a0040390fdaa575357a660ae76f7d1
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpSamusChargeShotMakeWeapon -> BSR's wpSamusChargeShotMakeWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpSamusChargeShotMakeWeapon (vanilla 0x80168DDC, ovl3, ROM 0x0E381C, 292 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/wp/wpsamus/wpsamuschargeshot.c, with the Remix 2.0.1 patches folded in:
//
//   0x80168E08  PokemonAnnouncer.charging_announcement_ (src/PokemonAnnouncer.asm:698, fragment 0x80510470), `j`:
//               on the is_release == FALSE arm only (the release arm branches past it).
//   0x80168E14  SamusShared.get_chargeinstructions_struct_ (src/samusshared.asm:50, fragment 0x8053E868), `j`:
//               weapon desc by character (Kirby: copied character). 0x80168E18 is nopped (moved into the fragment).
//   0x80168E50  DSamusNSP.charge_level_patch_ (src/DSamus/DSamusSpecial.asm:545, fragment 0x80547ED0), `jal`:
//               replaces wpSamusChargeShotLaunch for a Dark Samus owner or the Dark Samus Kirby hat (0x13).
//   0x80168E84  MewtwoNSP.charge_fgm_fix_ (src/Mewtwo/MewtwoSpecial.asm:1075, fragment 0x8055A054), `j`: charge
//               sound from MewtwoNSP.charge_level_array for Mewtwo. 0x80168E88 now holds the `addu`.
//
// Note: the announcer_main_ call is factored into rmxChargeAnnounce (only called when PokemonAnnouncer is enabled)
// and DSamusNSP.charge_level_patch_ is inlined so rmxHP_wpSamusChargeShotMakeWeapon keeps the exact vanilla 0x28
// stack frame (preventing a deeper stale $ra slot on the stack page 0x8027d000).
#include <wp/weapon.h>
#include <ft/fighter.h>
#include <reloc_data.h>
#include "rmx.h"

extern alSoundEffect* RMX_XN(func_800269C0_275C0)(u16);
extern void ftParamPlayLoopSFX(FTStruct*, u16);
extern wpSamusChargeShotAttributes dWPSamusChargeShotWeaponAttributes[];
extern WPDesc dWPSamusChargeShotWeaponDesc;
extern void wpSamusChargeShotLaunch(GObj *weapon_gobj);
extern sb32 wpSamusChargeShotProcDead(GObj *weapon_gobj);

typedef struct { u8 pad0[0x18]; s32 charge_fgm_id; u8 pad1C[0x8]; } RmxMewtwoCharge;   // 0x24, as vanilla entries

extern s32 rmxAnnouncerToggle(void);                    // PokemonAnnouncer.toggle_announcer_
extern u64 rmxAnnouncerMain(s32, s32, u32*);            // PokemonAnnouncer.announcer_main_
extern u32 rmxChargeCall;                               // PokemonAnnouncer.charge_call
extern WPDesc rmxChargeDescDSamus;                      // SamusShared.charge_anim_struct
extern WPDesc rmxChargeDescJSamus;                      // SamusShared.charge_anim_struct_jsamus
extern WPDesc rmxChargeDescESamus;                      // SamusShared.charge_anim_struct_esamus
extern WPDesc rmxChargeDescMewtwo;                      // MewtwoNSP.projectile_struct
extern void rmxDSamusApplyChargeLevel(GObj*);           // DSamusNSP.apply_charge_level_
extern RmxMewtwoCharge rmxMewtwoChargeLevelArray[];     // MewtwoNSP.charge_level_array

// PokemonAnnouncer.charging_announcement_ (invoked only when rmxAnnouncerToggle() == 0)
static void rmxChargeAnnounce(void)
{
    union
    {
        u64 both;
        struct { u32 v0; u32 v1; } reg;
    } call;

    call.both = rmxAnnouncerMain(3, 1, &rmxChargeCall);

    if (call.reg.v0 == 0)
    {
        func_800269C0_275C0(call.reg.v1);
    }
}

// 0x80168DDC
GObj* rmxHP_wpSamusChargeShotMakeWeapon(GObj *fighter_gobj, Vec3f *pos, s32 charge_level, sb32 is_release)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    GObj *weapon_gobj;
    WPStruct *wp;
    WPDesc *desc;
    s32 kind;

    if ((is_release == FALSE) && (rmxAnnouncerToggle() == 0))
    {
        rmxChargeAnnounce();
    }
    // get_chargeinstructions_struct_
    kind = fp->fkind;

    if ((kind == nFTKindKirby) || (kind == 0x30))
    {
        kind = fp->passive_vars.kirby.copy_id;
    }
    if (kind == 0x22)                   // Dark Samus
    {
        desc = &rmxChargeDescDSamus;
    }
    else if (kind == 0x24)              // JSamus
    {
        desc = &rmxChargeDescJSamus;
    }
    else if (kind == 0x33)              // ESamus
    {
        desc = &rmxChargeDescESamus;
    }
    else if (kind == 0x39)              // Mewtwo
    {
        desc = &rmxChargeDescMewtwo;
    }
    else
    {
        desc = &dWPSamusChargeShotWeaponDesc;
    }
    weapon_gobj = wpManagerMakeWeapon(
        fighter_gobj, desc, pos,
        (is_release != FALSE) ? (WEAPON_FLAG_COLLPROJECT | WEAPON_FLAG_PARENT_FIGHTER) : WEAPON_FLAG_PARENT_FIGHTER
    );

    if (weapon_gobj == NULL)
    {
        return NULL;
    }
    wp = wpGetStruct(weapon_gobj);

    wp->weapon_vars.charge_shot.is_release = is_release;
    wp->weapon_vars.charge_shot.charge_size = charge_level;

    if (is_release != FALSE)
    {
        // DSamusNSP.charge_level_patch_
        GObj *owner_gobj = wp->owner_gobj;

        if ((owner_gobj != NULL) && (ftGetStruct(owner_gobj) != NULL) &&
            ((ftGetStruct(owner_gobj)->fkind == 0x22) || (*(s8*)(RMX_AT(ftGetStruct(owner_gobj), 0x980, modelpart_status[2].modelpart_id_base)) == 0x13)))
        {
            rmxDSamusApplyChargeLevel(weapon_gobj);
        }
        else
        {
            wpSamusChargeShotLaunch(weapon_gobj);
        }
    }
    else
    {
        wp->attack_coll.attack_state = nGMAttackStateOff;
        wp->weapon_vars.charge_shot.is_full_charge = FALSE;

        wp->weapon_vars.charge_shot.owner_gobj = fighter_gobj;

        // charge_fgm_fix_
        kind = fp->fkind;

        if ((kind == nFTKindKirby) || (kind == 0x30))
        {
            kind = fp->passive_vars.kirby.copy_id;
        }
        if (kind != 0x39)
        {
            ftParamPlayLoopSFX(fp, dWPSamusChargeShotWeaponAttributes[wp->weapon_vars.charge_shot.charge_size].charge_fgm_id);
        }
        else
        {
            RmxMewtwoCharge *entry = &rmxMewtwoChargeLevelArray[wp->weapon_vars.charge_shot.charge_size];

            // the asm loads the whole word and passes it on unmasked
            RMX_CHARGE_LOOP(fp, entry->charge_fgm_id);
        }
    }
    DObjGetStruct(weapon_gobj)->scale.vec.f.x = DObjGetStruct(weapon_gobj)->scale.vec.f.y =
        dWPSamusChargeShotWeaponAttributes[charge_level].gfx_size / WPCHARGESHOT_GFX_SIZE_DIV;

    wp->proc_dead = wpSamusChargeShotProcDead;

    return weapon_gobj;
}
