/* SRD twin of src/remix/callee/rmxSlippyNSPKirbyGroundBeginInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 87181fd0f809188ddcebabfea58fda4f9582dcf1620591a51667d9c6a02ef53d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SlippyNSP.kirby_ground_begin_initial (0x80575F84), rmxSlippyNSPKirbyGroundBeginInitial from src/remix/verified/b2_06_slippynsp_kirby_ground_begin_initial.c.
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
extern void ftFoxSpecialNInitStatusVars(GObj *fighter_gobj);
void rmxSlippyNSPKirbyGroundBeginInitial(GObj *fighter_gobj)
{
    ftMainSetStatus(fighter_gobj, 0x193, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
    ftFoxSpecialNInitStatusVars(fighter_gobj);
}
