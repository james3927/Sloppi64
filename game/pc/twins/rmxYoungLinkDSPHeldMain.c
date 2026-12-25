/* SRD twin of pc/units/t9/rmxYoungLinkDSPHeldMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 097f776971f6fee5ec2f495f2f2d6a42a5fb42569459fb88a531d6ba01f55c82
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): YoungLinkDSP.held_main_ (0x805424F8), rmxYoungLinkDSPHeldMain from src/remix/verified/turbo_ylink_dsp_held_main.c.
// verified-sha256-lf: b5f1498b352dcfc5f76ba76c1dac51f565957900ecc8096c9bfba882113795d0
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
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
extern sb32 itLinkBombHoldProcUpdate(GObj *item_gobj);
sb32 rmxYoungLinkDSPHeldMain(GObj *item_gobj)
{
    sb32 ret = itLinkBombHoldProcUpdate(item_gobj);
    u8 *ip = (u8 *)item_gobj->user_data.p;
    u8 *dobj = *(u8 **)(RMX_AT((DObj *)item_gobj->obj, 0x10, child));
    GObj *owner = *(GObj **)(RMX_AT((ITStruct *)ip, 0x08, owner_gobj));
    s32 lr;

    if (owner != NULL)
    {
        lr = *(s32 *)(RMX_AT((FTStruct *)owner->user_data.p, 0x44, lr));
        *(s32 *)(RMX_AT((ITStruct *)ip, 0x24, lr)) = lr;
        if (lr >= 0)
        {
            *(u32 *)(RMX_AT((DObj *)dobj, 0x34, rotate.vec.f.y)) = 0;
        }
        else
        {
            *(u32 *)(RMX_AT((DObj *)dobj, 0x34, rotate.vec.f.y)) = 0x40490FDBU;
        }
    }

    RMX_CF(0x80542318, void (*)(GObj *), rmxYoungLinkDSPEndFgm)(item_gobj);
    return ret;
}
