/* SRD twin of pc/callee/rmxItemCloudStageSetting.c (callee twin, written by make_callee.py).
 * source-sha256-lf: fee4f37d4d23ffbac9286f8f337f1ef82fc006ca7038e4ce6279ec880b9948d5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.Cloud.stage_setting_ (0x8044DE40), rmxItemCloudStageSetting from src/remix/verified/rc_8044de40_item_cloud_stage_setting.c.
#ifndef PORT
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
#ifdef PORT
#include <it/itmanager.h>
#include <sys/objman.h>
extern void rmxItemCloudBlastZone(GObj *);
#define CLOUD_MAKE itManagerMakeItem
#define CLOUD_MATRIX gcAddXObjForDObjFixed
#include <it/itremix/itremixcloud.h>
#define CLOUD_VARS(ip) ((ITRemixCloudVars *)&((ITStruct *)(ip))->item_vars)
#else
#define CLOUD_VARS(ip) (ip)
#define CLOUD_MAKE RMX_CALL(0x8016E174, void *(*)(void *, void *, void *, void *, u32))
#define CLOUD_MATRIX RMX_CALL(0x80008CC0, void (*)(void *, s32, s32))
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
void *rmxItemCloudStageSetting(void *arg0, void *arg1, void *arg2, void *arg3) {
    void *item_gobj;
    void *ip;
    void *dobj;
    void *fp;
#ifndef PORT
    volatile s32 unused;
#endif

    item_gobj = CLOUD_MAKE(arg0, arg1, arg2, arg3, 0);
    if (item_gobj != NULL) {
        ip = *(void **)RMX_AT((GObj *)item_gobj, 0x84, user_data.p);
        dobj = *(void **)RMX_AT((GObj *)item_gobj, 0x74, obj);
#ifndef PORT
        unused = *(s32 *)RMX_AT((DObj *)dobj, 0x80, mobj);
#endif
        *(s32 *)RMX_AT((DObj *)dobj, 0x24, translate.vec.f.z) = 0;
        *(s32 *)RMX_AT(CLOUD_VARS(ip), 0x2C0, life_timer) = 0;
        *(s16 *)RMX_AT(CLOUD_VARS(ip), 0x33E, death_timer) = 0;
        CLOUD_MATRIX(dobj, 0x2E, 0);
        *(void **)RMX_AT((ITStruct *)ip, 0x08, owner_gobj) = arg0;
        fp = *(void **)RMX_AT((GObj *)arg0, 0x84, user_data.p);
        *RMX_AT((ITStruct *)ip, 0x15, player) = *RMX_AT((FTStruct *)fp, 0x0D, player);
        *RMX_AT((ITStruct *)ip, 0x14, team) = *RMX_AT((FTStruct *)fp, 0x0C, team);
#ifndef PORT
        /* The N64 store overlaps ITStruct.type. BSR copies team and
         * player and preserves the type supplied by the item manager. */
        *((u8 *)ip + 0x12) = *((u8 *)fp + 0x12);
#endif
        *(void **)RMX_AT(CLOUD_VARS(ip), 0x1C4, player_gobj) = arg0;
        *(s32 *)RMX_AT((ITStruct *)ip, 0x248, damage_coll.hitstatus) = 0;
        *(s32 *)RMX_AT((ITStruct *)ip, 0x10C, attack_coll.attack_state) = 0;
        *(s32 *)RMX_AT(CLOUD_VARS(ip), 0x1CC, rotation_direction) = 0;
        *(s32 *)RMX_AT(CLOUD_VARS(ip), 0x1D0, hitbox_refresh_timer) = 0;
        *(s32 *)RMX_AT(CLOUD_VARS(ip), 0x1D4, hitbox_collision_flag) = 0;
#ifdef PORT
        CLOUD_VARS(ip)->blast_zone_proc = rmxItemCloudBlastZone;
#else
        *(u32 *)((u8 *)ip + 0x398) = 0x8044E0D4U;
        unused = *(s32 *)RMX_AT((FTStruct *)fp, 0x44, lr);
        unused = 1;
#endif
    }
    return item_gobj;
}
