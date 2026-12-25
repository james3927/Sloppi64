/* SRD twin of src/remix/callee/rmxSheikNSPAirBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 9df5d0d0acec3fb849a8d97fd407e4b505013c7252668ea5e0281ceb0d48a75b
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikNSP.air_begin_collision_ (0x80565B20), rmxSheikNSPAirBeginCollision from src/remix/verified/bulk122_sheiknsp_p1.c.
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
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
typedef void (*RmxLandingProc)(GObj *);
void rmxSheikNSPAirBeginCollision(GObj *gobj)
{
    RMX_CF(0x800DE6E4, sb32 (*)(GObj *, RmxLandingProc), mpCommonProcFighterLanding)(gobj, (RmxLandingProc)RMX_VS(0x80565BEC, ftRemixSheikNSPGroundBeginTransition));
}
