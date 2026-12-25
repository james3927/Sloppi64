/* SRD twin of src/remix/verified/mvp_gordo_aerial_main.c (Item.Gordo.gordo_aerial_main_)
 * source-sha256-lf: a6ab5c97d8c60e1457b4f3b7190828a014cb71c990ab419250a1a2a794d89856 */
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

#pragma intrinsic(sqrtf)

sb32 rmxItemGordoAerialMain(GObj *item_gobj)
{
    u8 *ip = (u8 *)item_gobj->user_data.p;
    u8 *attr = (u8 *)RMX_RA(0x8044D2E8);
    u32 timer;
    f32 dir;
    f32 speed;
    f32 rot_step;
    u8 *dobj;
    s32 hit_timer;

    if (*(s32 *)(RMX_BYTE_AT(ip, 0x108, ITStruct, ga)) != 0)
    {
        f32 max_tvel = *(f32 *)(attr + 8);
        f32 cur_tvel = *(f32 *)(RMX_GORDO_AT(ip, 0x1C8)) - 1.0F;
        if (cur_tvel <= max_tvel)
        {
            *(f32 *)(RMX_GORDO_AT(ip, 0x1C8)) = max_tvel;
        }
        else
        {
            *(f32 *)(RMX_GORDO_AT(ip, 0x1C8)) = cur_tvel;
        }
        itMainApplyGravityClampTVel((ITStruct *)ip, *(f32 *)(attr + 4), *(f32 *)(RMX_GORDO_AT(ip, 0x1C8)));
    }
    else
    {
        f32 vx = *(f32 *)(RMX_BYTE_AT(ip, 0x2C, ITStruct, physics.vel_air.x)) * 0.9375F;
        *(f32 *)(RMX_BYTE_AT(ip, 0x2C, ITStruct, physics.vel_air.x)) = vx;
        if (vx < 0.0F)
        {
            vx = -vx;
        }
        if (vx < 2.0F)
        {
            *(u32 *)(RMX_BYTE_AT(ip, 0x2C, ITStruct, physics.vel_air.x)) = 0;
            *(u32 *)(RMX_BYTE_AT(ip, 0x10C, ITStruct, attack_coll.attack_state)) = 0;
        }
    }

    timer = *(u32 *)(RMX_BYTE_AT(ip, 0x2C0, ITStruct, lifetime));
    if (timer == 0)
    {
        RMX_CF(0x8044CB58, void (*)(GObj *), itRemixWaddleDeeMinionFree)(item_gobj);
        *(u32 *)(RMX_GORDO_AT(ip, 0x1D4)) = 0;
        return TRUE;
    }

    *(u32 *)(RMX_BYTE_AT(ip, 0x2C0, ITStruct, lifetime)) = timer - 1;

    if (RMX_GORDO_MOVING(ip))
    {
        f32 vx = *(f32 *)(RMX_BYTE_AT(ip, 0x2C, ITStruct, physics.vel_air.x));
        f32 avx = (vx < 0.0F) ? -vx : vx;
        dir = vx / avx;
        *(f32 *)(RMX_GORDO_AT(ip, 0x1CC)) = dir;
    }
    else
    {
        dir = *(f32 *)(RMX_GORDO_AT(ip, 0x1CC));
    }

    {
        f32 vx = *(f32 *)(RMX_BYTE_AT(ip, 0x2C, ITStruct, physics.vel_air.x));
        f32 vy = *(f32 *)(RMX_BYTE_AT(ip, 0x30, ITStruct, physics.vel_air.y));
        speed = sqrtf((vx * vx) + (vy * vy));
    }

    rot_step = (0.017578125F + (*(f32 *)(attr + 0x14) * speed)) * dir;

    if (*(s32 *)(RMX_BYTE_AT(ip, 0x108, ITStruct, ga)) == 0)
    {
        *(u32 *)(RMX_GORDO_AT(ip, 0x1D4)) = 0;
        return TRUE;
    }

    dobj = *(u8 **)(RMX_AT(item_gobj, 0x74, obj));
    *(f32 *)(RMX_BYTE_AT(dobj, 0x38, DObj, rotate.vec.f.z)) -= rot_step;

    hit_timer = *(s32 *)(RMX_GORDO_AT(ip, 0x1D0));
    if (hit_timer != 0)
    {
        hit_timer -= 1;
        *(s32 *)(RMX_GORDO_AT(ip, 0x1D0)) = hit_timer;
        if (hit_timer == 0)
        {
            RMX_GORDO_REFRESH(ip);
            if (35.0F <= speed)
            {
                RMX_GORDO_REFRESH(ip);
            }
        }
    }
    else if (35.0F <= speed)
    {
        RMX_GORDO_REFRESH(ip);
    }

    *(u32 *)(RMX_GORDO_AT(ip, 0x1D4)) = 0;
    return FALSE;
}
