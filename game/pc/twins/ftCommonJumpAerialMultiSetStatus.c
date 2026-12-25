/* SRD twin of src/remix/hook-parents/ftCommonJumpAerialMultiSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 86c17589231e1936275d768ef33fb5dd2bfb937bd8e8de3c80081d7666e22004
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonJumpAerialMultiSetStatus -> BSR's ftCommonJumpAerialMultiSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonJumpAerialMultiSetStatus (vanilla 0x8013FF38, ovl3, ROM 0x0BA978, 500 bytes).
// Initiates a multi-jump aerial jump for Kirby, Jigglypuff, and Remix clones (JKirby, JPuff, EPuff, Dedede, NDedede).
//
// Vanilla body from ssb-decomp-re src/ft/ftcommon/ftcommonjumpaerial.c, with all 3 Remix 2.0.1 patches folded in:
//   0x8013FF68  JigglypuffKirbyShared.jump_fix_1 (0x8053D0C8, 68 B, j; delay slot moved li at, 0x0A):
//               maps JPuff (0x2E) & EPuff (0x2F) to Purin jump status; JKirby (0x30), Dedede (0x40),
//               and NDedede (0x5A) to Kirby jump status.
//   0x80140014  Size.adjust_jumping_height_multiplier_kirby (0x80505724, 116 B, jal; delay slot replaced
//               li t3, -2 with lbu t3, 13(s0)): scales jump_height_mul, jump_height_base, and
//               jumpaerial_height via Size.multiplier_table[fp->player] and Size.*_jumping_height_multiplier;
//               note: because the hook clobbers t3 = fp->player << 2 before vanilla `sb t3, 0x269(s0)`,
//               Remix writes fp->tap_stick_y = fp->player << 2 instead of FTINPUT_STICKBUFFER_TICS_MAX (-2).
//   0x8014004C  JigglypuffKirbyShared.jump_fix_2 (0x8053D110, 116 B, j):
//               maps JPuff (0x2E) & EPuff (0x2F) to dFTPurinJumpAerialFVelocities; JKirby (0x30) to
//               dFTKirbyJumpAerialFVelocities; Dedede (0x40) & NDedede (0x5A) to Dedede.jump_multiplier_table.
#include <ft/fighter.h>
#include "rmx.h"

extern f32 dFTKirbyJumpAerialFVelocities[];
extern f32 dFTPurinJumpAerialFVelocities[];
extern void ftCommonJumpAerialUpdateModelYaw(FTStruct *fp);

extern f32 rmxSizeMultiplierTable[];              // Size.multiplier_table
extern f32 rmxSizeJumpingHeightMultiplier;        // Size.jumping_height_multiplier
extern f32 rmxSizeBaseJumpingHeightMultiplier;    // Size.base_jumping_height_multiplier
extern f32 rmxSizeSecondJumpingHeightMultiplier;  // Size.second_jumping_height_multiplier
extern f32 rmxDededeJumpMultiplierTable[];        // Dedede.jump_multiplier_table

// 0x8013FF38
void rmxHP_ftCommonJumpAerialMultiSetStatus(GObj *fighter_gobj, s32 input_source)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    s32 status_id;
    s32 stick_range_x;
    s32 stick_range_y = I_CONTROLLER_RANGE_MAX;

    switch (fp->fkind)
    {
    case nFTKindKirby:
    case nFTKindNKirby:
    case 0x30:
    case 0x40:
    case 0x5A:
        status_id = fp->jumps_used + nFTKirbyStatusJumpAerialF1 - 1;
        break;

    case nFTKindPurin:
    case nFTKindNPurin:
    case 0x2E:
    case 0x2F:
        status_id = fp->jumps_used + nFTPurinStatusJumpAerialF1 - 1;
        break;
    }
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_PLAYERTAG);

    switch (input_source)
    {
    case FTCOMMON_JUMPAERIAL_INPUT_TYPE_BUTTON:
        stick_range_x = fp->input.pl.stick_range.x;
        break;

    case FTCOMMON_JUMPAERIAL_INPUT_TYPE_STICK:
    default:
        stick_range_x = fp->input.pl.stick_range.x;
        break;
    }

    fp->physics.vel_air.x = stick_range_x * attr->jumpaerial_vel_x;

    if (fp->jumps_used == 1)
    {
        f32 size_delta = rmxSizeMultiplierTable[fp->player] - 1.0F;
        f32 mul_h = attr->jump_height_mul * (1.0F + (rmxSizeJumpingHeightMultiplier * size_delta));
        f32 base_h = attr->jump_height_base * (1.0F + (rmxSizeBaseJumpingHeightMultiplier * size_delta));
        f32 aerial_h = attr->jumpaerial_height * (1.0F + (rmxSizeSecondJumpingHeightMultiplier * size_delta));

        fp->tap_stick_y = fp->player << 2;
        fp->physics.vel_air.y = (((stick_range_y * mul_h) + base_h) * aerial_h);
    }
    else switch (fp->fkind)
    {
    case nFTKindKirby:
    case nFTKindNKirby:
    case 0x30:
        fp->physics.vel_air.y = dFTKirbyJumpAerialFVelocities[fp->jumps_used - 2] * (stick_range_y / F_CONTROLLER_RANGE_MAX);
        break;

    case nFTKindPurin:
    case nFTKindNPurin:
    case 0x2E:
    case 0x2F:
        fp->physics.vel_air.y = dFTPurinJumpAerialFVelocities[fp->jumps_used - 2] * (stick_range_y / F_CONTROLLER_RANGE_MAX);
        break;

    case 0x40:
    case 0x5A:
        fp->physics.vel_air.y = rmxDededeJumpMultiplierTable[fp->jumps_used] * (stick_range_y / F_CONTROLLER_RANGE_MAX);
        break;
    }
    fp->jumps_used++;

    fp->motion_vars.flags.flag1 = 0;

    fp->is_special_interrupt = TRUE;

    if ((fp->input.pl.stick_range.x * fp->lr) < FTCOMMON_JUMPAERIAL_TURN_STICK_RANGE_MIN)
    {
        fp->status_vars.common.jumpaerial.turn_tics = FTCOMMON_JUMPAERIAL_TURN_FRAMES;
    }
    else fp->status_vars.common.jumpaerial.turn_tics = 0;

    ftCommonJumpAerialUpdateModelYaw(fp);
}
