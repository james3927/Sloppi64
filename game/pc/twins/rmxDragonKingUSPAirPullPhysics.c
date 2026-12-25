/* SRD twin of pc/callee/rmxDragonKingUSPAirPullPhysics.c (DragonKingUSP.air_pull_physics_)
 * N64 entry (0x8057D5C4).
 * source-sha256-lf: b5728e37dccd91894666d361e220621584cfe980239affe42f4e45262bf78446 */
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH36_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define DRAGONKING_USP_THROW_AIR_FRICTION       1.75F
#define DRAGONKING_USP_THROW_FALL_SPEED         110.0F
#define DRAGONKING_USP_THROW_GRAVITY            0.5F
#define DRAGONKING_USP_THROW_GRAVITY_2          7.0F
#endif
static void rmxAirPullDivePhysicsCommon(GObj *fighter_gobj, f32 gravity_base, f32 gravity_fast, f32 fall_speed, f32 air_friction)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    f32 gravity;

    if (fp->motion_vars.flags.flag1 != 0)
    {
        gravity = gravity_fast;
    }
    else
    {
        gravity = gravity_base;
    }

    ftPhysicsApplyGravityClampTVel(fp, gravity, fall_speed);

    if (ftPhysicsCheckClampAirVelXDecMax(fp, attr) == FALSE)
    {
        FTAttributes custom_attr;

        ftPhysicsClampAirVelXStickDefault(fp, attr);

        custom_attr.air_friction = air_friction;
        RMX_DK_FRICTION(fp, &custom_attr);
    }
}
void rmxDragonKingUSPAirPullPhysics(GObj *fighter_gobj)
{
    rmxAirPullDivePhysicsCommon(
        fighter_gobj,
        DRAGONKING_USP_THROW_GRAVITY,
        DRAGONKING_USP_THROW_GRAVITY_2,
        DRAGONKING_USP_THROW_FALL_SPEED,
        DRAGONKING_USP_THROW_AIR_FRICTION
    );
}
