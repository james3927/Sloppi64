/* SRD twin of pc/callee/rmxConkerNSPNutStageSetting.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e39fd601577c4798ce2d31d2f94f631acf393c421864e64b08777369e72f894b
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerNSP.nut_stage_setting_ (0x80556CC8), rmxConkerNSPNutStageSetting from src/remix/verified/bulk165_conkernsp.c.
#ifndef PORT
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#ifdef PORT
#include <wp/weapon.h>
#include <wp/wpmain.h>
#include <ef/efmanager.h>
extern void *srd_home_nut_properties_struct(void);
#include <wp/wpmanager.h>
#include <sys/utils.h>
#define fcos __cosf
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifndef PORT
extern GObj *wpManagerMakeWeapon(GObj *gobj, void *desc, Vec3f *pos, u32 flags);
extern f32 fcos(f32 angle);
extern f32 sinf(f32 angle);
extern void wpMainVelSetModelPitch(GObj *gobj);
#endif
extern void rmxFGMPlay(s32 fgm_id);
#ifdef PORT
#undef nut_properties_struct
#define nut_properties_struct ((u8 *)srd_home_nut_properties_struct())
#else
extern u8 nut_properties_struct[];
#endif
#ifndef PORT
extern u8 nut_projectile_struct[];
#endif
#define P(off) (*(f32 *)(nut_properties_struct + (off)))
#define PW(off) (*(u32 *)(nut_properties_struct + (off)))
#ifdef PORT
GObj *rmxConkerNSPNutStageSetting(GObj *gobj, Vec3f *pos, WPDesc *nut_projectile_struct)
#else
GObj *rmxConkerNSPNutStageSetting(GObj *gobj, Vec3f *pos)
#endif
{
    FTStruct * volatile fp;       /* 0x2C */
    GObj * volatile pg;     /* 0x28 */
    WPStruct * volatile pj;       /* 0x24 */

    f32 volatile bonus;     /* 0x48 */
    s32 fgm;
    f32 a;
#ifndef PORT
    volatile s32 pad[2];

    (void)pad[0];
#endif
    fp = *(FTStruct **)RMX_AT(gobj, 0x84, user_data.p);
    (void)PW(0x24);
#ifdef PORT
    nut_projectile_struct->o_attributes = PW(0x28);
#else
    *(u32 *)(nut_projectile_struct + 0x0C) = PW(0x28);
#endif
    pg = wpManagerMakeWeapon(gobj, nut_projectile_struct, pos, 0x80000000);
    if (pg == NULL)
    {
        return NULL;
    }
    pj = *(WPStruct **)RMX_AT(pg, 0x84, user_data.p);
    *(u32 *)RMX_AT(pj, 0x268, lifetime) = PW(0x00);
    a = P(0x18);
    if (*(s32 *)RMX_AT(fp, 0x14C, ga) != 0)
    {
        a = P(0x1C);
    }
#define POW (*(volatile s32 *)RMX_AT(fp, 0x184, motion_vars.flags.flag2))
    *(f32 *)RMX_AT(pj, 0x1B4, attack_coll.attack_pos[1].pos_curr.x) = (f32)POW;
    fgm = 0x104;
    if (POW != 0)
    {
        fgm = 0x103;
        if (3U < (u32)POW)
        {
            fgm = 0x102;
        }
    }
    rmxFGMPlay(fgm);
    *(s32 *)RMX_AT(pj, 0x104, attack_coll.damage) += POW * 2;
    *(s32 *)RMX_AT(pj, 0x130, attack_coll.knockback_scale) += POW * 12;
    *(s32 *)RMX_AT(pj, 0x138, attack_coll.knockback_base) += POW * 4;
    if (3U < (u32)POW)
    {
        *(u16 *)RMX_AT(pj, 0x146, attack_coll.fgm_id) = 0x1F;
    }
    bonus = 12.0F * (f32)POW;
    {
        union { u32 u; f32 f; } k;
        k.u = 0x3C0EFA39;
        a = a - k.f * (f32)POW;
    }
    *(f32 *)RMX_AT(pj, 0x28, physics.vel_air.z) = 0.0F;

    {
        f32 c = fcos(a);
        *(f32 *)RMX_AT(pj, 0x20, physics.vel_air.x) = (c * (P(0x20) + bonus)) * (f32)*(s32 *)RMX_AT(fp, 0x44, lr);
    }
    {
        f32 sn = sinf(a);
        *(f32 *)RMX_AT(pj, 0x24, physics.vel_air.y) = sn * (P(0x20) + bonus);
    }
    *(f32 *)RMX_AT((*(MObj **)RMX_AT((*(DObj **)RMX_AT(pg, 0x74, obj)), 0x80, mobj)), 0x88, palette_id) = P(0x2C);
    wpMainVelSetModelPitch(pg);
    return pg;
}
