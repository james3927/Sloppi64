/* SRD twin of src/remix/verified/b2_245_item_stage_setting.c (Item.Gordo.stage_setting_)
 * source-sha256-lf: eb76341324ca85887b509012c625f689ae7d30fd42aa70432493d8363d1a624a */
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
RMX_GORDO_BLAST_DECL();

GObj *rmxItemGordoStageSetting(GObj *fighter_gobj, ITDesc *item_desc, Vec3f *pos, Vec3f *vel)
{
    volatile RMX_PTR_WORD() frame[16];
    u8 *ip;
    u8 *joint;
    u8 *fp;

    frame[6] = (RMX_PTR_WORD())fighter_gobj;
    frame[7] = (RMX_PTR_WORD())pos;
    frame[5] = (RMX_PTR_WORD())itManagerMakeItem(fighter_gobj, item_desc, pos, vel, 0);
    if ((GObj *)frame[5] == NULL)
    {
        return NULL;
    }

    ip = *(u8 **)(RMX_BYTE_AT((u8 *)frame[5], 0x84, GObj, user_data.p));
    frame[3] = (RMX_PTR_WORD())ip;
    joint = *(u8 **)(RMX_BYTE_AT((u8 *)frame[5], 0x74, GObj, obj));
    frame[4] = (RMX_PTR_WORD())joint;
    RMX_BYTE_AM(RMX_IT_S32, joint, 0x24, DObj, translate.vec.f.z) = 0;
    *(u16 *)(RMX_BYTE_AT(ip, 0x33E, ITStruct, multi)) = 0;
    gcAddXObjForDObjFixed((DObj *)joint, 0x2E, 0);

    ip = (u8 *)frame[3];
    RMX_GORDO_REHIT(ip);
    RMX_BYTE_AM(RMX_IT_S32, ip, 0x2C0, ITStruct, lifetime) = 0;
    RMX_GORDO_AM(RMX_IT_S32, ip, 0x354) = 4;

    fighter_gobj = (GObj *)frame[6];
    ip = (u8 *)frame[3];
    RMX_BYTE_AM(RMX_FP_PTR, ip, 0x08, ITStruct, owner_gobj) = fighter_gobj;
    fp = *(u8 **)(RMX_AT(fighter_gobj, 0x84, user_data.p));
    RMX_BYTE_IX(ip, 0x15, ITStruct, player) = RMX_BYTE_IX(fp, 0x0D, FTStruct, player);
    RMX_BYTE_IX(ip, 0x14, ITStruct, team) = RMX_BYTE_IX(fp, 0x0C, FTStruct, team);
    /* BSR carries the owner handicap here. Its item type stays intact. */
    RMX_GORDO_HANDICAP(ip, fp);
    RMX_GORDO_AM(RMX_FP_PTR, ip, 0x1C4) = fighter_gobj;
    RMX_BYTE_AM(RMX_IT_S32, ip, 0x248, ITStruct, damage_coll.hitstatus) = 0;
    RMX_BYTE_AM(RMX_IT_S32, ip, 0x10C, ITStruct, attack_coll.attack_state) = 0;
    RMX_GORDO_AM(RMX_IT_S32, ip, 0x1C8) = RMX_IT_S32(rmxItemGordoAttributes, 0x08);
    RMX_GORDO_AM(RMX_IT_S32, ip, 0x1CC) = 0;
    RMX_GORDO_AM(RMX_IT_S32, ip, 0x1D0) = 0;
    RMX_GORDO_AM(RMX_IT_S32, ip, 0x1D4) = 0;
    RMX_BYTE_AM(RMX_IT_S32, ip, 0x110, ITStruct, attack_coll.damage) = RMX_IT_S32(rmxItemGordoAttributes, 0x18);
    RMX_GORDO_BLAST(ip);
    return (GObj *)frame[5];
}
