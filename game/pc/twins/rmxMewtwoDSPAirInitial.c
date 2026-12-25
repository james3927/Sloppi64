/* SRD twin of src/remix/callee/rmxMewtwoDSPAirInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 52eff309288913a664e89e03a4cd0396f26a71d8df25b4dec07255d1bfe1e276
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MewtwoDSP.air_initial_ (0x8055AC2C), rmxMewtwoDSPAirInitial from src/remix/verified/bulk094_mewtwodsp.c.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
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
void rmxMewtwoDSPAirInitial(GObj *fighter_gobj)
{
    rmxPokemonAnnouncerDisableAnnouncement();
    ftMainSetStatus(fighter_gobj, 0xE6, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
    RMX_AM(RMX_FP_S32, ftGetStruct(fighter_gobj), 0x4C, physics.vel_air.y) = 0;
}
