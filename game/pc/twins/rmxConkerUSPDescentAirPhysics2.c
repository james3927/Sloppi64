/* SRD twin of src/remix/callee/rmxConkerUSPDescentAirPhysics2.c (callee twin, written by make_callee.py).
 * source-sha256-lf: fabf20e35921b10d3bcb297924616d13330c73040487dfd5e7bb2c67aaa4eef1
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerUSP.descent_air_physics_2 (0x805566BC), rmxConkerUSPDescentAirPhysics2 from src/remix/verified/conker_usp_descent_air_physics_2.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH48_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define CONKER_USP_DESCENT_AIR_GRAVITY_MULT     0.25F         /* 0x3E800000: upward lift gravity reduction factor */
#define CONKER_USP_DESCENT_AIR_ACCEL            0.0399999991F /* 0x3D23D70A: horizontal air steering acceleration */
#define CONKER_USP_DESCENT_AIR_MAX_SPEED        32.0F         /* 0x42000000: horizontal air speed maximum cap */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH48_H_ */
void rmxConkerUSPDescentAirPhysics2(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;

    /* Apply softened vertical gravity clamped to terminal velocity */
    ftPhysicsApplyGravityClampTVel(
        fp,
        attr->gravity * CONKER_USP_DESCENT_AIR_GRAVITY_MULT,
        attr->tvel_base);

    /* Apply horizontal stick steering with custom acceleration and velocity cap */
    ftPhysicsClampAirVelXStickRange(
        fp,
        0,
        CONKER_USP_DESCENT_AIR_ACCEL,
        CONKER_USP_DESCENT_AIR_MAX_SPEED);
}
