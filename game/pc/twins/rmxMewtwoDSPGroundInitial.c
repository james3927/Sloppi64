/* SRD twin of src/remix/callee/rmxMewtwoDSPGroundInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 091e7aca79f4120a0294ed41c8ad207b3f212d0223f101349eb648fab7db743b
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MewtwoDSP.ground_initial_ (0x8055ABF0), rmxMewtwoDSPGroundInitial from src/remix/verified/bulk094_mewtwodsp.c.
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifdef PORT
#include <if/ifremixannouncer.h>
static void rmxPokemonAnnouncerDisableAnnouncement(void)
{
    if (ifRemixAnnouncerIsActive())
    {
        ifRemixAnnouncerPlayCall(nIFRemixAnnouncerCallDisable);
    }
}
#else
extern void rmxPokemonAnnouncerDisableAnnouncement();
#endif
#include "rmx.h"
void rmxMewtwoDSPGroundInitial(GObj *fighter_gobj)
{
    rmxPokemonAnnouncerDisableAnnouncement();
    ftMainSetStatus(fighter_gobj, 0xE5, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
