/* SRD twin of src/remix/callee/rmxSonicDSPAirMovementPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6db53c504a7428a948f0fdff78d389aec4f1f9b2ca76c8852bd7507acf505718
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicDSP.air_movement_physics_ (0x80561164), rmxSonicDSPAirMovementPhysics from src/remix/verified/bs_005_sonicdsp_air_movement_physics.c.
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
#ifdef PORT
extern void SonicDSP_air_move_physics_(GObj *gobj); RMX_XL(SonicDSP_air_move_physics_, ftRemixSonicDSPAirMoveLockedPhysics)
static void rmxSonicDSPAirMovePhysicsLocked(GObj *gobj)
{
    SonicDSP_air_move_physics_(gobj);
}
#else
extern void rmxSonicDSPAirMovePhysicsLocked(GObj *gobj);
#endif
void rmxSonicDSPAirMovementPhysics(GObj *gobj)
{
    if (ftGetStruct(gobj)->motion_vars.flags.flag2 != 0)
    {
        ftPhysicsApplyAirVelDrift(gobj);
    }
    else
    {
        rmxSonicDSPAirMovePhysicsLocked(gobj);
    }
}
