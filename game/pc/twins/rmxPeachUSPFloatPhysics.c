/* SRD twin of src/remix/callee/rmxPeachUSPFloatPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 9484c595839bd2da8b7eaff41662a26edfaf590ff4178aef219681062cbfe2e0
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeachUSP.float_physics_ (0x80583A14), rmxPeachUSPFloatPhysics from src/remix/verified/peach_usp_float_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH22_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include "rmx.h"
#define PEACH_FLOAT_GRAVITY                 0.5F /* lui 0x3F00 */
#define PEACH_FLOAT_FALL_SPEED              13.0F/* lui 0x4150 */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH22_H_ */
void rmxPeachUSPFloatPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;

    ftPhysicsApplyGravityClampTVel(fp, PEACH_FLOAT_GRAVITY, PEACH_FLOAT_FALL_SPEED);

    if (ftPhysicsCheckClampAirVelXDecMax(fp, attr) == FALSE)
    {
        ftPhysicsClampAirVelXStickDefault(fp, attr);
        ftPhysicsApplyAirVelXFriction(fp, attr);
    }
}
