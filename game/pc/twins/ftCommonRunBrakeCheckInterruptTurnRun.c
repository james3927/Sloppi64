/* SRD twin of src/remix/hook-parents/ftCommonRunBrakeCheckInterruptTurnRun.c (written by make_twin.py).
 * source-sha256-lf: 2600f13ac6e4be66cc47fbfc67af519979f187568ca0a4ad5252dde3c2547ade
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonRunBrakeCheckInterruptTurnRun -> BSR's ftCommonRunBrakeCheckInterruptTurnRun through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonRunBrakeCheckInterruptTurnRun (vanilla 0x8013F0EC, ovl3, ROM 0x0B9B2C, 132 bytes; the decomp
// map lists it at 0x8013F0EC, the source comment says 0x8013F014).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftcommon/ftcommonrunbrake.c with the one Remix 2.0.1 patch inside it:
//
//   0x8013F134  Japan.momentum_slide_  (src/Japan.asm:206, fragment 0x804E7D4C)
//               `j`. Re-runs the two displaced loads (vel_ground.x, attr->run_speed). Single player guard: if the
//               battle state's first byte (game_type) is 2 or 5, or Toggles.entry_momentum_slide (0x804624F4 + 4) is
//               zero, the vanilla clamp runs (return 0x8013F13C); otherwise it is skipped (0x8013F150, J momentum
//               slide).
//
// Rule 2 scan: the only Remix `j`s into the interior of [0x8013F0EC, 0x8013F170) are the fragment's own returns.
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

extern s32 rmxToggleEntryMomentumSlide[];

sb32 rmxHP_ftCommonRunBrakeCheckInterruptTurnRun(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (ABS(fp->input.pl.stick_range.x) < FTCOMMON_RUN_STICK_RANGE_MIN)
    {
        ftCommonRunBrakeSetStatus(fighter_gobj, 0);

        // Japan.momentum_slide_ (Japan.asm:206)
        if ((*(u8*)RMX_A0(gSCManagerBattleState, game_type, 0) == 2) || (*(u8*)RMX_A0(gSCManagerBattleState, game_type, 0) == 5) || (rmxToggleEntryMomentumSlide[1] == 0))
        {
            // Momentum slide fix
            if (fp->physics.vel_ground.x > fp->attr->run_speed)
            {
                fp->physics.vel_ground.x = fp->attr->run_speed;
            }
        }
        return TRUE;
    }
    else return FALSE;
}
