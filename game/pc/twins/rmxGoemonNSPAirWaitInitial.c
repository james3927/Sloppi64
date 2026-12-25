/* SRD twin of src/remix/callee/rmxGoemonNSPAirWaitInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: fd17e22b6679aba490545fac716f9f03a9c72f07e4e9cd0d5e0270cae6f968ab
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.air_wait_initial_ (0x805704E4), rmxGoemonNSPAirWaitInitial from src/remix/verified/bulk058_goemonnsp_p1.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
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
void rmxGoemonNSPAirWaitInitial(GObj *gobj)
{
    s32 id = RMX_AM(RMX_FP_S32, ftGetStruct(gobj), 8, fkind);
    s32 status = 0xED;

    if ((id == 8) || (id == 0x30))
    {
        status = 0x191;
    }
    ftMainSetStatus(gobj, status, 0.0F, 1.0F, 0x800);
    ftMainPlayAnimEventsAll(gobj);
}
