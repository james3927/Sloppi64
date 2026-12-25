/* SRD twin of pc/callee/rmxConkerDSPGrenadeHurtboxCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 65c0a851124b89846fc11a17cb98706ac3779edf25c6da90b580c25a1b292f7c
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.grenade_hurtbox_collision_ (0x805578F4), rmxConkerDSPGrenadeHurtboxCollision from src/remix/verified/bulk210_conkerdsp.c.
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
extern void rmxConkerDSPGrenadeBeginMain(GObj *gobj);
#ifdef PORT
#include <stddef.h>
#include <it/itremix/itremixconkergrenadevars.h>
#endif
#include "rmx.h"
s32 rmxConkerDSPGrenadeHurtboxCollision(GObj *gobj)
{
    GObj * volatile saved_gobj = gobj;
    volatile s32 stack_pad[4]; /* Saved object plus padding for the 0x30-byte frame. */
    ITStruct *ip;
    f32 x_speed;
    f32 y_speed;
    f32 speed;
    f32 rebound;
    f32 fraction;
    s32 collision;
    s32 rounded_speed;
    u32 duration_delta;
    s32 duration;

#ifndef PORT
    (void)stack_pad[0];
#endif
    rmxConkerDSPGrenadeBeginMain(gobj);
    ip = RMX_AM(RMX_FP_PTR, saved_gobj, 0x84, user_data.p);
    x_speed = *(f32 *)RMX_AT(ip, 0x2C, physics.vel_air.x);
    y_speed = *(f32 *)RMX_AT(ip, 0x30, physics.vel_air.y);
    x_speed = x_speed * x_speed;
    y_speed = y_speed * y_speed;
    speed = sqrtf(x_speed + y_speed);
    rebound = speed * 0.5F; /* 0x3F000000 */
    rebound = rebound + 5.0F; /* 0x40A00000 */
    collision = *(s32 *)RMX_SX(ip, 0x1D4, item_vars, offsetof(ITRemixConkerGrenadeVars, is_hit_collide));
    *(s32 *)RMX_SX(ip, 0x1D4, item_vars, offsetof(ITRemixConkerGrenadeVars, is_hit_collide)) = 0; /* The branch delay slot runs on both paths. */
    if (collision == 0)
    {
        RMX_AM(RMX_FP_U32, ip, 0x2C, physics.vel_air.x) = 0;
        *(f32 *)RMX_AT(ip, 0x30, physics.vel_air.y) = rebound;
    }
    *(s32 *)RMX_SX(ip, 0x1D0, item_vars, offsetof(ITRemixConkerGrenadeVars, hitbox_refresh_timer)) = 0;

    /* cvt.w.s rounds positive speed to nearest, with exact halves going to even. */
    rounded_speed = (s32)speed;
    fraction = speed - (f32)rounded_speed;
    if ((fraction > 0.5F) || ((fraction == 0.5F) && ((rounded_speed & 1) != 0)))
    {
        rounded_speed++;
    }
    /* srl, addu and subu use unsigned word arithmetic before the signed clamp. */
    duration_delta = (u32)rounded_speed + ((u32)rounded_speed >> 1);
    duration = (s32)(RMX_AM(RMX_FP_U32, ip, 0x2C0, lifetime) - duration_delta);
    if (duration < 12)
    {
        duration = 12;
    }
    RMX_AM(RMX_FP_S32, ip, 0x2C0, lifetime) = duration;
    return 0;
}
