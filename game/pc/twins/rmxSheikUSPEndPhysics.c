/* SRD twin of src/remix/callee/rmxSheikUSPEndPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 58c83450846d3cda171dcc6c734994c5b346e3106c55311ba98451d340ef202b
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikUSP.end_physics_ (0x805657DC), rmxSheikUSPEndPhysics from src/remix/verified/sheik_usp_end_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"

void rmxSheikUSPEndPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;

    if (fp->motion_vars.flags.flag1 != 0)
    {
        ftPhysicsClampAirVelXStickRange(
            fp,
            8,
            *(f32 *)(RMX_AT(attr, 0x4C, air_accel)),
            *(f32 *)(RMX_AT(attr, 0x50, air_speed_max_x)));
    }

    ftPhysicsApplyGravityDefault(fp, attr);

    if (!ftPhysicsCheckClampAirVelXDecMax(fp, attr))
    {
        ftPhysicsApplyAirVelXFriction(fp, attr);
    }
}
