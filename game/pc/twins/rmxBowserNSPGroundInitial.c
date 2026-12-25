/* SRD twin of src/remix/callee/rmxBowserNSPGroundInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: fd733b614e96546dc43b68be5f588822e8d5b1acd70191afa77395dbb96b9fd5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BowserNSP.ground_initial_ (0x8054D970), rmxBowserNSPGroundInitial from src/remix/verified/bulk010_bowsernsp.c.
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
void rmxBowserNSPGroundInitial(GObj *fighter_gobj)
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
        status_id = 0x13E;
    }
    else if (RMX_AM(RMX_FP_S32, fp, 0x8, fkind) == 0x30)
    {
        status_id = 0x13E;
    }
    else
    {
        status_id = 0xE4;
    }

    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
