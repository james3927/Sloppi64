/* SRD twin of pc/units/t9/rmxYoungLinkDSPBeginMoving.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d9be8f658ca7b6d6cb512f43fe6037dabced0350179076442f74414143046ddd
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): YoungLinkDSP.begin_moving_ (0x80542360), rmxYoungLinkDSPBeginMoving from src/remix/verified/bulk349_younglinkdsp.c.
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
#ifdef PORT
#include <it/itfighter/itlinkbomb.h>
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
extern ITStatusDesc rmxYLinkBombchuStatusDescs[];
extern void rmxYoungLinkDSPUpdateDirection(GObj *item_gobj);
void rmxYoungLinkDSPBeginMoving(GObj* arg0)
{
    u8* fp;
    u8* fgm;
    f32 vel_x;

    fp = *(u8**)(RMX_AT(arg0, 0x0084, user_data.p));
    vel_x = 34.0F * (f32)*(s32*)(RMX_AT((ITStruct *)fp, 0x0024, lr));
#ifdef PORT
    ((ITStruct *)fp)->times_landed = 0; /* 0x30 of byte 0x2CE */
#else
    *(u8*)(fp + 0x02CE) = *(u8*)(fp + 0x02CE) & 0xCF;
#endif
    *(s32*)(RMX_AT((ITStruct *)fp, 0x0108, ga)) = 0;
    *(s32*)(RMX_AT((ITStruct *)fp, 0x0030, physics.vel_air.y)) = 0;
    *(s32*)(RMX_AT((ITStruct *)fp, 0x0034, physics.vel_air.z)) = 0;
    *(f32*)(RMX_AT((ITStruct *)fp, 0x002C, physics.vel_air.x)) = vel_x;
    itLinkBombCommonSetHitStatusNormal(arg0);
    itMainSetStatus(arg0, (ITStatusDesc*)RMX_DX(0x80542210, rmxYLinkBombchuStatusDescs), 6);
    fp = *(u8**)(RMX_AT(arg0, 0x0084, user_data.p));
    RMX_BS(u8, (ITStruct *)fp, 0x02CF, 0x20, (((ITStruct *)fp)->is_thrown = TRUE));
    rmxYoungLinkDSPUpdateDirection(arg0);
#ifdef PORT
    fgm = (u8*)RMX_CF(0x800269C0, void *(*)(u16), func_800269C0_275C0)(0x455);
#else
    fgm = (u8*)RMX_CF(0x800269C0, void *(*)(s32), func_800269C0_275C0)(0x455);
#endif
    fp = *(u8**)(RMX_AT(arg0, 0x0084, user_data.p));
#ifdef PORT
    /* BSR cleanup consumes only the native handle. There is no separate
     * saved ID at +0x1D4 (the upper half of a native pointer). */
    *srdBsrYLinkBombchuFgmHandle((ITStruct *)fp) = fgm;
#else
    *(void**)(fp + 0x01D0) = fgm;
    if (fgm == NULL)
    {
        *(s32*)(fp + 0x01D4) = 0;
    }
    else
    {
        *(s32*)(fp + 0x01D4) = *(u16*)(fgm + 0x0026);
    }
#endif
}
