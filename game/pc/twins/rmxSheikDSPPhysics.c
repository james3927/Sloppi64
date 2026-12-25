/* SRD twin of src/remix/callee/rmxSheikDSPPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 2ff0cba34abe9a9a78e16fc548df01a49d14f99c82e5010b5852a80c2f0af221
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikDSP.physics_ (0x805668A4), rmxSheikDSPPhysics from src/remix/verified/sheik_dsp_physics.c.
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
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
typedef union RmxBits
{
    u32 u;
    f32 f;
} RmxBits;
#define SHEIK_DSP_GRAVITY_MUL_BITS             0x3e6b851f
#define SHEIK_DSP_STICK_MIN_DEADZONE            8
#define SHEIK_DSP_HORIZONTAL_MAX                40.0F
#define SHEIK_DSP_HORIZONTAL_MIN                20.0F
void rmxSheikDSPPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    f32 gravity;
    RmxBits mul;
    f32 default_vel;
    s32 stick_x;
    s32 stick_abs;

    mul.u = SHEIK_DSP_GRAVITY_MUL_BITS;

    /* 1. Flag check for vertical gravity reduction during initial dive */
    if (fp->motion_vars.flags.flag1 == 0)
    {
        gravity = attr->gravity * mul.f;
    }
    else
    {
        gravity = attr->gravity;
    }

    ftPhysicsApplyGravityClampTVel(fp, gravity, attr->tvel_base);

    /* 2. If horizontal velocity already exceeds clamp limit, terminate physics processing early */
    if (ftPhysicsCheckClampAirVelXDecMax(fp, attr) != FALSE)
    {
        return;
    }

    stick_x = fp->input.pl.stick_range.x;
    stick_abs = (stick_x >= 0) ? stick_x : -stick_x;

    /* 3. Default forward dive velocity based on facing direction */
    default_vel = (fp->lr >= 0) ? SHEIK_DSP_HORIZONTAL_MAX : -SHEIK_DSP_HORIZONTAL_MAX;

    if (stick_abs < SHEIK_DSP_STICK_MIN_DEADZONE)
    {
        fp->physics.vel_air.x = default_vel;
        return;
    }

    /* 4. Apply stick input influence to horizontal velocity */
    fp->physics.vel_air.x += (f32)stick_x;

    /* 5. Clamp horizontal velocity according to forward facing direction */
    if (fp->lr < 0)
    {
        /* Facing left: moving in negative X direction */
        if (fp->physics.vel_air.x < -SHEIK_DSP_HORIZONTAL_MAX)
        {
            fp->physics.vel_air.x = -SHEIK_DSP_HORIZONTAL_MAX;
        }
        else if (fp->physics.vel_air.x > -SHEIK_DSP_HORIZONTAL_MIN)
        {
            fp->physics.vel_air.x = -SHEIK_DSP_HORIZONTAL_MIN;
        }
    }
    else
    {
        /* Facing right: moving in positive X direction */
        if (fp->physics.vel_air.x > SHEIK_DSP_HORIZONTAL_MAX)
        {
            fp->physics.vel_air.x = SHEIK_DSP_HORIZONTAL_MAX;
        }
        else if (fp->physics.vel_air.x < SHEIK_DSP_HORIZONTAL_MIN)
        {
            fp->physics.vel_air.x = SHEIK_DSP_HORIZONTAL_MIN;
        }
    }
}
