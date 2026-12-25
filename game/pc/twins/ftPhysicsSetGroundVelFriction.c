/* SRD twin of src/remix/hook-parents/ftPhysicsSetGroundVelFriction.c (written by make_twin.py).
 * source-sha256-lf: d77790c1a2ddb0cadb4cdf94e8172f4736784718f7cf1c1bfa8fb61cce0fa00c
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftPhysicsSetGroundVelFriction -> BSR's ftPhysicsSetGroundVelFriction through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftPhysicsSetGroundVelFriction
#include <ft/fighter.h>
#include "rmx.h"

void rmxHP_ftPhysicsSetGroundVelFriction(FTStruct *fp, f32 friction)
{
    RMX_LH(f32, rmxSizeMultiplierTable, 0x80504F54);
    f32 sizeMultiplier = rmxSizeMultiplierTable[fp->player];
    f32 dashDecelMultiplier = *(f32 *)RMX_RA(0x80504FA0);
    friction *= 1.0F + dashDecelMultiplier * (sizeMultiplier - 1.0F);

    if (fp->physics.vel_ground.x < 0.0F)
    {
        fp->physics.vel_ground.x += friction;

        if (fp->physics.vel_ground.x > 0.0F)
        {
            fp->physics.vel_ground.x = 0.0F;
        }
    }
    else
    {
        fp->physics.vel_ground.x -= friction;

        if (fp->physics.vel_ground.x < 0.0F)
        {
            fp->physics.vel_ground.x = 0.0F;
        }
    }
}
