/* SRD twin of src/remix/hook-parents/wpYoshiStarMakeWeapon.c (written by make_twin.py).
 * source-sha256-lf: b0cf198de1acada890b7d8da0a568bb029412847720f8ae967a239090aed34c4
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpYoshiStarMakeWeapon -> BSR's wpYoshiStarMakeWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
/*
 * Hook parent: wpYoshiStarMakeWeapon (vanilla 0x8016C834, ovl3 segment 0x80131B00, ROM 0x0E7274, 288 bytes).
 *
 * Remix patch folded in:
 *  - 0x8016C864 (`lui a1, 0x8019`) -> j YoshiShared.down_special_struct_fix (0x8053DD28), 0x8016C868 (the vanilla
 *    `addiu a1, a1, -0x6ce0`) becomes a nop. The fragment picks the weapon desc passed to wpManagerMakeWeapon by fighter
 *    kind (the Yoshi clone's own main-file pointer): fkind 0x31 (JYOSHI) -> YoshiShared.downspecial_struct_jyoshi
 *    (0x8053DDD0), fkind 0x40 (DEDEDE) -> YoshiShared.downspecial_struct_dedede (0x8053DE20), anything else ->
 *    dWPYoshiStarWeaponDesc (0x80189320). It returns to 0x8016C86C.
 *  - Live-in: the fragment reads `lw t2, 8(v0)` = fp->fkind, with v0 set by the caller. Full ROM scan confirms only two
 *    callers exist (0x8016C96C and 0x8016C984 in wpYoshiStarMakeStars), both loading v0 = ftGetStruct(a0) immediately
 *    before the jal and discarding v0 on return.
 */
#include <ft/fighter.h>
#include <wp/weapon.h>
#include "rmx.h"

extern void *dWPYoshiStarWeaponDesc;
extern void *rmxYoshiStarJYoshiDesc;
extern void *rmxYoshiStarDededeDesc;

static void *rmx_yoshi_star_desc(GObj *fighter_gobj)
{
    s32 fkind = ftGetStruct(fighter_gobj)->fkind;

    if (fkind == 0x31)
    {
        return &rmxYoshiStarJYoshiDesc;
    }
    if (fkind == 0x40)
    {
        return &rmxYoshiStarDededeDesc;
    }
    return &dWPYoshiStarWeaponDesc;
}

GObj* rmxHP_wpYoshiStarMakeWeapon(GObj *fighter_gobj, Vec3f *pos, s32 lr)
{
    GObj *weapon_gobj;
    WPStruct *wp;
    Vec3f offset;
    void *desc;

    offset = *pos;
    desc = rmx_yoshi_star_desc(fighter_gobj);
    offset.y += 20.0F;

    if (lr == 1)
    {
        offset.x += 300.0F;
    }
    else
    {
        offset.x -= 300.0F;
    }
    weapon_gobj = wpManagerMakeWeapon(fighter_gobj, desc, &offset, 0x80000000);

    if (weapon_gobj == NULL)
    {
        return NULL;
    }
    wp = wpGetStruct(weapon_gobj);

    *(s32*)(RMX_AT(wp, 0x268, lifetime)) = 0x10;
    wp->lr = lr;

    wp->physics.vel_air.x = cosf(0.5235988F) * 30.0F * wp->lr;
    wp->physics.vel_air.y = sinf(0.5235988F) * 30.0F;
}
