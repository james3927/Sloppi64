/* SRD twin of pc/units/t9/rmxYoungLinkDSPMovingCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 39c199d3a4ef0f4633890b61d5c7aec9fe7d81edd76e65cba4af36895eca2db1
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): YoungLinkDSP.moving_collision_ (0x805426E0), rmxYoungLinkDSPMovingCollision from src/remix/verified/mvp_ylink_bombchu_moving_collision.c.
// verified-sha256-lf: b0929f5b8cbd4a1da0c26c38859ea2062e5cb725ddb7cc98ff4e174ed4935494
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
#include <it/itmap.h>
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
sb32 rmxYoungLinkDSPMovingCollision(GObj *item_gobj)
{
    u8 *ip;
    u16 mask;

    itMapCheckLRWallProcNoFloor(item_gobj, (void (*)(GObj *))RMX_VS(0x80542428, rmxYLinkBombchuNoFloor));
    ip = (u8 *)item_gobj->user_data.p;
    if (*(s32 *)(RMX_AT((ITStruct *)ip, 0x108, ga)) == 0)
    {
        mask = *(u16 *)(RMX_AT((ITStruct *)ip, 0x8E, coll_data.mask_curr)) & 0x21U;
        if (mask != 0)
        {
            if ((mask & 1U) != 0)
            {
                *(f32 *)(RMX_AT((ITStruct *)ip, 0x2C, physics.vel_air.x)) = -34.0F;
                *(s32 *)(RMX_AT((ITStruct *)ip, 0x24, lr)) = -1;
            }
            else
            {
                *(f32 *)(RMX_AT((ITStruct *)ip, 0x2C, physics.vel_air.x)) = 34.0F;
                *(s32 *)(RMX_AT((ITStruct *)ip, 0x24, lr)) = 1;
            }
            RMX_CF(0x805422F0, void (*)(GObj *), rmxYoungLinkDSPUpdateDirection)(item_gobj);
        }
    }

    return FALSE;
}
