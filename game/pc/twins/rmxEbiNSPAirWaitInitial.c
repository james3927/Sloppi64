/* SRD twin of src/remix/callee/rmxEbiNSPAirWaitInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4e45cd1f5b1e8b3e1d71730ef1038080e561d738a8d9105af0a1e5a07da018b4
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): EbiNSP.air_wait_initial_ (0x8057AF1C), rmxEbiNSPAirWaitInitial from src/remix/verified/rc_8057af1c_ebinsp_air_wait_initial.c.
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
void rmxEbiNSPAirWaitInitial(GObj *gobj)
{
    FTStruct *fp;
    s32 fkind;
    s32 status_id;

    fp = ftGetStruct(gobj);
    fkind = fp->fkind;
    if (fkind == 8 || fkind == 0x30) {
        status_id = 0x1A9;
    } else {
        status_id = 0xED;
    }
#ifdef PORT
    ftMainSetStatus(gobj, status_id, 0.0F, 1.0F, 0x800);
    ftMainPlayAnimEventsAll(gobj);
#else
    RMX_CF(0x800E6F24, void (*)(GObj *, s32, u32, u32, u32), ftMainSetStatus)(gobj, status_id, 0, 0x3F800000, 0x800);
    RMX_CF(0x800E0830, void (*)(GObj *), ftMainPlayAnimEventsAll)(gobj);
#endif
}
