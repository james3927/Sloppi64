/* SRD twin of src/remix/callee/rmxPeppyDSPAirInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 2b639d6b61605190674c478cefb54c4a95dc00ee0164d597ff59d419331e1323
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): PeppyDSP.air_initial_ (0x80574C24), rmxPeppyDSPAirInitial from src/remix/verified/bulk107_peppydsp.c.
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
#ifdef PORT
#include <it/itremix/itremixflashbang.h>
#endif
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
/* The host stores a flag in the 0xADC slot and the native item pointer
 * in a per-player table. Its public getter also clears stale entries. */
#ifdef PORT
#define PEPPY_ACTIVE(fp) itRemixFlashbangGetActive(fp)
#else
#define PEPPY_ACTIVE(fp) (*(GObj **)RMX_SX(fp, 0x0ADC, passive_vars, 0))
#endif
void rmxPeppyDSPAirInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    fp->motion_vars.flags.flag0 = 0;
    *(s32 *)RMX_SX(fp, 0x0B20, status_vars, 8) = 20;
    *(s32 *)RMX_SX(fp, 0x0B28, status_vars, 16) = 0;

    status_id = 0xF1;
    if (PEPPY_ACTIVE(fp) != NULL)
    {
        status_id = 0xF5;
    }

    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, 0);

    RMX_BS(u8, fp, 0x0192, 0x80, fp->is_special_interrupt = 1);

    ftMainPlayAnimEventsAll(fighter_gobj);
}
