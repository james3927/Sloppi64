/* SRD twin of src/remix/callee/rmxPeppyNSPAirBeginInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 38fa8bab031301530c24fda8d3510f5f67380454d480d18805deb4d999b80b90
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): PeppyNSP.air_begin_initial_ (0x80573C70), rmxPeppyNSPAirBeginInitial from src/remix/verified/bulk108_peppynsp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxPeppyNSPBeginInitial from src/remix/verified/bulk108_peppynsp_p1.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeppyNSPBeginInitial srd_pull_rmxPeppyNSPAirBeginInitial_rmxPeppyNSPBeginInitial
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
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxPeppyNSPBeginInitial(GObj *fighter_gobj, s32 action_id);
void rmxPeppyNSPAirBeginInitial(GObj *arg0)
{
    uintptr_t temp_v0;

    temp_v0 = (uintptr_t)ftGetStruct(arg0);
    temp_v0 = ((FTStruct *)temp_v0)->fkind;
    if (temp_v0 == 8) {
        temp_v0 = 0x198;
    } else if (temp_v0 == 0x30) {
        temp_v0 = 0x198;
    } else {
        temp_v0 = 0xEE;
    }
    rmxPeppyNSPBeginInitial(arg0, temp_v0);
}

// ---- pulled in: rmxPeppyNSPBeginInitial from src/remix/verified/bulk108_peppynsp_p1.c
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
void rmxPeppyNSPBeginInitial(GObj *fighter_gobj, s32 action_id)
{
    FTStruct *fp;
    s32 character_id;
    s32 charge_level;

    fp = ftGetStruct(fighter_gobj);
    ftMainSetStatus(fighter_gobj, action_id, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);

    character_id = fp->fkind;
    if (character_id == 8 || character_id == 0x30)
    {
        ftKirbyCopySamusSpecialNInitStatusVars(fp);
    }
    else
    {
        ftSamusSpecialNStartInitStatusVars(fp);
    }

    charge_level = RMX_AM(RMX_FP_S32, fp, 0xAE0, passive_vars.samus.charge_recoil);
    if (charge_level != 5)
    {
        RMX_AM(RMX_FP_S32, fp, 0xB18, status_vars.samus.specialn.is_release) = 0;
    }
    else
    {
        RMX_AM(RMX_FP_S32, fp, 0xAE0, passive_vars.samus.charge_recoil) = 5;
        RMX_AM(RMX_FP_S32, fp, 0xB18, status_vars.samus.specialn.is_release) = 1;
    }
}
