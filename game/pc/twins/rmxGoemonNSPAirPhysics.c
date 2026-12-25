/* SRD twin of src/remix/callee/rmxGoemonNSPAirPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e7ed61b92dbf38e7cd9c59f85f90106ee80aa9af28f6195eb22d9acbf5cda90d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.air_physics_ (0x80570A48), rmxGoemonNSPAirPhysics from src/remix/verified/goemon_nsp_air_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH3_H_
#include <ft/fighter.h>
#include "rmx.h"
#define GOEMON_NSP_AIR_SPEED                28.0F
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH3_H_ */
void rmxGoemonNSPAirPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;

    if (fp->is_fastfall)
    {
        ftPhysicsApplyFastFall(fp, attr);
    }
    else
    {
        ftPhysicsApplyGravityDefault(fp, attr);
    }

    if (ftPhysicsCheckClampAirVelXDecMax(fp, attr) == FALSE)
    {
        ftPhysicsClampAirVelXStickRange(fp, 8, attr->air_accel, GOEMON_NSP_AIR_SPEED);
        ftPhysicsApplyAirVelXFriction(fp, attr);
    }
}
