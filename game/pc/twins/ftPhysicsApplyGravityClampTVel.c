/* SRD twin of src/remix/hook-parents/ftPhysicsApplyGravityClampTVel.c (written by make_twin.py).
 * source-sha256-lf: 0eb701991a55fa8fa4cf887e94b6b52d3745b7d6a60c5d0049ba01def20a47ea
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftPhysicsApplyGravityClampTVel -> BSR's ftPhysicsApplyGravityClampTVel through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftPhysicsApplyGravityClampTVel (vanilla 0x800D8D68, ovl2, ROM 0x054568, 56 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftphysics.c, with the one Remix 2.0.1 patch inside it folded in:
//
//   0x800D8D68  PeachFloat.handle_physics_  (src/Peach/PeachSpecial.asm:87, fragment 0x80583098)
//               `j`, replaces `mtc1 a1, f12` (kept in the delay slot) and `lwc1 f4, 0x4C(a0)` (done at _end, which
//               returns with `j 0x800D8D70`). For PEACH / NPEACH with the float timer (fp + 0xADC) running it counts
//               the timer down and either holds vel_air.y at 0 and returns early (a C button held), or sets the
//               timer to 1 (float used up) and runs the vanilla gravity.
//
// Rule 2 scan: the only j/jal in the ROM into the interior of [0x800D8D68, 0x800D8DA0) is that `j 0x800D8D70`.
// Live-in registers: none beyond the arguments (the fragment reads only a0; it writes at, t6, t7). No callees.
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_FTKIND_PEACH        0x49
#define RMX_FTKIND_NPEACH       0x5F
#define RMX_PEACH_FLOAT_TIMER   150         // PeachFloat.TIMER
#define RMX_PEACH_C_BUTTONS     0x000F      // Joypad.CU | CD | CL | CR

#define rmxPeachFloatTimer(fp)  (*(s32*)((u8*)(fp) + 0xADC))

void rmxHP_ftPhysicsApplyGravityClampTVel(FTStruct *fp, f32 gravity, f32 tvel)
{
    // PeachFloat.handle_physics_ (PeachSpecial.asm:87)
    if ((fp->fkind == RMX_FTKIND_NPEACH) || (fp->fkind == RMX_FTKIND_PEACH))
    {
        s32 timer = RMX_AM1(rmxPeachFloatTimer, s32, fp, passive_vars.mario.is_expend_tornado, 0);

        if (timer != 0)
        {
            if (timer == RMX_PEACH_FLOAT_TIMER)
            {
                RMX_AM1(rmxPeachFloatTimer, s32, fp, passive_vars.mario.is_expend_tornado, 0) = timer - 1;     // first frame of float: normal gravity
            }
            else if (timer != 1)
            {
                RMX_AM1(rmxPeachFloatTimer, s32, fp, passive_vars.mario.is_expend_tornado, 0) = timer - 1;

                if (fp->input.pl.button_hold & RMX_PEACH_C_BUTTONS)
                {
                    *(s32*)&fp->physics.vel_air.y = 0;  // asm: sw r0, 0x4C(a0)
                    return;
                }
                RMX_AM1(rmxPeachFloatTimer, s32, fp, passive_vars.mario.is_expend_tornado, 0) = 1;             // jump released: float used up
            }
        }
    }
    fp->physics.vel_air.y -= gravity;

    if (fp->physics.vel_air.y < -tvel)
    {
        fp->physics.vel_air.y = -tvel;
    }
}
