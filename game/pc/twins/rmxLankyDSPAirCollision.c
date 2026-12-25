/* SRD twin of src/remix/callee/rmxLankyDSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7114fc490cdf6de7d4a44dfcf8773e12b089ac60b493be9176ef1ea44b06b348
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyDSP.air_collision_ (0x8058A708), rmxLankyDSPAirCollision from src/remix/verified/lanky_dsp_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
extern void dRmxLankyDSPLandingInitial(GObj *fighter_gobj); RMX_XL(dRmxLankyDSPLandingInitial, ftRemixLankyDSPLandingSetStatus)
static void rmxLankyDSPAirCollisionToGround(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterGround(fp);
    dRmxLankyDSPLandingInitial(fighter_gobj);
}
void rmxLankyDSPAirCollision(GObj *fighter_gobj) /* 0x8058a708 */
{
    RMX_LANKY_CLIFF(fighter_gobj, rmxLankyDSPAirCollisionToGround);
}
