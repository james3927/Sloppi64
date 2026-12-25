/* SRD twin of src/remix/verified/bs_038_dragonkingusp_ground_initial.c (DragonKingUSP.ground_initial_)
 * source-sha256-lf: 7b3935cac4d8a569cef4d6a6a2f87bfceb6c487420b3bd9cc160a64b11bb43b4 */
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

extern void rmxDragonKingUSPGroundThrowInitial(GObj *fighter_gobj);

void rmxDragonKingUSPGroundInitial(GObj *gobj)
{
    u8 *fp = *(u8 **)(RMX_AT(gobj, 0x84, user_data.p));

    ftMainSetStatus(gobj, 0xef, 0.0F, 1.0F, 0);

    RMX_DK_CATCH(fp, rmxDragonKingUSPGroundThrowInitial);

    ftMainPlayAnimEventsAll(gobj);

    *(s32 *)(RMX_BYTE_AT(fp, 0x17c, FTStruct, motion_vars.flags.flag0)) = 0;
    *(s32 *)(RMX_BYTE_AT(fp, 0x180, FTStruct, motion_vars.flags.flag1)) = 0;
    *(s32 *)(RMX_BYTE_AT(fp, 0x184, FTStruct, motion_vars.flags.flag2)) = 0;
}
