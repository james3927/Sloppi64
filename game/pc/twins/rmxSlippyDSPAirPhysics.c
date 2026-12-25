/* SRD twin of src/remix/callee/rmxSlippyDSPAirPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 68ba706716f365411fd149413b44a0e562ba7039aaaaa23e4274da23c879c04c
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SlippyDSP.air_physics_ (0x80576324), rmxSlippyDSPAirPhysics from src/remix/verified/special_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_SLIPPY_DSP_GRAVITY 2.5F
static void rmxFoxDSPAirPhysics(GObj *fighter_gobj, f32 gravity)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    s32 *timer = &fp->status_vars.fox.speciallw.gravity_delay;

    if (*timer != 0)
    {
        *timer = *timer - 1;
    }
    else ftPhysicsApplyGravityClampTVel(fp, gravity, attr->tvel_base);

    if (ftPhysicsCheckClampAirVelXDecMax(fp, attr) == FALSE)
    {
        ftPhysicsApplyAirVelXFriction(fp, attr);
    }
}
void rmxSlippyDSPAirPhysics(GObj *fighter_gobj) /* 0x80576324 */
{
    rmxFoxDSPAirPhysics(fighter_gobj, RMX_SLIPPY_DSP_GRAVITY);
}
