/* SRD twin of src/remix/callee/rmxItemWaddleDeeMinionHurtboxCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6a8dc0bec271ec6a1ab71c11155e9ccdff859fed9806e90f1ddb4e2063a717e5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.WaddleDee.minion_hurtbox_collision_ (0x8044C184), rmxItemWaddleDeeMinionHurtboxCollision from src/remix/verified/b2_114_item_minion_hurtbox_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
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
#define RMX_IT_S32(ip, off) (*(s32 *)((u8 *)(ip) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#ifdef PORT
#ifdef PORT
#include <it/itremix/itremixwaddledee.h>
#include <it/itmap.h>
#include <mp/mpprocess.h>
#include <gm/gmcollision.h>
#include <stddef.h>
#endif
extern void itRemixWaddleDeeBeginMain(GObj *);
static ITStruct *rmxItemWaddleDeeMinionBeginMain(GObj *item)
{
    itRemixWaddleDeeBeginMain(item);
    return itGetStruct(item);
}
#else
extern u64 rmxItemWaddleDeeMinionBeginMain(GObj *item_gobj);
#endif
#include "rmx.h"
sb32 rmxItemWaddleDeeMinionHurtboxCollision(GObj *item_gobj)
{
    GObj *volatile saved_gobj = item_gobj;
    ITStruct *v1;
    ITStruct *ip;
    f32 vx;
    f32 vy;
    f32 speed;
    f32 rebound;
    f32 fraction;
    s32 collision;
    s32 rounded_speed;
    u32 duration_delta;
    s32 duration;

#ifdef PORT
    v1 = rmxItemWaddleDeeMinionBeginMain(item_gobj);
#else
    v1 = (ITStruct *)(u32)rmxItemWaddleDeeMinionBeginMain(item_gobj);
#endif
    ip = *(ITStruct **)RMX_AT(saved_gobj, 0x84, user_data.p);
    RMX_AM(RMX_IT_S32, v1, 0x10C, attack_coll.attack_state) = 0;

    vx = *(f32 *)RMX_AT(ip, 0x2C, physics.vel_air.x);
    vy = *(f32 *)RMX_AT(ip, 0x30, physics.vel_air.y);
    vx = vx * vx;
    vy = vy * vy;
    speed = sqrtf(vx + vy);
    rebound = (speed * 0.5F) + 5.0F; /* 0x3F000000, 0x40A00000 */

    collision = *(s32 *)RMX_SX(ip, 0x1D4, item_vars, offsetof(ITRemixWaddleDeeVars, is_hitbox_collided));
    *(s32 *)RMX_SX(ip, 0x1D4, item_vars, offsetof(ITRemixWaddleDeeVars, is_hitbox_collided)) = 0; /* branch delay slot runs on both paths */
    if (collision == 0)
    {
        RMX_AM(RMX_IT_S32, ip, 0x2C, physics.vel_air.x) = 0;
        *(f32 *)RMX_AT(ip, 0x30, physics.vel_air.y) = rebound;
    }

    *(s32 *)RMX_SX(ip, 0x1D0, item_vars, offsetof(ITRemixWaddleDeeVars, hitbox_refresh_timer)) = 0;

    /* cvt.w.s rounds non-negative speed to nearest-even (C cast truncates). */
    rounded_speed = (s32)speed;
    fraction = speed - (f32)rounded_speed;
    if ((fraction > 0.5F) || ((fraction == 0.5F) && ((rounded_speed & 1) != 0)))
    {
        rounded_speed++;
    }

    /* srl, addu and subu use unsigned word arithmetic before the signed clamp. */
    duration_delta = rounded_speed + ((u32)rounded_speed >> 1);
    duration = (s32)(*(u32 *)RMX_AT(ip, 0x2C0, lifetime) - duration_delta);
    if (duration < 0xC)
    {
        duration = 0xC;
    }
    RMX_AM(RMX_IT_S32, ip, 0x2C0, lifetime) = duration;
    return 0;
}
