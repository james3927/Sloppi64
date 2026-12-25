/* SRD twin of src/remix/callee/rmxBowserNSPAirInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 77a0193a886b862899fac732c0793db322ed618a7c025fbac96df8d64c4a195b
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BowserNSP.air_initial_ (0x8054DA04), rmxBowserNSPAirInitial from src/remix/verified/bulk010_bowsernsp.c.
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
void rmxBowserNSPAirInitial(GObj *fighter_gobj)
{
    FTStruct *fp = fighter_gobj->user_data.p;
    s32 status_id;

    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0xB18, status_vars.common.dead.wait) = 0;
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB1C) = 1;
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB20) = 1;
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB24) = 0;
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB28) = 0;
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB2C) = 0;

    if (RMX_AM(RMX_FP_S32, fp, 0x8, fkind) == 0x35)
    {
        RMX_FWM(RMX_FP_S32, s32, fp, 0xB30) = 0x28;
    }

    if (RMX_AM(RMX_FP_S32, fp, 0x8, fkind) == 8)
    {
        status_id = 0x13F;
    }
    else if (RMX_AM(RMX_FP_S32, fp, 0x8, fkind) == 0x30)
    {
        status_id = 0x13F;
    }
    else
    {
        status_id = 0xE7;
    }

    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
