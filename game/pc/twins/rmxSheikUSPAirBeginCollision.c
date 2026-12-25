/* SRD twin of src/remix/callee/rmxSheikUSPAirBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3e20a6843cf40e9e2b1a42159907738f602dcf60e5e00c977b30e739721792df
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikUSP.air_begin_collision_ (0x8056510C), rmxSheikUSPAirBeginCollision from src/remix/verified/family188_sheik_usp_air_begin_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH38_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <PR/os.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH38_H_ */
typedef void (*RmxLandingProc)(GObj *);
void rmxSheikUSPAirBeginCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterCliff(fighter_gobj, (RmxLandingProc)RMX_VS(0x80565158, ftRemixSheikUSPGroundBeginTransition));
}
