/* SRD twin of src/remix/callee/rmxCrashDSPDiveCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 717d033883763e771c1d5638b65d473ce27e3b4af96fc90440593c9eae4b7a82
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashDSP.dive_collision_ (0x80580FD8), rmxCrashDSPDiveCollision from src/remix/verified/crash_dsp_dive_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH55_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
extern void rmxCrashDSPBeginInitialFromDive(GObj *fighter_gobj); RMX_XL(rmxCrashDSPBeginInitialFromDive, ftRemixCrashDSPBeginInitialFromDive)
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH55_H_ */
void rmxCrashDSPDiveCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->ga == nMPKineticsGround)
    {
        /* Grounded dive: check floor edges and enter fall if walking off edge */
        mpCommonSetFighterFallOnEdgeBreak(fighter_gobj);
    }
    else
    {
        /* Aerial dive: check landing on floor surfaces; transition into DSPBegin subterranean entry */
        mpCommonProcFighterLanding(fighter_gobj, rmxCrashDSPBeginInitialFromDive);
    }
}
