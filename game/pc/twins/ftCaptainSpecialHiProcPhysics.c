/* SRD twin of src/remix/hook-parents/ftCaptainSpecialHiProcPhysics.c (written by make_twin.py).
 * source-sha256-lf: ab8139969aca299861f6a12a57eb63064bf68981085c9edc00db0bdff4c97385
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCaptainSpecialHiProcPhysics -> BSR's ftCaptainSpecialHiProcPhysics through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_FKIND_JFALCON 0x28

extern const f32 rmxJFalconDiveAirAccelMul;
extern const f32 rmxJFalconDiveAirSpeedMaxMul;

void rmxHP_ftCaptainSpecialHiProcPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    f32 speed_mul, accel_mul;
    volatile s32 kind_delta;

    fp->physics.vel_air.x = fp->status_vars.captain.specialhi.vel.x;
    fp->physics.vel_air.y = fp->status_vars.captain.specialhi.vel.y;
    fp->physics.vel_air.z = 0.0F;

    /* JFalcon.up_special_aerial_drift_1_ only selects the speed limit. */
    kind_delta = fp->fkind - RMX_FKIND_JFALCON;
    speed_mul = (kind_delta == 0) ? rmxJFalconDiveAirSpeedMaxMul : FTCAPTAIN_FALCONDIVE_AIR_SPEED_MAX_MUL;
    if (ftPhysicsCheckClampAirVelXDec(fp, attr->air_speed_max_x * speed_mul) == FALSE)
    {
        /* JFalcon.up_special_aerial_drift_2_ checks again after the clamp. */
        accel_mul = FTCAPTAIN_FALCONDIVE_AIR_ACCEL_MUL;
        kind_delta = fp->fkind - RMX_FKIND_JFALCON;
        if (kind_delta == 0)
        {
            accel_mul = rmxJFalconDiveAirAccelMul;
            speed_mul = rmxJFalconDiveAirSpeedMaxMul;
        }
        else speed_mul = FTCAPTAIN_FALCONDIVE_AIR_SPEED_MAX_MUL;

        ftPhysicsClampAirVelXStickRange(fp, FTPHYSICS_AIRDRIFT_CLAMP_RANGE_MIN,
                                      attr->air_accel * accel_mul, attr->air_speed_max_x * speed_mul);
        ftPhysicsApplyAirVelXFriction(fp, attr);
    }

    fp->status_vars.captain.specialhi.vel.x = fp->physics.vel_air.x;
    fp->status_vars.captain.specialhi.vel.y = fp->physics.vel_air.y;

    ftPhysicsApplyAirVelTransNAll(fighter_gobj);

    fp->physics.vel_air.x += fp->status_vars.captain.specialhi.vel.x;
    fp->physics.vel_air.y += fp->status_vars.captain.specialhi.vel.y;
}
