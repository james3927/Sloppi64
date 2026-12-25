/* SRD twin of src/remix/callee/rmxPianoUSPPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b7a765f64d4e3fc33bc1710b056fc0575cae7d61e155367835962ef718ba1692
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PianoUSP.physics_ (0x80551A30), rmxPianoUSPPhysics from src/remix/verified/piano_usp_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftkirby/ftkirby.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ef/efmanager.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define PIANO_USP_BEGIN                         1
#define PIANO_USP_BEGIN_MOVE                    2
#define PIANO_USP_MOVE                          3
#define PIANO_USP_X_SPEED                       50.0F
#define PIANO_USP_Y_SPEED                       120.0F
#define PIANO_USP_AIR_DECEL_FACTOR              0.875F
#define PIANO_USP_MOVE_ACCEL                    0.014953613F
static void rmxPianoUSPAirControl(FTStruct *fp, FTAttributes *attr)
{
    f32 accel;

    /* Override fine acceleration during active flight movement */
    if (fp->motion_vars.flags.flag2 == PIANO_USP_MOVE)
    {
        accel = PIANO_USP_MOVE_ACCEL; /* 0.014953613F / 0x3C750000 */
    }
    else
    {
        accel = attr->air_accel;
    }

    /* Apply stick drift with minimum deadzone threshold 8 */
    ftPhysicsClampAirVelXStickRange(fp, 8, accel, attr->air_speed_max_x);
}
void rmxPianoUSPPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;

    /* 1. Apply fast-fall or standard gravity */
    if (fp->is_fastfall)
    {
        ftPhysicsApplyFastFall(fp, attr);
    }
    else
    {
        ftPhysicsApplyGravityDefault(fp, attr);
    }

    /* 2. Horizontal air control and friction */
    if (ftPhysicsCheckClampAirVelXDecMax(fp, attr) == FALSE)
    {
        if (fp->motion_vars.flags.flag2 == PIANO_USP_BEGIN)
        {
            /* Startup stall disallows stick steering */
            ftPhysicsCheckClampAirVelXDecMax(fp, attr);
        }
        else
        {
            /* Apply custom stick air control */
            rmxPianoUSPAirControl(fp, attr);
        }

        /* Apply horizontal air friction */
        ftPhysicsApplyAirVelXFriction(fp, attr);
    }

    /* 3. Phase-specific velocity adjustments */
    if (fp->motion_vars.flags.flag2 == PIANO_USP_BEGIN)
    {
        /* Dampen horizontal movement and freeze vertical descent during stall */
        fp->physics.vel_air.x *= PIANO_USP_AIR_DECEL_FACTOR; /* 0.875F / 0x3F600000 */
        fp->physics.vel_air.y = 0.0F;
    }
    else if (fp->motion_vars.flags.flag2 == PIANO_USP_BEGIN_MOVE)
    {
        /* Launch phase: compute forward stick influence */
        f32 dir = (f32)fp->lr;
        f32 stick_x = (f32)fp->input.pl.stick_range.x;
        f32 rel_stick = stick_x * dir;
        f32 add_x = 0.0F;
        f32 vel_y = PIANO_USP_Y_SPEED; /* 120.0F / 0x42F00000 */

        if (rel_stick >= 0.0F)
        {
            /* Forward stick adds horizontal velocity and reduces vertical climb */
            add_x = rel_stick * 0.5F;
            vel_y -= add_x * 0.75F;
        }

        /* Enforce launch velocity */
        fp->physics.vel_air.x = (add_x + PIANO_USP_X_SPEED) * dir; /* 50.0F / 0x42480000 */
        fp->physics.vel_air.y = vel_y;

        /* Advance moveset phase to active flight */
        fp->motion_vars.flags.flag2 = PIANO_USP_MOVE;
    }
}
