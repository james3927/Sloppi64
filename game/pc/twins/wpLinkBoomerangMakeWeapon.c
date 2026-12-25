/* SRD twin of src/remix/hook-parents/wpLinkBoomerangMakeWeapon.c (written by make_twin.py).
 * source-sha256-lf: bfc27c9212c5335a8787c6e8da837aac723216e92ea7ee2f102b143cb20ea221
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpLinkBoomerangMakeWeapon -> BSR's wpLinkBoomerangMakeWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpLinkBoomerangMakeWeapon (vanilla 0x8016DA78, ovl3, ROM 0x0E84B8, 392 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/wp/wplink/wplinkboomerang.c, with all 3 Remix 2.0.1 patches folded in:
//   0x8016DAC0  LinkShared.boomerang_fix_ (src/linkshared.asm:629, fragment 0x8053B040), `j`:
//               selects per-character boomerang WPDesc (resolving Kirby 0x08 / JKirby 0x30 copy_id) for
//               YLink (0x1F), ELink (0x23), JLink (0x27), or vanilla dWPLinkBoomerangWeaponDesc.
//   0x8016DB38  YoungLink.boomerang_speed_ (src/YoungLink/YoungLink.asm:186, fragment 0x80543A88), `j`:
//               uses 70.0F (0x428C0000) instead of 85.0F (0x42AA0000) for YLink / Kirby-YLink tilt boomerang.
//   0x8016DB5C  YoungLink.boomerang_speed_._fast (fragment 0x80543ADC), `j`:
//               uses 99.0F (0x42C60000) instead of 114.0F (0x42E40000) for YLink / Kirby-YLink smash boomerang.
#include <wp/weapon.h>
#include <ft/fighter.h>
#include <reloc_data.h>
#include "rmx.h"

extern WPDesc dWPLinkBoomerangWeaponDesc;
extern sb32 wpLinkBoomerangProcDead(GObj *weapon_gobj);
extern sb32 wpLinkBoomerangProcSetOff(GObj *weapon_gobj);
extern f32 wpLinkBoomerangGetAngleSetVel(Vec3f *vel, FTStruct *fp, s32 lr, f32 vel_mul);

extern WPDesc rmxYLinkBoomerangDesc;    // LinkShared.boomerang_struct (0x8053A6D0)
extern WPDesc rmxELinkBoomerangDesc;    // LinkShared.boomerang_struct_elink (0x8053A850)
extern WPDesc rmxJLinkBoomerangDesc;    // LinkShared.boomerang_struct_jlink (0x8053A9D0)

#define RMX_FTKIND_YLINK    0x1F
#define RMX_FTKIND_ELINK    0x23
#define RMX_FTKIND_JLINK    0x27
#define RMX_FTKIND_JKIRBY   0x30
#define WPLINK_BOOMERANG_FLAG_FORWARD 4

static WPDesc* rmx_boomerang_desc(FTStruct *fp)
{
    s32 kind = fp->fkind;
    if (kind == nFTKindKirby)
    {
        kind = fp->passive_vars.kirby.copy_id;
    }
    if (kind == RMX_FTKIND_JKIRBY)
    {
        kind = fp->passive_vars.kirby.copy_id;
    }
    if (kind == RMX_FTKIND_YLINK)
    {
        return &rmxYLinkBoomerangDesc;
    }
    else if (kind == RMX_FTKIND_ELINK)
    {
        return &rmxELinkBoomerangDesc;
    }
    else if (kind == RMX_FTKIND_JLINK)
    {
        return &rmxJLinkBoomerangDesc;
    }
    return &dWPLinkBoomerangWeaponDesc;
}

static f32 rmx_boomerang_vel(FTStruct *fp, sb32 is_smash)
{
    s32 kind = fp->fkind;
    if (kind == nFTKindKirby)
    {
        kind = fp->passive_vars.kirby.copy_id;
    }
    if (kind == RMX_FTKIND_JKIRBY)
    {
        kind = fp->passive_vars.kirby.copy_id;
    }
    if (is_smash)
    {
        return (kind == RMX_FTKIND_YLINK) ? 99.0F : WPBOOMERANG_VEL_SMASH;
    }
    return (kind == RMX_FTKIND_YLINK) ? 70.0F : WPBOOMERANG_VEL_TILT;
}

GObj* rmxHP_wpLinkBoomerangMakeWeapon(GObj *fighter_gobj, Vec3f *pos)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    GObj *weapon_gobj;
    WPStruct *wp;
    Vec3f offset;

    offset = *pos;

    offset.y += WPBOOMERANG_OFF_Y;

    offset.x = (fp->lr == +1) ? offset.x + WPBOOMERANG_OFF_X : offset.x - WPBOOMERANG_OFF_X;

    weapon_gobj = wpManagerMakeWeapon(fighter_gobj, rmx_boomerang_desc(fp), &offset, WEAPON_FLAG_PARENT_FIGHTER);

    if (weapon_gobj == NULL)
    {
        return NULL;
    }
    wp = wpGetStruct(weapon_gobj);

    wp->lr = fp->lr;

    if (fp->status_vars.link.specialn.is_smash == TRUE)
    {
        wp->lifetime = WPBOOMERANG_LIFETIME_SMASH;
        wp->weapon_vars.boomerang.default_angle = wpLinkBoomerangGetAngleSetVel(
            &wp->physics.vel_air, fp, wp->lr, rmx_boomerang_vel(fp, TRUE)
        );
    }
    else
    {
        wp->lifetime = WPBOOMERANG_LIFETIME_TILT;
        wp->weapon_vars.boomerang.default_angle = wpLinkBoomerangGetAngleSetVel(
            &wp->physics.vel_air, fp, wp->lr, rmx_boomerang_vel(fp, FALSE)
        );
    }
    wp->proc_setoff = wpLinkBoomerangProcSetOff;
    wp->proc_dead = wpLinkBoomerangProcDead;

    wp->is_camera_follow = TRUE;

    wpMainPlayFGM(wp, nSYAudioFGMLinkSpecialNShoot);

    wp->weapon_vars.boomerang.parent_gobj = fighter_gobj;
    wp->weapon_vars.boomerang.flags = WPLINK_BOOMERANG_FLAG_FORWARD;
    wp->weapon_vars.boomerang.homing_delay = 130;
    wp->weapon_vars.boomerang.adjust_angle_delay = 0;

    wpMainVelSetModelPitch(weapon_gobj);

    wp->is_hitlag_victim = TRUE;

    return weapon_gobj;
}
