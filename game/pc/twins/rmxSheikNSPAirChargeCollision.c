/* SRD twin of src/remix/callee/rmxSheikNSPAirChargeCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c8cccd37a2a6e328d61c5607a7543e704387abed8ab26c69d87793b82da4d914
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikNSP.air_charge_collision_ (0x80565F40), rmxSheikNSPAirChargeCollision from src/remix/verified/bulk123_sheiknsp_p0.c.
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
void rmxSheikNSPAirChargeCollision(GObj *gobj)
{
    RMX_CF(0x800DE6E4, sb32 (*)(GObj *, RmxLandingProc), mpCommonProcFighterLanding)(gobj, (RmxLandingProc)RMX_VS(0x80565F68, ftRemixSheikNSPGroundChargeTransition));
}
