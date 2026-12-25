/* SRD twin of src/remix/verified/b2_252_item_gordo_hurtbox_collision.c (Item.Gordo.gordo_hurtbox_collision_)
 * source-sha256-lf: 443a7b06e74bdf3dc92feac20c5415218e992091871f237f7b4ed7b113f77bfb */
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
#define _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_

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
#include "rmx.h"

#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#define RMX_IT_S32(ip, off) (*(s32 *)((u8 *)(ip) + (off)))

#endif

sb32 rmxItemGordoHurtboxCollision(GObj *item_gobj)
{
    u8 *ip;
    f32 vx;
    f32 vy;
    f32 speed;
    f32 rebound;
    f32 fraction;
    s32 collision;
    s32 rounded_speed;
    u32 duration_delta;
    s32 duration;

    ip = *(u8 **)(RMX_AT(item_gobj, 0x84, user_data.p));
    vx = *(f32 *)(RMX_BYTE_AT(ip, 0x2C, ITStruct, physics.vel_air.x));
    vy = *(f32 *)(RMX_BYTE_AT(ip, 0x30, ITStruct, physics.vel_air.y));
    vx = vx * vx;
    vy = vy * vy;
    speed = sqrtf(vx + vy);
    rebound = (speed * 0.5F) + 5.0F;

    collision = RMX_GORDO_AM(RMX_IT_S32, ip, 0x1D4);
    RMX_GORDO_AM(RMX_IT_S32, ip, 0x1D4) = 0;
    if (collision == 0)
    {
        RMX_BYTE_AM(RMX_IT_S32, ip, 0x2C, ITStruct, physics.vel_air.x) = 0;
        *(f32 *)(RMX_BYTE_AT(ip, 0x30, ITStruct, physics.vel_air.y)) = rebound;
    }

    RMX_GORDO_AM(RMX_IT_S32, ip, 0x1D0) = 16;

    rounded_speed = (s32)speed;
    fraction = speed - (f32)rounded_speed;
    if ((fraction > 0.5F) || ((fraction == 0.5F) && ((rounded_speed & 1) != 0)))
    {
        rounded_speed++;
    }

    duration_delta = (u32)rounded_speed + ((u32)rounded_speed >> 1);
    duration = (s32)(*(u32 *)(RMX_BYTE_AT(ip, 0x2C0, ITStruct, lifetime)) - duration_delta);
    if (duration < 0xC)
    {
        duration = 0xC;
    }
    RMX_BYTE_AM(RMX_IT_S32, ip, 0x2C0, ITStruct, lifetime) = duration;
    return 0;
}
