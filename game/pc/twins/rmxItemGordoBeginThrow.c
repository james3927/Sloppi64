/* SRD twin of src/remix/verified/b2_251_item_gordo_begin_throw.c (Item.Gordo.gordo_begin_throw_)
 * source-sha256-lf: e700fed853ea1a41d4bb86e1379680f6b2775c5c2f0ed4c933a03cb6dd8a453d */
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

extern u8 rmxItemGordoItemStateTable[];

void rmxItemGordoBeginThrow(GObj *item_gobj)
{
    GObj *volatile saved_gobj = item_gobj;
    ITStruct *ip;

    ip = *(ITStruct **)(RMX_AT(item_gobj, 0x84, user_data.p));
    RMX_AM(RMX_IT_S32, ip, 0x10C, attack_coll.attack_state) = 1;
    itMapSetAir(ip);
    ip = *(ITStruct **)(RMX_AT(saved_gobj, 0x84, user_data.p));
    *(u16 *)(RMX_AT(ip, 0x33E, multi)) = 0;
    itLinkBombCommonSetHitStatusNormal(saved_gobj);
    itMainSetStatus(saved_gobj, (ITStatusDesc *)rmxItemGordoItemStateTable, 1);
    ip = *(ITStruct **)(RMX_AT(saved_gobj, 0x84, user_data.p));
    RMX_AM(RMX_IT_S32, ip, 0x248, damage_coll.hitstatus) = 0;
}
