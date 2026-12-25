/* SRD twin of src/remix/hook-parents/wpNessPKThunderTrailMakeWeapon.c (written by make_twin.py).
 * source-sha256-lf: 24e9d688fa49b200ea994032d45dfe338b73d150a6472cdf3ed8860214029688
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpNessPKThunderTrailMakeWeapon -> BSR's wpNessPKThunderTrailMakeWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpNessPKThunderTrailMakeWeapon (vanilla 0x8016B580, ovl3, ROM 0x0E5FC0, 220 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/wp/wpness/wpnesspkthunder.c with two Remix 2.0.1 patches folded in:
//   0x8016B598  NessShared.get_pkthunder_special_struct2_ (fragment 0x8053C878, 88 bytes, inline 0x8016B59C nop):
//               reads owner FTStruct* from head_wp+0x1B4; selects NessShared.pkthunder_special_struct2 (JNess 0x25),
//               pkthunder_special_struct2_lucas (Lucas 0x26), else vanilla dWPNessPKThunderTrailWeaponDesc.
//   0x8016B5F4  Lucas.usp_thunder_tail_ (fragment 0x8054B61C, 48 bytes):
//               when trail_id == 0 and owner fkind == 0x26 (Lucas), copies group_id from head_wp+0x264 instead of
//               calling wpManagerGetGroupID().
// Live-in registers: none (t0 = head_wp loaded by parent before both hooks).
#include <wp/weapon.h>
#include <ft/fighter.h>
#include "rmx.h"

extern WPDesc dWPNessPKThunderTrailWeaponDesc;
extern WPDesc rmxPKThunderTrailJNessDesc;      // NessShared.pkthunder_special_struct2
extern WPDesc rmxPKThunderTrailLucasDesc;      // NessShared.pkthunder_special_struct2_lucas
extern void wpDisplayPKThunderProcDisplay(GObj *weapon_gobj);

static WPDesc *rmx_pkthunder_trail_desc(WPStruct *head_wp)
{
    s32 fkind = (*(FTStruct**)(RMX_SH(FTStruct*, head_wp, 0x1B4)))->fkind;

    if (fkind == 0x25)
    {
        return &rmxPKThunderTrailJNessDesc;
    }
    if (fkind == 0x26)
    {
        return &rmxPKThunderTrailLucasDesc;
    }
    return &dWPNessPKThunderTrailWeaponDesc;
}

// 0x8016B580
GObj* rmxHP_wpNessPKThunderTrailMakeWeapon(GObj *head_gobj, Vec3f *pos, s32 trail_id)
{
    GObj *trail_gobj;
    WPStruct *trail_wp;
    WPStruct *head_wp = wpGetStruct(head_gobj);
    s32 i;

    trail_gobj = wpManagerMakeWeapon(head_gobj, rmx_pkthunder_trail_desc(head_wp), pos, WEAPON_FLAG_PARENT_WEAPON);

    if (trail_gobj == NULL)
    {
        return NULL;
    }
    trail_wp = wpGetStruct(trail_gobj);

    trail_gobj->proc_display = wpDisplayPKThunderProcDisplay;

    trail_wp->lifetime = WPPKTHUNDER_LIFETIME;

    if (trail_id == 0)
    {
        // Lucas.usp_thunder_tail_ (j 0x8054B61C at 0x8016B5F4)
        if ((*(FTStruct**)(RMX_SH(FTStruct*, head_wp, 0x1B4)))->fkind == 0x26)
        {
            trail_wp->group_id = *(u32*)(RMX_AT(head_wp, 0x264, group_id));
        }
        else
        {
            trail_wp->group_id = RMX_WP_GROUP_ID(head_gobj, trail_gobj);
        }
    }
    else trail_wp->group_id = head_wp->group_id;

    trail_wp->weapon_vars.pkthunder_trail.status = nWPNessPKThunderStatusActive;
    trail_wp->weapon_vars.pkthunder_trail.trail_id = trail_id;
    trail_wp->weapon_vars.pkthunder_trail.parent_gobj = head_gobj;

    if (trail_id != 0)
    {
        head_gobj = head_wp->weapon_vars.pkthunder_trail.head_gobj;
        head_wp = wpGetStruct(head_gobj);
    }
    trail_wp->weapon_vars.pkthunder_trail.head_gobj = head_gobj;

    for (i = 0; i < ARRAY_COUNT(head_wp->weapon_vars.pkthunder.trail_gobj); i++)
    {
        head_wp->weapon_vars.pkthunder.trail_gobj[trail_id] = trail_gobj;
    }
    return trail_gobj;
}
