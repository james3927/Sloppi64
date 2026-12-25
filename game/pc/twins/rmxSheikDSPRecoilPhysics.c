/* SRD twin of src/remix/callee/rmxSheikDSPRecoilPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 817665da9ce456a5524f4f05927462e8f9bf0ec6b2c0eed33d0f709e76205398
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikDSP.recoil_physics_ (0x80566B5C), rmxSheikDSPRecoilPhysics from src/remix/verified/sheik_dsp_recoil_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH47_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define SHEIK_DSP_STICK_MIN_DEADZONE            8
#define SHEIK_DSP_HORIZONTAL_MAX                (40.0F)
#define SHEIK_DSP_HORIZONTAL_MIN                (20.0F)
#define SHEIK_DSP_HORIZONTAL_DEFAULT            (30.0F)
#define SHEIK_DSP_GRAVITY_MUL                   (0.23000000417232513F) /* 0x3E6B851F */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH47_H_ */
void rmxSheikDSPRecoilPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    f32 gravity;
    f32 default_vel;
    s32 stick_x;
    s32 stick_abs;

    /* Flag check for vertical gravity reduction during initial recoil */
    if (fp->motion_vars.flags.flag1 == 0)
    {
        gravity = attr->gravity * SHEIK_DSP_GRAVITY_MUL;
    }
    else
    {
        gravity = attr->gravity;
    }

    ftPhysicsApplyGravityClampTVel(fp, gravity, attr->tvel_base);
    ftPhysicsCheckClampAirVelXDecMax(fp, attr);

    stick_x = fp->input.pl.stick_range.x;
    stick_abs = (stick_x >= 0) ? stick_x : -stick_x;

    /* Default recoil velocity based on facing direction (recoils backward) */
    default_vel = (fp->lr >= 0) ? -SHEIK_DSP_HORIZONTAL_DEFAULT : SHEIK_DSP_HORIZONTAL_DEFAULT;

    if (stick_abs < SHEIK_DSP_STICK_MIN_DEADZONE)
    {
        fp->physics.vel_air.x = default_vel;
        return;
    }

    /* Apply stick input influence to horizontal velocity */
    fp->physics.vel_air.x -= (f32)stick_x;

    /* Clamp horizontal velocity according to original assembly logic */
    if (fp->lr < 0)
    {
        /* Facing left: recoil travels rightward (positive direction) */
        if (fp->physics.vel_air.x < SHEIK_DSP_HORIZONTAL_MAX)
        {
            fp->physics.vel_air.x = SHEIK_DSP_HORIZONTAL_MAX;
        }
        else if (SHEIK_DSP_HORIZONTAL_MIN < fp->physics.vel_air.x)
        {
            fp->physics.vel_air.x = SHEIK_DSP_HORIZONTAL_MIN;
        }
    }
    else
    {
        /* Facing right: recoil travels leftward (negative direction) */
        if (-SHEIK_DSP_HORIZONTAL_MAX < fp->physics.vel_air.x)
        {
            fp->physics.vel_air.x = -SHEIK_DSP_HORIZONTAL_MAX;
        }
        else if (fp->physics.vel_air.x < -SHEIK_DSP_HORIZONTAL_MIN)
        {
            fp->physics.vel_air.x = -SHEIK_DSP_HORIZONTAL_MIN;
        }
    }
}
