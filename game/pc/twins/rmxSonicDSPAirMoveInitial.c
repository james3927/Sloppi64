/* SRD twin of src/remix/callee/rmxSonicDSPAirMoveInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 78432091827a6eda77abd908e441bb498040ef37ee93803ad9147a0a9418691d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicDSP.air_move_initial_ (0x80560F0C), rmxSonicDSPAirMoveInitial from src/remix/verified/bulk137_sonicdsp.c.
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
void rmxSonicDSPAirMoveInitial(GObj *fighter_gobj)
{
    mpCommonSetFighterAir((void *)ftGetStruct(fighter_gobj));
    ftMainSetStatus(fighter_gobj, 0xFA, 0.0F, 1.0F, 0);
}
