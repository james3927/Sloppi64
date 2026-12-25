/* SRD twin of src/remix/callee/rmxConkerUSPAirPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 8a39da0a32a9ed0e2aeaae162c34822e3b79aad82cb7000d0cf01e02012204db
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerUSP.air_physics_ (0x805565E0), rmxConkerUSPAirPhysics from src/remix/verified/conker_usp_air_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH23_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftanimend.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include "rmx.h"
#define CONKER_USP_GRAVITY_LIFT_MULT 0.07000160217F /* 0x3D8F5D00 */
#define CONKER_USP_AIR_ACCEL         0.04475586116F /* 0x3D3751EC */
#define CONKER_USP_AIR_SPEED_CLAMP   50.0F          /* 0x42480000 */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH23_H_ */
void rmxConkerUSPAirPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 mult;

    if (fp->motion_vars.flags.flag0 == 0)
    {
        mult = CONKER_USP_GRAVITY_LIFT_MULT; /* 0x3D8F5D00 = 0.07000160217F */
    }
    else
    {
        mult = 1.0F;
    }

    ftPhysicsApplyGravityClampTVel(fp, fp->attr->gravity * mult, fp->attr->tvel_base);
    ftPhysicsClampAirVelXStickRange(fp, 0, CONKER_USP_AIR_ACCEL, CONKER_USP_AIR_SPEED_CLAMP);
}
