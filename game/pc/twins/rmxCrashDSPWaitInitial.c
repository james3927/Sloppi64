/* SRD twin of pc/callee/rmxCrashDSPWaitInitial.c (T9-9, extracted with make_callee.py).
 * source-sha256-lf: 237f905c9ec4d37fa8e183763c7c53c0ffb7465a0d06ad729554807f04b569ce */
// SRD callee unit (make_callee.py): CrashDSP.wait_initial_ (0x80580A04), rmxCrashDSPWaitInitial from src/remix/verified/bulk021_crashdsp_p2.c.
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
#include <sys/objanim.h>
extern GObj **rmxCrashDigGfxSlot(FTStruct *fp);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifdef PORT
extern void *srd_home_track_dig_wait(void);
#else
extern u8 track_dig_wait[];
#endif
#define RMX_C_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_C_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
#ifdef PORT
#define RMX_C_ANIM gcAddDObjAnimJoint
#undef track_dig_wait
#define track_dig_wait ((AObjEvent32 *)srd_home_track_dig_wait())
#else
#define RMX_C_ANIM ((void (*)(void *, void *, f32))0x8000BD1C)
#endif
void rmxCrashDSPWaitInitial(GObj *gobj)
{
    FTStruct *fp;
    GObj *gfx;

    ftMainSetStatus(gobj, 0xE6, 0.0F, 1.0F, 7);
    ftMainPlayAnimEventsAll(gobj);
    fp = ftGetStruct(gobj);
#ifdef PORT
    gfx = *rmxCrashDigGfxSlot(fp);
#else
    gfx = RMX_C_PTR(fp, 0x0B1C);
#endif
    if (gfx != NULL)
    {
        DObj *top = RMX_AM(RMX_C_PTR, fp, 0x08E8, joints[0]);
        DObj *gj = RMX_AM(RMX_C_PTR, gfx, 0x74, obj);

        RMX_AM(RMX_C_S32, gj, 0x34, rotate.vec.f.y) = RMX_AM(RMX_C_S32, top, 0x34, rotate.vec.f.y);
        RMX_C_ANIM(RMX_AM(RMX_C_PTR, gj, 0x10, child), track_dig_wait, 0.0F);
    }
}
