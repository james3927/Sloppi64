/* SRD twin of src/remix/hook-parents/ftPhysicsSetGroundVelAbsStickRange.c (written by make_twin.py).
 * source-sha256-lf: 05b775990b741d53a1ac89ca647ab8c4031694ff8ee4123cd13bcb72e2aa835a
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftPhysicsSetGroundVelAbsStickRange -> BSR's ftPhysicsSetGroundVelAbsStickRange through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftPhysicsSetGroundVelAbsStickRange (vanilla 0x800D8A70, ovl2, ROM 0x054270, 108 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftphysics.c, with one Remix 2.0.1 patch folded in:
//
//   0x800D8A74  Size.adjust_player_walking_speed_ (src/Size.asm:564, fragment 0x805054C0, 96 bytes), `j`:
//               Replaces `mtc1 a1, f12; mtc1 a2, f14` (with `mtc1 a1, f12` kept in the delay slot).
//               Scales vel by `1.0F + Size.walking_speed_multiplier * (Size.multiplier_table[port] - 1.0F)`
//               and friction by `1.0F + Size.brake_force_multiplier * (Size.multiplier_table[port] - 1.0F)`.
//
// Live-ins: none (fragment uses a0 = fp, a1 = vel, a2 = friction).
#include <ft/fighter.h>
#include "rmx.h"

extern f32 rmxSizeMultiplierTable[];            // Size.multiplier_table
extern f32 rmxSizeWalkingSpeedMultiplier;       // Size.walking_speed_multiplier
extern f32 rmxSizeBrakeForceMultiplier;         // Size.brake_force_multiplier

// 0x800D8A70
void rmxHP_ftPhysicsSetGroundVelAbsStickRange(FTStruct *fp, f32 vel, f32 friction)
{
    f32 size_delta;
    f32 v;

    size_delta = rmxSizeMultiplierTable[fp->player] - 1.0F;
    vel *= (1.0F + (rmxSizeWalkingSpeedMultiplier * size_delta));
    friction *= (1.0F + (rmxSizeBrakeForceMultiplier * size_delta));

    v = ABS(fp->input.pl.stick_range.x) * vel;

    if (fp->physics.vel_ground.x < v)
    {
        fp->physics.vel_ground.x = v;
    }
    else
    {
        fp->physics.vel_ground.x -= friction;

        if (fp->physics.vel_ground.x < v)
        {
            fp->physics.vel_ground.x = v;
        }
    }
}
