/* SRD twin of pc/callee/rmxConkerDSPGrenadeMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4a87de486fa4af9aa03449da3f67b92d142d3760586d6ab60ac725d3f0094448
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.grenade_main_ (0x80557328), rmxConkerDSPGrenadeMain from src/remix/verified/bulk164_conkerdsp.c.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifdef PORT
#define fcos __cosf
#else
extern f32 fcos(f32 angle);
extern f32 sinf(f32 angle);
#endif
extern void rmxConkerDSPGrenadeExplosion(GObj *gobj);
extern u8 grenade_attributes_struct[];
/* BSR compares velocity as f32. Both signs of zero retain the previous direction. */
#ifdef PORT
#define GRENADE_X(fp, off) (*(f32 *)((u8 *)(fp) + (off)))
#else
#define GRENADE_X RMX_FP_U32
#endif
#ifdef PORT
#include <stddef.h>
#include <it/itremix/itremixconkergrenadevars.h>
#include <ef/efmanager.h>
#include <math.h>
/* Script 0x55 at 0x800FE9B4, as in the host smoke fix (0008). */
#define efManagerFlameRandomMakeEffect efManagerFlameRandgcMakeEffect
#endif
#include "rmx.h"
s32 rmxConkerDSPGrenadeMain(GObj *gobj)
{
    ITStruct *ip = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    DObj *joint;
    DObj *pin;
    f32 max_speed;
    f32 current_max;
    f32 x_speed;
    f32 y_speed;
    f32 rotation_direction;
    f32 rotation;
    f32 cosine;
    f32 sine;
    f32 pin_x;
    f32 pin_y;
    f32 rotated_x;
    f32 rotated_y;
    union { f32 f; u32 u; } speed;
    volatile Vec3f smoke_pos;
    u32 duration;
    u32 timer;
    u32 damage;

    /* Original frame: 0x40 bytes; smoke coordinates occupy three contiguous words. */
    if (RMX_AM(RMX_FP_S32, ip, 0x108, ga) != 0)
    {
        max_speed = *(f32 *)(grenade_attributes_struct + 0x08);
        current_max = *(f32 *)RMX_SX(ip, 0x1C8, item_vars, offsetof(ITRemixConkerGrenadeVars, max_speed)) - 1.0F;
        *(f32 *)RMX_SX(ip, 0x1C8, item_vars, offsetof(ITRemixConkerGrenadeVars, max_speed)) = current_max;
        if (current_max <= max_speed)
        {
            *(f32 *)RMX_SX(ip, 0x1C8, item_vars, offsetof(ITRemixConkerGrenadeVars, max_speed)) = max_speed;
        }
        itMainApplyGravityClampTVel((ITStruct *)ip,
            *(f32 *)(grenade_attributes_struct + 0x04), *(f32 *)RMX_SX(ip, 0x1C8, item_vars, offsetof(ITRemixConkerGrenadeVars, max_speed)));
    }
    else
    {
        x_speed = *(f32 *)RMX_AT(ip, 0x2C, physics.vel_air.x) * 0.9375F; /* 0x3F700000 */
        *(f32 *)RMX_AT(ip, 0x2C, physics.vel_air.x) = x_speed;
        if (ABSF(x_speed) < 2.0F)
        {
            RMX_AM(RMX_FP_U32, ip, 0x2C, physics.vel_air.x) = 0;
            RMX_AM(RMX_FP_S32, ip, 0x10C, attack_coll.attack_state) = 0;
        }
    }

    duration = RMX_AM(RMX_FP_U32, ip, 0x2C0, lifetime);
    if (duration == 0)
    {
        rmxConkerDSPGrenadeExplosion(gobj);
        goto end;
    }
    RMX_AM(RMX_FP_U32, ip, 0x2C0, lifetime) = duration - 1U;

    rotation_direction = *(f32 *)RMX_SX(ip, 0x1CC, item_vars, offsetof(ITRemixConkerGrenadeVars, rotation_direction));
    /* N64 tests a word. BSR treats both signs of zero as stopped. */
    if (RMX_AM(GRENADE_X, ip, 0x2C, physics.vel_air.x) != 0)
    {
        x_speed = *(f32 *)RMX_AT(ip, 0x2C, physics.vel_air.x);
        rotation_direction = x_speed / ABSF(x_speed);
        *(f32 *)RMX_SX(ip, 0x1CC, item_vars, offsetof(ITRemixConkerGrenadeVars, rotation_direction)) = rotation_direction;
    }
    x_speed = *(f32 *)RMX_AT(ip, 0x2C, physics.vel_air.x);
    y_speed = *(f32 *)RMX_AT(ip, 0x30, physics.vel_air.y);
    x_speed = x_speed * x_speed;
    y_speed = y_speed * y_speed;
    speed.f = sqrtf(x_speed + y_speed);
    rotation = *(f32 *)(grenade_attributes_struct + 0x14) * speed.f;
    rotation = 0.017578125F + rotation; /* 0x3C900000 */
    rotation = rotation * rotation_direction;
    if (speed.u == 0)
    {
        rotation = 0.0F;
    }
    joint = RMX_AM(RMX_FP_PTR, gobj, 0x74, obj);
    *(f32 *)RMX_AT(joint, 0x38, rotate.vec.f.z) = *(f32 *)RMX_AT(joint, 0x38, rotate.vec.f.z) - rotation;

    timer = *(u32 *)RMX_SX(ip, 0x1D0, item_vars, offsetof(ITRemixConkerGrenadeVars, hitbox_refresh_timer));
    if (timer != 0)
    {
        timer -= 1U;
        *(u32 *)RMX_SX(ip, 0x1D0, item_vars, offsetof(ITRemixConkerGrenadeVars, hitbox_refresh_timer)) = timer;
        if (timer != 0)
        {
            goto calculate_damage;
        }
        RMX_AM(RMX_FP_PTR, ip, 0x224, attack_coll.attack_records[0].victim_gobj) = 0;
        RMX_AM(RMX_FP_PTR, ip, 0x22C, attack_coll.attack_records[1].victim_gobj) = 0;
        RMX_AM(RMX_FP_PTR, ip, 0x234, attack_coll.attack_records[2].victim_gobj) = 0;
        RMX_AM(RMX_FP_PTR, ip, 0x23C, attack_coll.attack_records[3].victim_gobj) = 0;
    }
    if (35.0F <= speed.f) /* 0x420C0000 */
    {
        RMX_AM(RMX_FP_PTR, ip, 0x224, attack_coll.attack_records[0].victim_gobj) = 0;
        RMX_AM(RMX_FP_PTR, ip, 0x22C, attack_coll.attack_records[1].victim_gobj) = 0;
        RMX_AM(RMX_FP_PTR, ip, 0x234, attack_coll.attack_records[2].victim_gobj) = 0;
        RMX_AM(RMX_FP_PTR, ip, 0x23C, attack_coll.attack_records[3].victim_gobj) = 0;
    }

calculate_damage:
    damage = (u32)(s32)(0.0703125F * speed.f) + 1U; /* 0x3D900000, trunc.w.s */
    RMX_AM(RMX_FP_U32, ip, 0x110, attack_coll.damage) = damage;
    RMX_AM(RMX_FP_U32, ip, 0x148, attack_coll.knockback_base) = (damage << 3) + 10U;
    duration = RMX_AM(RMX_FP_U32, ip, 0x2C0, lifetime);
    if (duration < 50U && (duration & 7U) == 0)
    {
        joint = RMX_AM(RMX_FP_PTR, gobj, 0x74, obj);
        /* Reuse the three smoke words for theta and cosine, as in the ROM. */
        smoke_pos.x = -*(f32 *)RMX_AT(joint, 0x38, rotate.vec.f.z);
        smoke_pos.y = fcos(smoke_pos.x);
        sine = sinf(smoke_pos.x);
        cosine = smoke_pos.y;
        pin = RMX_AM(RMX_FP_PTR, joint, 0x10, child);
        pin_x = *(f32 *)RMX_AT(pin, 0x1C, translate.vec.f.x);
        pin_y = *(f32 *)RMX_AT(pin, 0x20, translate.vec.f.y);
        rotated_x = (pin_x * cosine) + (pin_y * sine);
        rotated_y = (pin_y * cosine) - (pin_x * sine);
        smoke_pos.x = *(f32 *)RMX_AT(joint, 0x1C, translate.vec.f.x) + rotated_x;
        smoke_pos.y = *(f32 *)RMX_AT(joint, 0x20, translate.vec.f.y) + rotated_y;
        smoke_pos.z = *(f32 *)RMX_AT(joint, 0x24, translate.vec.f.z);
        efManagerFlameRandomMakeEffect((Vec3f *)&smoke_pos);
    }

end:
    *(s32 *)RMX_SX(ip, 0x1D4, item_vars, offsetof(ITRemixConkerGrenadeVars, is_hit_collide)) = 0;
    return 0;
}
