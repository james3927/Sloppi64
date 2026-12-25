/* SRD twin of pc/callee/rmxCrashDSPTurnIntial.c (T9-9, extracted with make_callee.py).
 * source-sha256-lf: bbbe54083d8b04e9514b575b7532fa4386c250bb3cf14407986cee774a8ae9cb */
// SRD callee unit (make_callee.py): CrashDSP.turn_intial_ (0x80580A70), rmxCrashDSPTurnIntial from src/remix/verified/bulk022_crashdsp_p0.c.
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
#include <sys/objanim.h>
extern void *srd_home_track_dig_turn(void);
extern GObj **rmxCrashDigGfxSlot(FTStruct *fp);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_C_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
void rmxCrashDSPTurnIntial(GObj *gobj)
{
    FTStruct *fp;
    GObj *gfx;
#ifndef PORT
    volatile s32 pad[4];

    (void)pad[0];
#endif
    ftMainSetStatus(gobj, 0xE7, 0.0F, 1.0F, 7);
    ftMainPlayAnimEventsAll(gobj);
    fp = ftGetStruct(gobj);
#ifdef PORT
    gfx = *rmxCrashDigGfxSlot(fp);
#else
    gfx = RMX_C_PTR(fp, 0xB1C);
#endif
    if (gfx != NULL)
    {
#ifdef PORT
        gcAddDObjAnimJoint(DObjGetStruct(gfx)->child, srd_home_track_dig_turn(), 0.0F);
#else
        ((void (*)(void *, void *, u32))0x8000BD1C)(RMX_C_PTR(RMX_C_PTR(gfx, 0x74), 0x10), (void *)0x80581310, 0);
#endif
    }
}
