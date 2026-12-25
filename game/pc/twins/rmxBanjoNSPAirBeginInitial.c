/* SRD twin of src/remix/callee/rmxBanjoNSPAirBeginInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 20591ecab6b0c060e86f3173d9afd20e4419155b845fd11c98661957e650b00b
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoNSP.air_begin_initial_ (0x80577A10), rmxBanjoNSPAirBeginInitial from src/remix/verified/bulk003_banjonsp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxBanjoNSPBeginInitial from src/remix/verified/bulk003_banjonsp_p1.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxBanjoNSPBeginInitial srd_pull_rmxBanjoNSPAirBeginInitial_rmxBanjoNSPBeginInitial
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxBanjoNSPBeginInitial(GObj *gobj, s32 action);
void rmxBanjoNSPAirBeginInitial(GObj *fighter_gobj)
{
    FTStruct *fp;
    s32 action_id;

    fp = ftGetStruct(fighter_gobj);

    if (fp->fkind == 0x44) {
        action_id = 0xe4;
    } else {
        action_id = 0x19e;
    }

    rmxBanjoNSPBeginInitial(fighter_gobj, action_id);
}

// ---- pulled in: rmxBanjoNSPBeginInitial from src/remix/verified/bulk003_banjonsp_p1.c
void rmxBanjoNSPBeginInitial(GObj *gobj, s32 action)
{
    ftMainSetStatus(gobj, action, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
}
