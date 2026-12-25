/* SRD twin of src/remix/hook-parents/ftCommonJumpSetStatus.c (written by make_twin.py).
 * source-sha256-lf: fae4f857ce6993ddea0a9467da3c04237ec9b875af71c6431508f5eedecaf50c
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonJumpSetStatus -> BSR's ftCommonJumpSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonJumpSetStatus (vanilla 0x8013F880, ovl3, ROM 0x0BA2C0, 288 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftcommon/ftcommonjump.c, with one Remix 2.0.1 patch folded in:
//
//   0x8013F94C  Size.adjust_jumping_height_multiplier_1 (src/Size.asm:708, fragment 0x80505624, 92 bytes), `jal`:
//               Replaces `lwc1 f16, 0x3C(v0); lwc1 f4, 0x40(v0)` (with `lwc1 f16, 0x3C(v0)` in the delay slot).
//               Scales attr->jump_height_mul by `1.0F + Size.jumping_height_multiplier * (Size.multiplier_table[port] - 1.0F)`
//               and attr->jump_height_base by `1.0F + Size.base_jumping_height_multiplier * (Size.multiplier_table[port] - 1.0F)`.
//
// Live-ins: none (fragment uses s0 = fp, v0 = attr, set by parent).
#include <ft/fighter.h>
#include "rmx.h"

extern void ftCommonJumpGetJumpForceButton(s32 stick_range_x, s32 *jump_vel_x, s32 *jump_vel_y, sb32 is_shorthop);

extern f32 rmxSizeMultiplierTable[];                // Size.multiplier_table
extern f32 rmxSizeJumpingHeightMultiplier;          // Size.jumping_height_multiplier
extern f32 rmxSizeBaseJumpingHeightMultiplier;      // Size.base_jumping_height_multiplier

// 0x8013F880
void rmxHP_ftCommonJumpSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    s32 status_id;
    s32 vel_x, vel_y;
    f32 size_delta;
    f32 jump_mul;
    f32 jump_base;

    mpCommonSetFighterAir(fp);

    status_id = ((fp->input.pl.stick_range.x * fp->lr) > FTCOMMON_KNEEBEND_JUMP_F_OR_B_RANGE) ? nFTCommonStatusJumpF : nFTCommonStatusJumpB;

    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);

    switch (fp->status_vars.common.kneebend.input_source)
    {
    case FTCOMMON_KNEEBEND_INPUT_TYPE_BUTTON:
        ftCommonJumpGetJumpForceButton(fp->input.pl.stick_range.x, &vel_x, &vel_y, fp->status_vars.common.kneebend.is_shorthop);
        break;

    case FTCOMMON_KNEEBEND_INPUT_TYPE_STICK:
    default:
        vel_x = fp->input.pl.stick_range.x;
        vel_y = fp->status_vars.common.kneebend.jump_force;

        if (vel_y < FTCOMMON_KNEEBEND_STICK_RANGE_MIN)
        {
            vel_y = FTCOMMON_KNEEBEND_STICK_RANGE_MIN;
        }
        break;
    }
    size_delta = rmxSizeMultiplierTable[fp->player] - 1.0F;
    jump_mul = attr->jump_height_mul * (1.0F + (rmxSizeJumpingHeightMultiplier * size_delta));
    jump_base = attr->jump_height_base * (1.0F + (rmxSizeBaseJumpingHeightMultiplier * size_delta));

    fp->physics.vel_air.y = (vel_y * jump_mul) + jump_base;
    fp->physics.vel_air.x = vel_x * attr->jump_vel_x;

    fp->tap_stick_y = FTINPUT_STICKBUFFER_TICS_MAX;

    fp->is_special_interrupt = TRUE;
}
