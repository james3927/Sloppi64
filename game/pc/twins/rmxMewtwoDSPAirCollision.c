/* SRD twin of src/remix/callee/rmxMewtwoDSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 06300abb4b1d2ba1229c95113cc612eb03d5c6f7db9c484c6b9c7341b74f6ad5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MewtwoDSP.air_collision_ (0x8055AC9C), rmxMewtwoDSPAirCollision from src/remix/verified/family201_mewtwo_dsp_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH41_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <mp/mpcommon.h>
#include <it/itmain.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH41_H_ */
typedef void (*RmxLandingProc)(GObj *);
void rmxMewtwoDSPAirCollision(GObj *fighter_gobj)
{
    RMX_CF(0x800de6e4, sb32 (*)(GObj *, RmxLandingProc), mpCommonProcFighterLanding)(fighter_gobj, (RmxLandingProc)RMX_VS(0x8055acc4, ftRemixMewtwoDSPGroundTransition));
}
