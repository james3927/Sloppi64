/* SRD twin of src/remix/hook-parents/ftCommonTurnRunSetStatus.c (written by make_twin.py).
 * source-sha256-lf: c5ebf3206c3dd3aec5aece80520980ffd621c01e7725d4ae1103ddd7171c9d6f
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonTurnRunSetStatus -> BSR's ftCommonTurnRunSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonTurnRunSetStatus (vanilla 0x8013F208, ovl3, 60 bytes).
// Vanilla body from ref/ssb-decomp-re ft/ftcommon/ftcommonturnrun.c with one Remix 2.0.1 patch folded in:
//   0x8013F218  Tripping.tripping (fragment 0x8050FBD0, 228 bytes), `jal`: the trip roll for status 0x13; a trip changes
//               the status to 0x2D. Mirrored as the static helper below (shared with Dash and Turn).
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

void rmxHP_ftCommonTurnRunSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    // Tripping.tripping
    ftMainSetStatus(fighter_gobj, rmxTripping(fp, 0x13), 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);

    fp->motion_vars.flags.flag1 = 0;
    fp->motion_vars.flags.flag2 = 0;
}
