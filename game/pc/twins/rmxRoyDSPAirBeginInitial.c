/* SRD twin of src/remix/callee/rmxRoyDSPAirBeginInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: db64759dd6c6fe107495725083824725b3856ea06c40fffcbaef4a6de5146460
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): RoyDSP.air_begin_initial_ (0x80585B30), rmxRoyDSPAirBeginInitial from src/remix/verified/b2_422_roydsp_air_begin_initial.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
void rmxRoyDSPAirBeginInitial(GObj *gobj)
{
    FTStruct *fp;

    ftMainSetStatus(gobj, 0xF3, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    fp = *(FTStruct **)(RMX_AT(gobj, 0x84, user_data.p));
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;
    RMX_AM(RMX_FP_S32, fp, 0xB18, status_vars.common.dead.wait) = 0;
}
