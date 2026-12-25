/* SRD twin of src/remix/hook-parents/ftCommonTurnSetStatus.c (written by make_twin.py).
 * source-sha256-lf: fdc64f4ad62f9942228240b12281b939539a71fa36d4ebbe89440641b5297833
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonTurnSetStatus -> BSR's ftCommonTurnSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonTurnSetStatus (vanilla 0x8013E908, ovl3, 124 bytes).
// Vanilla body from ref/ssb-decomp-re ft/ftcommon/ftcommonturn.c with two Remix 2.0.1 patches folded in (both `jal`):
//   0x8013E918  Tripping.tripping (fragment 0x8050FBD0, 228 bytes): the trip roll for status 0x12; a trip changes the
//               status to 0x2D. Mirrored as the static helper below (shared with Dash and TurnRun).
//   0x8013E948  Tripping.trip_turn_hitstun_retention_2 (src/Tripping.asm:138, fragment 0x8050FCF4, 56 bytes): the word
//               at +0xB18 (is_allow_turn_direction) is cleared only when tripping is off or this player's trip flag is 0.
#include <ft/fighter.h>
#include "rmx.h"

extern u32 rmxToggleTripping[];        // Toggles.entry_tripping; [1] = 0 off, 1 low, 2 high, 3 brawl
extern u8 rmxTripFlag[];               // Tripping.tripping.player_trip_flag
extern void rmxFGMPlay(s32 fgm_id);    // FGM.play_

// Tripping.tripping (fragment 0x8050FBD0), mirrored whole: it serves Turn (0x12), Dash (0x0F) and TurnRun (0x13) alike.
// Returns the status id to use (0x2D, DamageLow3, on a trip).
static s32 rmxTripping(FTStruct *fp, s32 status_id)
{
    s32 range;

    if (rmxToggleTripping[1] == 0)
    {
        return status_id;
    }
    rmxTripFlag[fp->player] = 0;

    if (status_id == 0x13)
    {
        range = 80;
    }
    else if (status_id == 0xF)
    {
        range = 96;
    }
    else
    {
        if (fp->status_id != 0xF)
        {
            return status_id;
        }
        range = 64;
    }
    if (rmxToggleTripping[1] == 3)
    {
        range >>= 4;
    }
    if (rmxToggleTripping[1] == 2)
    {
        range >>= 2;
    }
    if (syUtilsRandIntRange(range) == 2)
    {
        *(s16*)(RMX_AT(fp, 0xB1A, status_vars.common.capturekirby.lr)) = 8;
        status_id = 0x2D;
        rmxFGMPlay(0x456);
        rmxTripFlag[fp->player] = 1;
    }
    return status_id;
}

void rmxHP_ftCommonTurnSetStatus(GObj *fighter_gobj, s32 lr_dash)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    fp->motion_vars.flags.flag1 = 0;

    // Tripping.tripping
    status_id = rmxTripping(fp, 0x12);

    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);

    // Tripping.trip_turn_hitstun_retention_2
    if ((rmxToggleTripping[1] == 0) || (rmxTripFlag[fp->player] == 0))
    {
        fp->status_vars.common.turn.is_allow_turn_direction = FALSE;
    }
    fp->status_vars.common.turn.is_disable_sa_interrupts = FALSE;
    fp->status_vars.common.turn.button_mask = 0;
    fp->status_vars.common.turn.lr_dash = lr_dash;
    fp->status_vars.common.turn.attacks4_buffer = (lr_dash != 0) ? 0 : 256;
    fp->status_vars.common.turn.lr_turn = -fp->lr;
}
