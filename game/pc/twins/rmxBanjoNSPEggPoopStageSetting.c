/* SRD twin of pc/callee/rmxBanjoNSPEggPoopStageSetting.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 54c5448d0803a93770a7e5d377b91d2d3b9042d12f8f5f677f90ff911f32d00a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): BanjoNSP.egg_poop_stage_setting_ (0x80578038), rmxBanjoNSPEggPoopStageSetting from src/remix/verified/bulk004_banjonsp_p0.c.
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
#include <wp/wpmanager.h>
#include <wp/wpmain.h>
extern void rmxBanjoNSPBackwardEggProjectileStruct(WPDesc *, FTStruct *);
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_B_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_B_S16(p, off) (*(s16 *)((u8 *)(p) + (off)))
#define RMX_B_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define RMX_B_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
GObj *rmxBanjoNSPEggPoopStageSetting(GObj *gobj, Vec3f *pos)
{
    u8 *props = (u8 *)RMX_RA(0x80578540);
#ifdef PORT
    WPDesc native_desc;
    WPDesc *desc = &native_desc;
#else
    u8 *desc = (u8 *)0x80578500;
#endif
    FTStruct *fp = ftGetStruct(gobj);
    GObj *egg;
#ifdef PORT
    WPStruct *ws;
#else
    void *ws;
#endif
    f32 angle;
    f32 speed;
#ifdef PORT
    rmxBanjoNSPBackwardEggProjectileStruct(desc, fp);
    desc->o_attributes = RMX_B_S32(props, 0x28);
    egg = wpManagerMakeWeapon(gobj, desc, pos, 0x80000000);
#else
    volatile s32 pad_a[4]; /* asm frame is 0x50 (s0 at 0x18, ra at 0x1C) */

    (void)pad_a[0];
    RMX_B_S32(desc, 0x0C) = RMX_B_S32(props, 0x28); /* hitbox offset: delay slot before the call */
    egg = RMX_CF(0x801655C8, GObj * (*)(GObj *, void *, void *, u32), wpManagerMakeWeapon)(gobj, desc, pos, 0x80000000);
#endif
    if (egg == NULL)
    {
        return NULL;
    }
    ws = RMX_AM(RMX_B_PTR, egg, 0x84, user_data.p);
    /* Match BSR InitEgg. Its egg flag is the second word in the native union. */
    RMX_AM(RMX_B_S32, ws, 0x029C, weapon_vars.fireball.index) = 0; /* BanjoSpecial.asm sw r0, 0x029C: the fireball index */
    RMX_AM(RMX_B_S16, ws, 0x0146, attack_coll.fgm_id) = 0x28;
    RMX_AM(RMX_B_S32, ws, 0x010C, attack_coll.element) = 0;
    RMX_AM(RMX_B_S32, ws, 0x0268, lifetime) = RMX_B_S32(props, 0x00);
    angle = (RMX_AM(RMX_B_S32, fp, 0x014C, ga) != 1) ? RMX_B_F32(props, 0x18) : RMX_B_F32(props, 0x1C);
    RMX_AM(RMX_B_F32, ws, 0x0028, physics.vel_air.z) = 0.0F;
    speed = RMX_B_F32(props, 0x20);
    RMX_AM(RMX_B_F32, ws, 0x0020, physics.vel_air.x) = (((f32 (*)(f32)) RMX_VS(0x80035CD0, __cosf))(angle) * speed) * (f32)RMX_AM(RMX_B_S32, fp, 0x0044, lr);
    RMX_AM(RMX_B_F32, ws, 0x0024, physics.vel_air.y) = ((f32 (*)(f32)) RMX_VS(0x800303F0, __sinf))(angle) * speed;
#ifdef PORT
    DObjGetStruct(egg)->mobj->palette_id = RMX_B_F32(props, 0x2C);
#else
    RMX_B_F32(RMX_B_PTR(RMX_AM(RMX_B_PTR, egg, 0x74, obj), 0x80), 0x88) = RMX_B_F32(props, 0x2C);
#endif
    RMX_CF(0x80167FA0, void (*)(GObj *), wpMainVelSetModelPitch)(egg);
    return egg;
}
