/* SRD twin of src/remix/verified/mvp_gordo_null_main.c (Item.Gordo.gordo_null_main_)
 * source-sha256-lf: 3ad349af68b0fa2336bd083d40c4bbc268a8a6a71de87baf6c8e56f1043683d2 */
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

sb32 rmxItemGordoNullMain(GObj *item_gobj)
{
    u8 *ip = (u8 *)item_gobj->user_data.p;
    s16 state = *(s16 *)(RMX_BYTE_AT(ip, 0x33E, ITStruct, multi));

    if (state == 0)
    {
        u8 *dobj = *(u8 **)(RMX_AT(item_gobj, 0x74, obj));
        Vec3f *pos = (Vec3f *)(RMX_BYTE_AT(dobj, 0x1C, DObj, translate.vec.f));
        GObj *owner = *(GObj **)(RMX_BYTE_AT(ip, 8, ITStruct, owner_gobj));
        u8 *fp = (u8 *)owner->user_data.p;
        DObj *joint = *(DObj **)(RMX_BYTE_AT(fp, 0x910, FTStruct, joints[10]));

        pos->x = 128.0F;
        pos->y = 0.0F;
        pos->z = 0.0F;
        gmCollisionGetFighterPartsWorldPosition(joint, pos);

        dobj = *(u8 **)(RMX_AT(item_gobj, 0x74, obj));
        *(u32 *)(RMX_BYTE_AT(dobj, 0x24, DObj, translate.vec.f.z)) = 0;
        *(u32 *)(RMX_BYTE_AT(dobj, 0x38, DObj, rotate.vec.f.z)) = 0;
        *(u32 *)(RMX_GORDO_AT(ip, 0x1CC)) = 0;
    }
    else if (state == -1)
    {
        *(u32 *)(RMX_BYTE_AT(ip, 0xC, ITStruct, kind)) = 0x1C;
        return TRUE;
    }
    else
    {
        RMX_CF(0x8044D538, void (*)(GObj *, GObj *), srd_twin_itRemixGordoThrowInitial)(item_gobj, *(GObj **)(RMX_BYTE_AT(ip, 8, ITStruct, owner_gobj)));
        RMX_CF(0x8044CB04, void (*)(GObj *), itRemixWaddleDeeRemoveMinionCheck)(item_gobj);
    }

    *(s32 *)(RMX_BYTE_AT(ip, 0x2C0, ITStruct, lifetime)) += 1;
    return FALSE;
}
