/* SRD twin of pc/callee/rmxLankyUSPEndInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b1d2261e757466881875abf8ead4535d737ee03ddec74005f81dbd03a5267428
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyUSP.end_initial_ (0x805894BC), rmxLankyUSPEndInitial from src/remix/verified/bulk075_lankyusp_p1.c.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
extern void ftMainSetStatus(GObj *gobj, s32 action, f32 start_frame, f32 anim_speed, u32 flags);
extern void ftMainPlayAnimEventsAll(GObj *gobj);
void rmxLankyUSPEndInitial(GObj *gobj, s32 arg1, void *arg2, s32 arg3)
{
    FTStruct *fp;

    ftMainSetStatus(gobj, 0xE9, 0.0F, 1.0F, (u32)arg1);
    ftMainPlayAnimEventsAll(gobj);
    fp = ftGetStruct(gobj);
    fp->physics.vel_air.y = 50.0F;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 1;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 1;
}
