/* SRD twin of pc/callee/rmxCrashDSPCreateDigGfx.c (T9-9, extracted with make_callee.py).
 * source-sha256-lf: 12fe98b51dddab725d3c2f69e67ac22e5fe2f47ba973404705079a3fd09fe7f0 */
// SRD callee unit (make_callee.py): CrashDSP.create_dig_gfx_ (0x8058101C), rmxCrashDSPCreateDigGfx from src/remix/verified/bulk022_crashdsp_p1.c.
#ifndef PORT
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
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
#ifdef PORT
#include <ef/efmanager.h>
extern GObj **rmxCrashDigGfxSlot(FTStruct *fp);
extern EFDesc *rmxCrashDigDesc(GObj *fighter_gobj, u32 offset);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
GObj *rmxCrashDSPCreateDigGfx(GObj *gobj)
{
#ifdef PORT
    EFDesc *desc = rmxCrashDigDesc(gobj, 0xCC0);
    GObj *gfx = efManagerMakeEffectNoForce(desc);
    if (gfx == NULL)
    {
        /* The native pointer can still hold data from the previous status. */
        *rmxCrashDigGfxSlot(ftGetStruct(gobj)) = NULL;
        return NULL;
    }
#else
    u8 *desc = (u8 *)0x805812E8;
    GObj *gfx;

    *(u32 *)(desc + 4) = *(u32 *)0x804CB1C0 + 0xCC0;
    gfx = ((GObj *(*)(void *, GObj *))0x800FDAFC)(desc, gobj);
#endif
    if (gfx != NULL)
    {
        EFStruct *special = *(EFStruct **)RMX_AT(gfx, 0x84, user_data.p);
        FTStruct *fp;
        DObj *top;
        DObj *ptop;

        *(GObj **)RMX_AT(special, 4, fighter_gobj) = gobj;
        fp = *(FTStruct **)RMX_AT(gobj, 0x84, user_data.p);
        top = *(DObj **)RMX_AT(gfx, 0x74, obj);
        ptop = *(DObj **)RMX_AT(fp, 0x8E8, joints[0]);
        *(DObj **)RMX_AT(top, 0x84, user_data.p) = ptop;
        *(u32 *)RMX_AT(top, 0x34, rotate.vec.f.y) = *(u32 *)RMX_AT(ptop, 0x34, rotate.vec.f.y);
    }
    return gfx;
}
