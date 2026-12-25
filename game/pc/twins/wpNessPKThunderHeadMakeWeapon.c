/* SRD twin of src/remix/hook-parents/wpNessPKThunderHeadMakeWeapon.c (written by make_twin.py).
 * source-sha256-lf: 534d34585905e0a1ca0cbc68cf850093b5917b5f8b20bd2fbc7c27823d1d198d
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpNessPKThunderHeadMakeWeapon -> BSR's wpNessPKThunderHeadMakeWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpNessPKThunderHeadMakeWeapon (vanilla 0x8016B2C4, ovl3, ROM 0x0E5D04, 212 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/wp/wpness/wpnesspkthunder.c with two Remix 2.0.1 patches folded in:
//   0x8016B2DC  NessShared.get_pkthunder_special_struct1_ (fragment 0x8053C81C, 92 bytes, inline 0x8016B2E0 nop):
//               selects NessShared.pkthunder_special_struct1 (JNess 0x25), pkthunder_special_struct1_lucas (Lucas 0x26),
//               else vanilla dWPNessPKThunderHeadWeaponDesc.
//   0x8016B2FC  Lucas.usp_thunder_head_ (fragment 0x8054B5C0, 92 bytes, inline 0x8016B300 nop):
//               for Lucas (0x26), allocates a group ID via wpManagerGetGroupID() and stores it at wp+0x264;
//               always stores ftGetStruct(fighter_gobj) at wp+0x1B4.
// Post-spawn init lives in static rmx_pkthunder_head_finish so rmxHP_wpNessPKThunderHeadMakeWeapon keeps exact
// vanilla -0x18 stack frame (required by wpManagerMakeWeapon 0xDC(sp) caller-stack read).
#include <wp/weapon.h>
#include <ft/fighter.h>
#include "rmx.h"

extern WPDesc dWPNessPKThunderHeadWeaponDesc;
extern WPDesc rmxPKThunderHeadJNessDesc;       // NessShared.pkthunder_special_struct1
extern WPDesc rmxPKThunderHeadLucasDesc;       // NessShared.pkthunder_special_struct1_lucas
extern sb32 wpNessPKThunderHeadProcDead(GObj *weapon_gobj);

static GObj *rmx_pkthunder_head_finish(GObj *fighter_gobj, GObj *weapon_gobj, Vec3f *vel)
{
    WPStruct *wp = wpGetStruct(weapon_gobj);
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 i;

    if (fp->fkind == 0x26)
    {
        *(u32*)(RMX_AT(wp, 0x264, group_id)) = RMX_WP_GROUP_ID(fighter_gobj, weapon_gobj);
    }
    *(FTStruct**)(RMX_SH(FTStruct*, wp, 0x1B4)) = fp;

    wp->proc_dead = wpNessPKThunderHeadProcDead;

    wp->lifetime = WPPKTHUNDER_LIFETIME;

    wp->physics.vel_air = *vel;

    wp->weapon_vars.pkthunder.status = nWPNessPKThunderStatusActive;
    wp->weapon_vars.pkthunder.angle = F_CST_DTOR32(90.0F);
    wp->weapon_vars.pkthunder.parent_gobj = fighter_gobj;

    wp->is_camera_follow = TRUE;

    for (i = 0; i < ARRAY_COUNT(wp->weapon_vars.pkthunder.trail_gobj); i++)
    {
        wp->weapon_vars.pkthunder.trail_gobj[i] = NULL;
    }
    DObjGetStruct(weapon_gobj)->rotate.vec.f.z = wp->weapon_vars.pkthunder.angle - F_CST_DTOR32(90.0F);

    return weapon_gobj;
}

// 0x8016B2C4
GObj* rmxHP_wpNessPKThunderHeadMakeWeapon(GObj *fighter_gobj, Vec3f *pos, Vec3f *vel)
{
    s32 fkind = ftGetStruct(fighter_gobj)->fkind;
    WPDesc *desc;
    GObj *weapon_gobj;

    if (fkind == 0x25)
    {
        desc = &rmxPKThunderHeadJNessDesc;
    }
    else if (fkind == 0x26)
    {
        desc = &rmxPKThunderHeadLucasDesc;
    }
    else
    {
        desc = &dWPNessPKThunderHeadWeaponDesc;
    }
    weapon_gobj = wpManagerMakeWeapon(fighter_gobj, desc, pos, (WEAPON_FLAG_COLLPROJECT | WEAPON_FLAG_PARENT_FIGHTER));

    if (weapon_gobj == NULL)
    {
        return NULL;
    }
    return rmx_pkthunder_head_finish(fighter_gobj, weapon_gobj, vel);
}
