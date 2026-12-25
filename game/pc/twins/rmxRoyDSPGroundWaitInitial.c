/* SRD twin of src/remix/callee/rmxRoyDSPGroundWaitInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 5a3ee274075fd2a82a2456760593db41f6afee1bd32bffe591a0a0844185c06a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): RoyDSP.ground_wait_initial_ (0x80585B7C), rmxRoyDSPGroundWaitInitial from src/remix/verified/bs_004_roydsp_ground_wait_initial.c.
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
void rmxRoyDSPGroundWaitInitial(GObj *gobj)
{
    ftMainSetStatus(gobj, 0xF0, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
}
