/* SRD twin of src/remix/callee/rmxRoyDSPAirWaitInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ccbe686e7777c469d1a1fcd9192eb46bde4a3ac26d74917ff29a3bb6c6013065
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): RoyDSP.air_wait_initial_ (0x80585BB0), rmxRoyDSPAirWaitInitial from src/remix/verified/bulk118_roydsp_p0.c.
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
extern void ftMainSetStatus(GObj *fighter_gobj, s32 action_id, f32 start_frame, f32 anim_speed, u32 unk);
extern void ftMainPlayAnimEventsAll(GObj *fighter_gobj);
void rmxRoyDSPAirWaitInitial(GObj *fighter_gobj)
{
    ftMainSetStatus(fighter_gobj, 0xF4, 0.0f, 1.0f, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
