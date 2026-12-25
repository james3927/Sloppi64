/* SRD twin of pc/units/t9/rmxYoungLinkDSPUpdateDirection.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f4ddffcbe6589224f39a33d8e0ab3e6a314c6e1062fc163169a6fe4ac24d1eb7
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): YoungLinkDSP.update_direction_ (0x805422F0), rmxYoungLinkDSPUpdateDirection from src/remix/verified/bulk349_younglinkdsp.c.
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
void rmxYoungLinkDSPUpdateDirection(GObj* arg0)
{
    u8* fp = *(u8**)(RMX_AT(arg0, 0x0084, user_data.p));
    u8* dobj = *(u8**)(RMX_AT(arg0, 0x0074, obj));
    s32 lr = *(s32*)(RMX_AT((ITStruct *)fp, 0x0024, lr));

    *(s32*)(RMX_AT((DObj *)dobj, 0x0034, rotate.vec.f.y)) = 0;
    if (lr < 0)
    {
        *(s32*)(RMX_AT((DObj *)dobj, 0x0034, rotate.vec.f.y)) = 0x40490FDB;
    }
}
