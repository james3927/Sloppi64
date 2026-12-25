/* SRD twin of src/remix/callee/rmxLankyNSPAirInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 23b8c392cc3c04f64b3a7cb62b18b6c54cefacffebc7b8c12341c35356ccc2c5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyNSP.air_initial_ (0x80588F3C), rmxLankyNSPAirInitial from src/remix/verified/bulk074_lankynsp_p0.c.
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
#define RMX_L_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
void rmxLankyNSPAirInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 kind = RMX_AM(RMX_L_S32, fp, 0x0008, fkind);
    s32 action;

    if (kind == 8)
    {
        action = 454;
    }
    else if (kind == 0x30)
    {
        action = 454;
    }
    else
    {
        action = 0xE0;
    }
    ftMainSetStatus(gobj, action, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    fp = ftGetStruct(gobj);
    RMX_AM(RMX_L_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_L_S32, fp, 0x0180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_L_S32, fp, 0x0184, motion_vars.flags.flag2) = 0;
    RMX_FWM(RMX_L_S32, s32, fp, 0x0B20) = 3; /* ammo */
}
