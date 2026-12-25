/* SRD twin of src/remix/callee/rmxPeachUSPPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f9d0df99f29424eb799eb25a04a6741ab2e8e57e84bb8ee6d83f32a1a8b71030
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): PeachUSP.physics_ (0x80583860), rmxPeachUSPPhysics from src/remix/verified/peach_usp_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH17_H_
#include <ft/fighter.h>
#include <ft/ftcommon.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include "rmx.h"
#define PEACH_ACTION_USPG                  227  /* 0x00E3: Up Special Ground Startup */
#define PEACH_USP_PHASE_BEGIN              1    /* Initial rise setup */
#define PEACH_USP_PHASE_BEGIN_MOVE         2    /* Apply initial vertical & horizontal thrust */
#define PEACH_USP_PHASE_MOVE               3    /* Active upward trajectory with steering */
#define PEACH_USP_PHASE_END_MOVE           4    /* Upward thrust deceleration */
#define PEACH_USP_AIR_Y_SPEED              82.0F /* lui 0x42A4 */
#define PEACH_USP_GROUND_Y_SPEED           84.0F /* lui 0x42A8 */
#define PEACH_USP_X_SPEED                  18.0F /* lui 0x4190 */
#define PEACH_USP_AIR_ACCELERATION         0.010009765625F /* lui 0x3C24 (exact; 0.01F would be 0x3C23D70A) */
#define PEACH_USP_AIR_SPEED                24.0F /* lui 0x41C0 */
#define PEACH_USP_DECEL_FACTOR             0.875F/* lui 0x3F60 */
void rmxPeachUSPAirControl(FTStruct *fp, FTAttributes *attr);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH17_H_ */
typedef void (*RMXPeachAirControlFn)(FTStruct *fp, FTAttributes *attr);
void rmxPeachUSPAirControl(FTStruct *fp, FTAttributes *attr)
{
    /* asm: 0x28 frame, saves a1 at sp+0x1c and caller's t0/t1 at sp+0x20/0x24,
     * performs a dead load of sp+0x1c before jal 0x800D8FC8, and reloads t0/t1 after */
    volatile s32 pad_t1;
    volatile s32 pad_t0;
    FTAttributes * volatile attr_sp;
    volatile s32 pad_18;

    pad_t1 = PEACH_USP_PHASE_MOVE;
    pad_t0 = PEACH_USP_PHASE_MOVE;
    attr_sp = attr;
    (void)pad_18;
    (void)attr_sp;

    ftPhysicsClampAirVelXStickRange(fp, 8, PEACH_USP_AIR_ACCELERATION, PEACH_USP_AIR_SPEED);

    (void)pad_t0;
    (void)pad_t1;
}
void rmxPeachUSPPhysics(GObj *fighter_gobj)
{
    FTStruct *fp;
    FTAttributes *attr;

    fp = ftGetStruct(fighter_gobj);

    if (fp->ga == nMPKineticsGround)
    {
        ftPhysicsApplyGroundVelFriction(fighter_gobj);
        return;
    }

    /* Aerial kinetics (_aerial: OS.copy_segment(0x548F0, 0x40) reloads s0 = 0x84(a0)
     * and s1 = 0x9C8(s0) before checking fastfall and calling DecMax). */
    fp = *(FTStruct * volatile *)RMX_AT(fighter_gobj, 0x0084, user_data.p);
    attr = *(FTAttributes * volatile *)RMX_AT(fp, 0x09C8, attr);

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
        /* _apply_air_physics: unconditionally initializes t8 = 0x800D8FA8,
         * overwrites with air_control_ when flag2 == MOVE, then jalr t8. */
        RMXPeachAirControlFn volatile air_fn;
        RMXPeachAirControlFn fn;

        air_fn = RMX_AIR_CLAMP(RMXPeachAirControlFn);

        if (*(volatile s32 *)RMX_AT(fp, 0x0184, motion_vars.flags.flag2) == PEACH_USP_PHASE_MOVE)
        {
            air_fn = rmxPeachUSPAirControl;
        }

        fn = air_fn;
        fn(fp, attr);
        ftPhysicsApplyAirVelXFriction(fp, attr);
    }

    /* Phase 1: Initial rise slowdown (_check_begin: loads flag2 and delay-slot status_id) */
    {
        s32 phase = *(volatile s32 *)RMX_AT(fp, 0x0184, motion_vars.flags.flag2);
        s32 status_id = *(volatile s32 *)RMX_AT(fp, 0x0024, status_id);

        if (phase == PEACH_USP_PHASE_BEGIN)
        {
            if (status_id != PEACH_ACTION_USPG)
            {
                fp->physics.vel_air.x *= PEACH_USP_DECEL_FACTOR;
                fp->physics.vel_air.y = 0.0F;
            }
        }
    }

    /* Phase 2: Launch jump thrust (_check_begin_move / _apply_velocity) */
    if (*(volatile s32 *)RMX_AT(fp, 0x0184, motion_vars.flags.flag2) == PEACH_USP_PHASE_BEGIN_MOVE)
    {
        f32 y_speed;
        f32 x_vel;
        FTAttributes *attr_reload;

        if (fp->status_id == PEACH_ACTION_USPG)
        {
            y_speed = PEACH_USP_GROUND_Y_SPEED;
        }
        else
        {
            y_speed = PEACH_USP_AIR_Y_SPEED;
        }

        x_vel = (f32)fp->lr * PEACH_USP_X_SPEED;
        fp->motion_vars.flags.flag2 = PEACH_USP_PHASE_MOVE;
        attr_reload = *(FTAttributes * volatile *)RMX_AT(fp, 0x09C8, attr);
        fp->jumps_used = attr_reload->jumps_max;
        fp->physics.vel_air.x = x_vel;
        fp->physics.vel_air.y = y_speed;
    }

    /* Phase 4: Apex slowdown (_check_end_move: loads flag2 and delay-slot vel_air.x) */
    {
        s32 phase = *(volatile s32 *)RMX_AT(fp, 0x0184, motion_vars.flags.flag2);
        f32 vel_x = *(volatile f32 *)RMX_AT(fp, 0x0048, physics.vel_air.x);

        if (phase == PEACH_USP_PHASE_END_MOVE)
        {
            fp->physics.vel_air.x = vel_x * PEACH_USP_DECEL_FACTOR;
        }
    }
}
