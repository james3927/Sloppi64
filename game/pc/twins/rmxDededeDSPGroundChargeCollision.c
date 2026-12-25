/* SRD twin of src/remix/callee/rmxDededeDSPGroundChargeCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 337b221881f5b8b8881754772d488b2b63da8dd7ef78778c1e16e9f542838672
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeDSP.ground_charge_collision_ (0x8056E0C4), rmxDededeDSPGroundChargeCollision from src/remix/verified/bs_026_dedededsp_ground_charge_collision.c.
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
extern void rmxDededeDSPAirChargeTransition(GObj *fighter_gobj); RMX_XL(rmxDededeDSPAirChargeTransition, ftRemixDededeDSPAirChargeTransition)
void rmxDededeDSPGroundChargeCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxDededeDSPAirChargeTransition);
}
