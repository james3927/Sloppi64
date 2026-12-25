/* SRD twin of pc/callee/rmxCrashDSPInitial.c (T9-9, extracted with make_callee.py).
 * source-sha256-lf: 8921801875d4493f4b94e54a42f897b33cf4899489a7792e7b491fad87bbe82f */
// SRD callee unit (make_callee.py): CrashDSP.initial_ (0x805808A4), rmxCrashDSPInitial from src/remix/verified/bulk021_crashdsp_p0.c.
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
extern GObj **rmxCrashDigGfxSlot(FTStruct *fp);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
extern void rmxCrashDSPDiveInitial(GObj *gobj);
#define RMX_C_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
void rmxCrashDSPBeginInitial(GObj *gobj);
void rmxCrashDSPInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    u32 clip = (u32)RMX_AM(RMX_C_S32, fp, 0x00F4, coll_data.floor_flags) & 0x4000;

#ifdef PORT
    RMX_CRASH_SET_DIG_GFX(fp, NULL);
#else
    RMX_C_S32(fp, 0x0B1C) = 0;
#endif
    RMX_FWM(RMX_C_S32, s32, fp, 0x0B20) = -1;
    if (clip == 0)
    {
        rmxCrashDSPBeginInitial(gobj);
    }
    else
    {
        rmxCrashDSPDiveInitial(gobj);
    }
}
