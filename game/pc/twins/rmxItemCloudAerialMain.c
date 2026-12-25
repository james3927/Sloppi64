/* SRD twin of pc/callee/rmxItemCloudAerialMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 43557f53788936891d5e23ce844312f5351fd7dd4192bf5ebac46046f9b7adc2
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.Cloud.cloud_aerial_main_ (0x8044E060), rmxItemCloudAerialMain from src/remix/verified/b2_117_item_cloud_aerial_main.c.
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
#include <it/itremix/itremixcloud.h>
#define CLOUD_VARS(ip) ((ITRemixCloudVars *)&((ITStruct *)(ip))->item_vars)
#else
#define CLOUD_VARS(ip) (ip)
#endif
#include "rmx.h"
#define RMX_IT_S32(ip, off) (*(s32 *)((u8 *)(ip) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#ifndef PORT
extern void RMX_XN(func_800269C0_275C0)(u16 id);
#endif
sb32 rmxItemCloudAerialMain(GObj *item_gobj)
{
    u8 *ip = *(u8 **)RMX_AT(item_gobj, 0x84, user_data.p);
    s32 timer = *(s16 *)RMX_AT(CLOUD_VARS(ip), 0x33E, death_timer) - 1;

    *(s16 *)RMX_AT(CLOUD_VARS(ip), 0x33E, death_timer) = (s16)timer;
    if (timer == 0)
    {
        func_800269C0_275C0(0x113);
        return 1;
    }

    if (timer < 0x16)
    {
        u8 *obj = *(u8 **)RMX_AT((ITStruct *)ip, 0x04, item_gobj);

        *(u32 *)RMX_AT((GObj *)obj, 0x7C, flags) = (u32)(timer & 2) >> 1;
    }

    RMX_AM(RMX_IT_S32, CLOUD_VARS(ip), 0x2C0, life_timer) += 1;
    return 0;
}
