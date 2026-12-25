/* SRD twin of src/remix/callee/rmxWarioUSPPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 79a4f207fabebb5549cc0e1878d6e78457e7285002ee84a23f41e7ba9628f0f5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WarioUSP.physics_ (0x8054550C), rmxWarioUSPPhysics from src/remix/verified/wario_usp_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxWarioUSPAirControl srd_pull_rmxWarioUSPPhysics_rmxWarioUSPAirControl
#endif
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
#define WARIO_USP_PHASE_BEGIN                   1
#define WARIO_USP_PHASE_BEGIN_MOVE              2
#define WARIO_USP_PHASE_MOVE                    3
#define WARIO_USP_PHASE_END_MOVE                4
#define WARIO_USP_SLOW_X_MUL                    (0.875F) /* 0x3F600000 */
#define WARIO_USP_Y_SPEED                       (64.0F)  /* 0x42800000 */
#define WARIO_USP_STICK_X_MUL                   (0.5F)   /* 0x3F000000 */
#define WARIO_USP_STICK_Y_REDUCE_MUL            (0.21875F) /* 0x3E600000 */
#define WARIO_USP_ACCEL_MOVE                    (0.0234375F) /* 0x3CC00000 */
#define WARIO_USP_ACCEL_END_MOVE                (0.0078125F) /* 0x3C000000 */
void rmxWarioUSPAirControl(FTStruct *fp, FTAttributes *attr);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH47_H_ */
void rmxWarioUSPAirControl(FTStruct *fp, FTAttributes *attr)
{
    f32 air_accel = *(f32 *)(RMX_AT(attr, 0x4C, air_accel));
    s32 phase = fp->motion_vars.flags.flag2;

    if (phase == WARIO_USP_PHASE_MOVE)
    {
        air_accel = WARIO_USP_ACCEL_MOVE;
    }
    else if (phase == WARIO_USP_PHASE_END_MOVE)
    {
        air_accel = WARIO_USP_ACCEL_END_MOVE;
    }

    ftPhysicsClampAirVelXStickRange(fp, 8, air_accel, *(f32 *)(RMX_AT(attr, 0x50, air_speed_max_x)));
}
void rmxWarioUSPPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    s32 phase;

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
        phase = fp->motion_vars.flags.flag2;

        if (phase == WARIO_USP_PHASE_BEGIN)
        {
            ftPhysicsCheckClampAirVelXDecMax(fp, attr);
        }
        else
        {
            rmxWarioUSPAirControl(fp, attr);
        }

        ftPhysicsApplyAirVelXFriction(fp, attr);
    }

    phase = fp->motion_vars.flags.flag2;

    if (phase == WARIO_USP_PHASE_BEGIN)
    {
        fp->physics.vel_air.x *= WARIO_USP_SLOW_X_MUL;
        fp->physics.vel_air.y = 0.0F;
    }
    else if (phase == WARIO_USP_PHASE_BEGIN_MOVE)
    {
        f32 vel_y = WARIO_USP_Y_SPEED;
        f32 stick_x_rel = (f32)fp->input.pl.stick_range.x * (f32)fp->lr;

        if (stick_x_rel >= 0.0F)
        {
            f32 vel_x = stick_x_rel * WARIO_USP_STICK_X_MUL;

            vel_y -= vel_x * WARIO_USP_STICK_Y_REDUCE_MUL;
            fp->physics.vel_air.x = vel_x * (f32)fp->lr;
        }
        else
        {
            fp->physics.vel_air.x = 0.0F;
        }

        fp->physics.vel_air.y = vel_y;
        fp->motion_vars.flags.flag2 = WARIO_USP_PHASE_MOVE;

        fp->jumps_used = attr->jumps_max;
    }
    else if (phase == WARIO_USP_PHASE_MOVE)
    {
        fp->physics.vel_air.y += attr->gravity;
    }
    else if (phase == WARIO_USP_PHASE_END_MOVE)
    {
        fp->physics.vel_air.x *= WARIO_USP_SLOW_X_MUL;
        fp->physics.vel_air.y = 0.0F;
    }
}
