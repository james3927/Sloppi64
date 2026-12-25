/* SRD twin of src/remix/verified/b2_247_item_gordo_collision.c (Item.Gordo.gordo_collision_)
 * source-sha256-lf: cf76f03dd3ab985218c65fea50670f9858b56b078a034fe623487a41b82a61b8 */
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
extern void rmxItemGordoBeginResting(GObj *item_gobj);

sb32 rmxItemGordoCollision(GObj *volatile item_gobj)
{
    volatile s32 frame[16];
    u8 *ip;
    f32 vel_y;

    frame[15] = RMX_BYTE_AM(RMX_IT_S32, *(u8 **)(RMX_AT(item_gobj, 0x74, obj)), 0x38, DObj, rotate.vec.f.z);
    frame[2] = itMapTestAllCollisionFlag(item_gobj, 0x0C21);
    if (frame[2] != 0)
    {
        RMX_BYTE_AM(RMX_IT_S32, *(u8 **)(RMX_AT(item_gobj, 0x74, obj)), 0x38, DObj, rotate.vec.f.z) = frame[15];
    }
    itMapCheckCollideAllRebound(item_gobj, 0x0C21, *(f32 *)(rmxItemGordoAttributes + 0x0C), NULL);

    if (frame[2] != 0)
    {
        ip = *(u8 **)(RMX_AT(item_gobj, 0x84, user_data.p));
        if ((*(u16 *)(RMX_BYTE_AT(ip, 0x92, ITStruct, coll_data.mask_stat)) & 0x0800) == 0)
        {
            rmxItemGordoBeginResting(item_gobj);
        }
        else
        {
            vel_y = *(f32 *)(RMX_BYTE_AT(ip, 0x30, ITStruct, physics.vel_air.y));
            if (vel_y < 0.0F)
            {
                vel_y = -vel_y;
            }
            if (vel_y < 32.0F)
            {
                rmxItemGordoBeginResting(item_gobj);
            }
        }
    }
    return 0;
}
