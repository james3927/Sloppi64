/* SRD twin of pc/callee/rmxCrashDSPDiveInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 2cd633d3d3d35d6b02f789a3864f85bccc150da1a2ebbf55bdb455fd2d094be4
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashDSP.dive_initial_ (0x8058095C), rmxCrashDSPDiveInitial from src/remix/verified/bulk021_crashdsp_p1.c.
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
extern void ftMainPlayAnimEventsAll(GObj *fighter_gobj);
void rmxCrashDSPDiveInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    ftMainSetStatus(fighter_gobj, 0xE9, 0.0f, 1.0f, 7);
    ftMainPlayAnimEventsAll(fighter_gobj);
    fp = ftGetStruct(fighter_gobj);
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;
    fp->physics.vel_air.x = 0.0f;
}
