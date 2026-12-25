/* SRD twin of src/remix/hook-parents/ftCommonDashSetStatus.c (written by make_twin.py).
 * source-sha256-lf: e6193e0d6c32c4fe32c05defda0cce59196dea5be82d358e6e2d6ec8714f30dd
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonDashSetStatus -> BSR's ftCommonDashSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonDashSetStatus (vanilla 0x8013ED00, ovl3, ROM 0x0B9740, 100 bytes).
// Vanilla body from ref/ssb-decomp-re ft/ftcommon/ftcommondash.c with three Remix 2.0.1 patches folded in (each a
// `jal` whose delay slot is the displaced vanilla word, so the caller's registers carry on):
//   0x8013ED18  Tripping.tripping (src/Tripping.asm:19, fragment 0x8050FBD0, 228 bytes): with the tripping toggle on,
//               rolls to trip: range 96 (a Dash), divided by 16 on toggle 3 or by 4 on toggle 2; a roll of 2 sets
//               hitstun 8 at FTStruct + 0xB1A, picks status 0x2D instead of the dash, plays FGM 0x456 and sets the
//               player's trip flag. Live-in: v0 = fp (the vanilla `lw v0, 0x84(a0)`), a1 = the status id.
//   0x8013ED20  GBowser.prevent_dash (src/GBowser/GBowser.asm:543, fragment 0x805518EC, 40 bytes): a CPU Giga Bowser
//               (fighter kind 0x35, player type byte at +0x23 non-zero) gets status 0x0D (Walk3) instead.
//   0x8013ED40  Size.adjust_player_initial_dash_speed_ (src/Size.asm:600, fragment 0x80505520, 68 bytes): the dash
//               speed is multiplied by 1 + m * (s - 1), m = Size.dashing_speed_multiplier, s = the player's size.
#include <ft/fighter.h>
#include "rmx.h"

extern u32 rmxToggleTripping[];        // Toggles.entry_tripping; [1] = 0 off, 1 low, 2 high, 3 brawl
extern u8 rmxTripFlag[];               // Tripping.tripping.player_trip_flag
extern f32 rmxSizeMultiplier[];        // Size.multiplier_table (per port)
extern f32 rmxSizeDashMultiplier;      // Size.dashing_speed_multiplier
extern void rmxFGMPlay(s32 fgm_id);    // FGM.play_

#define RMX_FKIND_GBOWSER 0x35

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

void rmxHP_ftCommonDashSetStatus(GObj *fighter_gobj, u32 flag)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id = nFTCommonStatusDash;

    // Tripping.tripping
    status_id = rmxTripping(fp, status_id);

    // GBowser.prevent_dash
    if ((fp->fkind == RMX_FKIND_GBOWSER) && (*(s8*)(RMX_AS(fp, 0x23, pkind, 0)) != 0))
    {
        status_id = 0xD;
    }
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);

    // Size.adjust_player_initial_dash_speed_
    fp->physics.vel_ground.x = fp->attr->dash_speed * (1.0F + (rmxSizeDashMultiplier * (rmxSizeMultiplier[fp->player] - 1.0F)));
    fp->tap_stick_x = FTINPUT_STICKBUFFER_TICS_MAX;
    fp->motion_vars.flags.flag1 = flag;
}
