/* SRD twin of src/remix/verified/b2_246_item_gordo_throw_initial.c (Item.Gordo.gordo_throw_initial_)
 * source-sha256-lf: 55c58b647588f51c935429bbb4faf95e4ac6ae29809f4d6f19ee543a465b4624 */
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

extern u8 rmxItemGordoAttributes[];
extern void rmxItemGordoBeginThrow(GObj *item_gobj);

extern f32 fcos(f32 angle);
extern f32 sinf(f32 angle);

void rmxItemGordoThrowInitial(GObj *item_gobj, GObj *fighter_gobj)
{
    volatile RMX_PTR_WORD() frame[16];
    union
    {
        u32 u;
        f32 f;
    } k;
    u8 *joint;
    u8 *ip;
    u8 *fp;
    f32 angle;
    f32 trig;
    s32 lr;

    frame[6] = (RMX_PTR_WORD())item_gobj;
    frame[7] = (RMX_PTR_WORD())fighter_gobj;

    joint = *(u8 **)(RMX_AT(item_gobj, 0x74, obj));
    k.u = 0xC3480000;
    angle = *(f32 *)(RMX_BYTE_AT(joint, 0x20, DObj, translate.vec.f.y)) + k.f;
    RMX_BYTE_AM(RMX_IT_S32, joint, 0x24, DObj, translate.vec.f.z) = 0;
    *(f32 *)(RMX_BYTE_AT(joint, 0x20, DObj, translate.vec.f.y)) = angle;

    ip = *(u8 **)(RMX_AT(item_gobj, 0x84, user_data.p));
    RMX_GORDO_REHIT(ip);
    RMX_BYTE_AM(RMX_IT_S32, ip, 0x2C0, ITStruct, lifetime) = RMX_IT_S32(rmxItemGordoAttributes, 0x00);
    RMX_GORDO_AM(RMX_IT_S32, ip, 0x354) = 4;

    fp = *(u8 **)(RMX_AT(fighter_gobj, 0x84, user_data.p));
    k.u = 0xBC000000;
    angle = *(f32 *)(rmxItemGordoAttributes + 0x10) +
            (k.f * ((f32)*(s8 *)(RMX_BYTE_AT(fp, 0x1C2, FTStruct, input.pl.stick_range.x)) * (f32)RMX_BYTE_AM(RMX_FP_S32, fp, 0x44, FTStruct, lr)));
    *(volatile f32 *)&frame[12] = angle;
    trig = fcos(angle);

    fp = *(u8 **)(RMX_AT((GObj *)frame[7], 0x84, user_data.p));
    lr = RMX_BYTE_AM(RMX_FP_S32, fp, 0x44, FTStruct, lr);
    ip = *(u8 **)(RMX_AT((GObj *)frame[6], 0x84, user_data.p));
    RMX_BYTE_AM(RMX_IT_S32, ip, 0x24, ITStruct, lr) = lr;
    *(f32 *)(RMX_BYTE_AT(ip, 0x2C, ITStruct, physics.vel_air.x)) = (*(f32 *)(rmxItemGordoAttributes + 0x08) * trig) * (f32)lr;

    trig = sinf(*(volatile f32 *)&frame[12]);

    ip = *(u8 **)(RMX_AT((GObj *)frame[6], 0x84, user_data.p));
    *(f32 *)(RMX_BYTE_AT(ip, 0x30, ITStruct, physics.vel_air.y)) = *(f32 *)(rmxItemGordoAttributes + 0x08) * trig;
    RMX_BYTE_AM(RMX_IT_S32, ip, 0x34, ITStruct, physics.vel_air.z) = 0;
    RMX_BYTE_AM(RMX_IT_S32, ip, 0x10C, ITStruct, attack_coll.attack_state) = 1;

    rmxItemGordoBeginThrow((GObj *)frame[6]);

    fp = *(u8 **)(RMX_AT((GObj *)frame[7], 0x84, user_data.p));
    mpCommonRunItemCollisionDefault((GObj *)frame[6], *(Vec3f **)(RMX_BYTE_AT(fp, 0x78, FTStruct, coll_data.p_translate)), (MPCollData *)(RMX_BYTE_AT(fp, 0x78, FTStruct, coll_data)));
}
