/* SRD twin of src/remix/callee/rmxEbiNSPGroundBeginInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 8906d4794415eb10d878e1d86f27115d01c15b651e22aaf71e1a9d53437d2c53
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): EbiNSP.ground_begin_initial_ (0x8057ADE4), rmxEbiNSPGroundBeginInitial from src/remix/verified/bulk045_ebinsp_p0.c.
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_E_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
static void rmxEbiBegin(GObj *gobj, s32 ebi, s32 kirby)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 kind = RMX_AM(RMX_E_S32, fp, 0x0008, fkind);
    s32 action = ebi;

    if ((kind == 8) || (kind == 0x30))
    {
        action = kirby;
    }
    ftMainSetStatus(gobj, action, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    fp = ftGetStruct(gobj);
    RMX_AM(RMX_E_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_E_S32, fp, 0x0180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_E_S32, fp, 0x0184, motion_vars.flags.flag2) = 0;
    RMX_AM(RMX_E_S32, fp, 0x0B18, status_vars.common.dead.wait) = 0; /* charge timer */
    RMX_FWM(RMX_E_S32, s32, fp, 0x0B1C) = 0; /* charge flag */
}
void rmxEbiNSPGroundBeginInitial(GObj *gobj)
{
    rmxEbiBegin(gobj, 229, 417);
}
