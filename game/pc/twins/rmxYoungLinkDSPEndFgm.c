/* SRD twin of pc/units/t9/rmxYoungLinkDSPEndFgm.c (callee twin, written by make_callee.py).
 * source-sha256-lf: eb70787b63165a8795a3fc940733fb2cf654e0f815b49540327e446d58d13288
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): YoungLinkDSP.end_fgm_ (0x80542318), rmxYoungLinkDSPEndFgm from src/remix/verified/bulk349_younglinkdsp.c.
// verified-sha256-lf: 5c87ad5aef942773ace662beb77d209c55fd2de627a9c088e0cd839ebd61f98b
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
/* Native updates preserve their own return value. As in BeginMoving,
 * the port owns one handle, with no adjacent saved-ID word. The stop
 * function resolves both ordinary and rollback audio handles. */
#ifdef PORT
void rmxYoungLinkDSPEndFgm(GObj* arg0)
#else
s32 rmxYoungLinkDSPEndFgm(GObj* arg0)
#endif
{
    ITStruct *ip = *(ITStruct **)(RMX_AT(arg0, 0x0084, user_data.p));
#ifdef PORT
    void *fgm = *srdBsrYLinkBombchuFgmHandle(ip);
#else
    u8 *fp = (u8 *)ip;
    u8 *fgm = *(u8 **)(fp + 0x01D0);
    u32 id;
    u32 saved;
#endif

    if (fgm != NULL)
    {
        RMX_BOMBCHU_CLEAR(ip, 0x01D0);
#ifdef PORT
        func_80026738_27338(fgm);
#else
        id = *(u16*)(fgm + 0x0026);
        if (id != 0)
        {
            saved = *(u32*)(fp + 0x01D4);
            *(s32*)(fp + 0x01D4) = 0;
            if (id == saved)
            {
                RMX_CF(0x80026738, void (*)(void*), func_80026738_27338)(fgm);
            }
        }
#endif
    }
#ifndef PORT
    if (*(u32*)(fp + 0x0378) == 0x80542554U && *(u16*)(fp + 0x033E) == 6)
    {
        return 1;
    }
    return 0;
#endif
}
