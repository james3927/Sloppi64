/* SRD twin of src/remix/callee/rmxWolfUSPUsp2TransitionGround.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 13f559c2d4dc110a668220c19a13724f2f5063cb0f064632ba340aa6a3f57205
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WolfUSP.usp_2_transition_ground (0x805543EC), rmxWolfUSPUsp2TransitionGround from src/remix/verified/bs_028_wolfusp_usp_2_transition_ground.c.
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
void rmxWolfUSPUsp2TransitionGround(GObj *gobj)
{
    ftMainSetStatus(gobj, 0xE8, 0.0F, 1.0F, 3);
    ftMainPlayAnimEventsAll(gobj);
    ftFoxSpecialHiHoldInitStatusVars(gobj);
}
