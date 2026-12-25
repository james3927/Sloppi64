/* SRD twin of pc/units/t9/rmxYoungLinkDSPThrownCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 41bd1e3d9c1f57dd321617b5a63485b5e38c598885b674c99db887a66767991e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): YoungLinkDSP.thrown_collision_ (0x80542660), rmxYoungLinkDSPThrownCollision from src/remix/verified/mvp_ylink_bombchu_thrown_collision.c.
// verified-sha256-lf: a926e9164bde805f28d9b6fc62a1694f3639c7f221325607d864f7b85c480a77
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
#include <mp/mpprocess.h>
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
extern void itLinkBombFallSetStatus(GObj *item_gobj);
sb32 rmxYoungLinkDSPThrownCollision(GObj *item_gobj)
{
    u8 *ip = (u8 *)item_gobj->user_data.p;

    mpProcessUpdateMain((MPCollData *)(RMX_AT((ITStruct *)ip, 0x38, coll_data)), (sb32 (*)(MPCollData *, GObj *, u32))RMX_VS(0x801736B4, itMapProcAllCheckCollisionFlag), item_gobj, 0xC21);
    if (itMapCheckCollideAllRebound(item_gobj, 0xC21, 0.375F, NULL) != FALSE)
    {
        itLinkBombFallSetStatus(item_gobj);
        ip = (u8 *)item_gobj->user_data.p;
        if ((*(u16 *)(RMX_AT((ITStruct *)ip, 0x92, coll_data.mask_stat)) & 0x800U) != 0)
        {
            RMX_CF(0x80542360, void (*)(GObj *), rmxYLinkBombchuLand)(item_gobj);
        }
    }

    return FALSE;
}
