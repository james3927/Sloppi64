/* SRD twin of src/remix/hook-parents/ftCommonSpecialHiCheckInterruptCommon.c (written by make_twin.py).
 * source-sha256-lf: fea60ccc9423c967da1812394af99a63b631bfb379653d9be13ed523ba5f39db
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonSpecialHiCheckInterruptCommon -> BSR's ftCommonSpecialHiCheckInterruptCommon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonSpecialHiCheckInterruptCommon (vanilla 0x80151160, ovl3, ROM 0x0CBBA0, 128 bytes).
// Checks for grounded up-special input and dispatches to the fighter's ground up-special status function.
//
// Vanilla body from ssb-decomp-re src/ft/ftcommon/ftcommonspecialhi.c, with all Remix 2.0.1 patches folded in:
//   0x80151188  SinglePlayerModes._giga_usp_prevent (0x804EE970, 120 B, j; delay nop 0x8015118C):
//               in Remix 1P mode (SinglePlayerModes.singleplayer_mode_flag == 4), prevents CPU
//               (*(u8*)(fp + 0x23) != 0) Giga Bowser (0x36), Fox (0x01), and Bowser (0x1D) from using Up-B.
//   0x801511A4/B0  inline_patches relocating dFTCommonSpecialHiStatusList to Character.ground_usp.table (0x80498810).
//   0x801511B4  VsStats.increment_special_tracker (0x804E6598, 72 B, jal; delay slot li at, 0):
//               increments VsStats.usp_tracker[fp->player] before calling Character.ground_usp.table[fp->fkind].
#include <ft/fighter.h>
#include "rmx.h"

extern u32 rmxSinglePlayerModeFlag;                      // SinglePlayerModes.singleplayer_mode_flag
RMX_GROUND_USP_DECL();  // Character.ground_usp.table
RMX_USP_TRACKER_DECL();                       // VsStats.usp_tracker

// 0x80151160
sb32 rmxHP_ftCommonSpecialHiCheckInterruptCommon(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;

    if ((fp->input.pl.button_tap & fp->input.button_mask_b) &&
        (attr->is_have_specialhi) &&
        !((rmxSinglePlayerModeFlag == 4) &&
          ((fp->fkind == 0x36) || (fp->fkind == nFTKindFox) || (fp->fkind == 0x1D)) &&
          (*(u8 *)(RMX_AS(fp, 0x23, pkind, 0)) != 0)) &&
        (fp->input.pl.stick_range.y >= FTCOMMON_SPECIALHI_STICK_RANGE_MIN))
    {
        RMX_USP_COUNT(fp->player);
        RMX_GROUND_USP(fp, fighter_gobj);

        return TRUE;
    }
    else return FALSE;
}
