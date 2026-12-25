/* SRD twin of src/remix/callee/rmxDededeNSPGroundBeginInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3eea75e8090520da3a783946a76cd83fdcc1ef280f8af923a221c9e525674d58
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeNSP.ground_begin_initial_ (0x8056CD6C), rmxDededeNSPGroundBeginInitial from src/remix/verified/bulk035_dededensp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
void rmxDededeNSPGroundBeginInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 action;

    if (RMX_AM(RMX_FP_S32, fp, 0x0008, fkind) == 0x40) {
        action = 0xE7;
    } else {
        action = 0x16C;
    }
    ftMainSetStatus(gobj, action, 0.0F, 1.0F, 0);
    RMX_CF(0x80161E08, void (*)(GObj *, s32), ftKirbySpecialNInitStatusVars)(gobj, 0);
    RMX_CF(0x80161E94, void (*)(GObj *), ftKirbySpecialNGotoSetCatchParams)(gobj);
    ftMainPlayAnimEventsAll(gobj);
    fp = ftGetStruct(gobj);
    RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0184, motion_vars.flags.flag2) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0060, physics.vel_ground.x) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0064, physics.vel_ground.y) = 0;
}
