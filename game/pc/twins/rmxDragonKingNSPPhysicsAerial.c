/* SRD twin of src/remix/callee/rmxDragonKingNSPPhysicsAerial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7fb0ecfb6f32768dcd5aa4990721afbc27520657e3a613df2be0266150e2d718
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DragonKingNSP.physics_aerial_ (0x8057DB24), rmxDragonKingNSPPhysicsAerial from src/remix/verified/dragonking_nsp_air_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH36_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH36_H_ */
void rmxDragonKingNSPPhysicsAerial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag1 == 0)
    {
        ftPhysicsApplyAirVelDrift(fighter_gobj);
    }
    else
    {
        ftPhysicsApplyAirVelFriction(fighter_gobj);
        fp->physics.vel_air.x = 0.0F;
        fp->physics.vel_air.y = 0.0F;
    }
}
