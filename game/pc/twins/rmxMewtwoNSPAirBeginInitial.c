/* SRD twin of src/remix/callee/rmxMewtwoNSPAirBeginInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 1bcf13fb883d3ccd6b268722bf95c6095b3f070fdc9044922e55e0a88d6cca7a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): MewtwoNSP.air_begin_initial_ (0x805592C4), rmxMewtwoNSPAirBeginInitial from src/remix/verified/bulk225_mewtwonsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMewtwoNSPBeginInitial from src/remix/verified/bs_041_mewtwonsp_begin_initial.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMewtwoNSPBeginInitial srd_pull_rmxMewtwoNSPAirBeginInitial_rmxMewtwoNSPBeginInitial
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
void rmxMewtwoNSPBeginInitial(GObj *gobj, s32 status_id);
void rmxMewtwoNSPAirBeginInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 action_id;

    if (fp->fkind == 8)
    {
        action_id = 0x14D;
    }
    else if (fp->fkind == 0x30)
    {
        action_id = 0x14D;
    }
    else
    {
        action_id = 0xE1;
    }
    rmxMewtwoNSPBeginInitial(fighter_gobj, action_id);
}

// ---- pulled in: rmxMewtwoNSPBeginInitial from src/remix/verified/bs_041_mewtwonsp_begin_initial.c
void rmxMewtwoNSPBeginInitial(GObj *gobj, s32 status_id)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 charge;

    ftMainSetStatus(gobj, status_id, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    if ((*(s32 *)RMX_AT(fp, 8, fkind) == 8) || (*(s32 *)RMX_AT(fp, 8, fkind) == 0x30))
    {
        ftKirbyCopySamusSpecialNInitStatusVars((FTStruct *)fp);
    }
    else
    {
        ftSamusSpecialNStartInitStatusVars((FTStruct *)fp);
    }
    charge = ((*(s32 *)RMX_AT(fp, 8, fkind) == 8) || (*(s32 *)RMX_AT(fp, 8, fkind) == 0x30)) ? *(s32 *)RMX_SX(fp, 0xAE0, passive_vars, 4) : *(s32 *)RMX_SX(fp, 0xADC, passive_vars, 0);
    *(s32 *)RMX_SX(fp, 0xB18, status_vars, 0) = (charge == 7) ? 1 : 0;
}
