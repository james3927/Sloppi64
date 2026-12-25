/* SRD twin of pc/callee/rmxLankyUSPAirInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 008431deb2a4fc6b8c058ed939b9d279c3e0cbf5e67934247022da8b937ede77
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyUSP.air_initial_ (0x805893D0), rmxLankyUSPAirInitial from src/remix/verified/bulk075_lankyusp_p0.c.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxLankyUSPAirInitial(GObj* fighter_gobj)
{
    FTStruct* fp = ftGetStruct(fighter_gobj);

    ftMainSetStatus(fighter_gobj, 0xe6, 0.0f, 1.0f, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;
    fp->physics.vel_air.y = 0.0f;
    RMX_BC(u8, fp, 0x18D, 0xF8, (fp->is_absorb = 0, fp->absorb_lr = 0,
                                  fp->is_goto_attack100 = 0, fp->is_fastfall = 0));
}
