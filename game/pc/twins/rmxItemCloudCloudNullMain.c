/* SRD twin of pc/callee/rmxItemCloudCloudNullMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ebee346017caf93f77b3700d96ffaae15689940dbeb3ac69393d41e9d133052e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.Cloud.cloud_null_main_ (0x8044DF0C), rmxItemCloudCloudNullMain from src/remix/verified/rc_8044df0c_item_cloud_cloud_null_main.c.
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
#include <gm/gmcollision.h>
extern ITStatusDesc *rmxItemCloudStatuses(void);
#define CLOUD_STATUS itMainSetStatus
#define CLOUD_POSITION(joint, pos) gmCollisionGetFighterPartsWorldPosition(joint, (Vec3f *)(pos))
#define CLOUD_STATES rmxItemCloudStatuses()
#include <it/itremix/itremixcloud.h>
#define CLOUD_VARS(ip) ((ITRemixCloudVars *)&((ITStruct *)(ip))->item_vars)
#else
#define CLOUD_VARS(ip) (ip)
#define CLOUD_STATUS RMX_CALL(0x80172EC8, void (*)(void *, void *, s32))
#define CLOUD_POSITION RMX_CALL(0x800EDF24, void (*)(void *, void *))
#define CLOUD_STATES (void *)0x8044DE00
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
s32 rmxItemCloudCloudNullMain(GObj *item_gobj) {
#ifndef PORT
    volatile s32 pad[8];
#endif
    void *ip;
    void *owner_gobj;
    void *fp;
    s32 status_id;

#ifndef PORT
    (void)pad[0];
#endif

    ip = *(void **)RMX_AT((GObj *)item_gobj, 0x84, user_data.p);
    owner_gobj = *(void **)RMX_AT((ITStruct *)ip, 0x8, owner_gobj);
    fp = *(void **)RMX_AT((GObj *)owner_gobj, 0x84, user_data.p);
    status_id = *(s32 *)RMX_AT((FTStruct *)fp, 0x24, status_id);

    if ((status_id != 0xDF) && (status_id != 0xE0)) {
        s16 timer;
        void *item_obj;

        if ((status_id == 0xE1) || (status_id == 0xE2)) {
            timer = 0x1E;
        } else {
            timer = 1;
        }

        *(s16 *)RMX_AT(CLOUD_VARS(ip), 0x33E, death_timer) = timer;

        fp = *(void **)RMX_AT((GObj *)(*(void **)RMX_AT((ITStruct *)ip, 0x8, owner_gobj)), 0x84, user_data.p);
        *(f32 *)RMX_AT((ITStruct *)ip, 0x30, physics.vel_air.y) = 0.5F * (*(f32 *)RMX_AT((FTStruct *)fp, 0x90, coll_data.pos_diff.y));
        *(f32 *)RMX_AT((ITStruct *)ip, 0x2C, physics.vel_air.x) = 0.5F * (*(f32 *)RMX_AT((FTStruct *)fp, 0x8C, coll_data.pos_diff.x));

        item_obj = *(void **)RMX_AT((ITStruct *)ip, 0x4, item_gobj);
        *(s32 *)RMX_AT((GObj *)item_obj, 0x7C, flags) = 0;
        CLOUD_STATUS(item_obj, CLOUD_STATES, 1);
    } else {
        void *dobj;
        u8 *pos;
        void *joint;
        s32 frame_timer;

        dobj = *(void **)RMX_AT((GObj *)item_gobj, 0x74, obj);
        pos = RMX_AT((DObj *)dobj, 0x1C, translate.vec.f);
        joint = *(void **)RMX_AT((FTStruct *)fp, 0x8E8, joints[0]);

        *(s32 *)RMX_AT((Vec3f *)pos, 0x0, x) = 0;
        *(s32 *)RMX_AT((Vec3f *)pos, 0x4, y) = 0;
        *(s32 *)RMX_AT((Vec3f *)pos, 0x8, z) = 0;
        CLOUD_POSITION(joint, pos);

        dobj = *(void **)RMX_AT((GObj *)item_gobj, 0x74, obj);
        *(s32 *)RMX_AT((DObj *)dobj, 0x38, rotate.vec.f.z) = 0;
        *(s32 *)RMX_AT(CLOUD_VARS((*(void **)RMX_AT((GObj *)item_gobj, 0x84, user_data.p))), 0x1CC, rotation_direction) = 0;

        fp = *(void **)RMX_AT((GObj *)(*(void **)RMX_AT((ITStruct *)ip, 0x8, owner_gobj)), 0x84, user_data.p);
        frame_timer = *(s32 *)RMX_AT((FTStruct *)fp, 0xB18, status_vars.common.dead.wait);
        if (frame_timer >= 0x46) {
            *(s32 *)RMX_AT((GObj *)(*(void **)RMX_AT((ITStruct *)ip, 0x4, item_gobj)), 0x7C, flags) = (s32)((u32)(frame_timer & 2) >> 1);
        }
    }

    *(s32 *)RMX_AT(CLOUD_VARS(ip), 0x2C0, life_timer) += 1;
    return 0;
}
