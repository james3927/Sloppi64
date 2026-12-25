/* SRD twin of src/remix/hook-parents/ftCommonJumpAerialSetStatus.c (written by make_twin.py).
 * source-sha256-lf: af6a7e7292208cd1f9c1cb78e4d58ec5d5c6c06c5893f881d36506b1d2d438ea
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonJumpAerialSetStatus -> BSR's ftCommonJumpAerialSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonJumpAerialSetStatus (vanilla 0x8013FD74, ovl3, ROM 0x0BA7B4, 452 bytes).
// Vanilla body from ref/ssb-decomp-re ft/ftcommon/ftcommonjumpaerial.c with six Remix 2.0.1 patches folded in:
//   0x8013FDD8  YoshiShared.yoshi_dj_fix_1 (fragment 0x8053DB04): JYoshi (0x31) takes the Yoshi double-jump branch
//               (proc_physics + knockback resist) like Yoshi (6) and NYoshi (0x14). The fragment also leaves a0 = 0x31 or
//               a0 = fkind (not 6), so the later turn-tics test (vanilla: Yoshi / NYoshi) matches JYoshi as well:
//               turn_tics applies to fkind 6, 0x14 and 0x31.
//   0x8013FE00  JYoshi.joshi_armor (fragment 0x8054D488): on the Yoshi branch a JYoshi gets armor 110.0 (0x42DC0000)
//               instead of 140.0 (0x430C0000) in knockback_resist_status (+0x7E8).
//   0x8013FE08  NessShared.ness_jump1_ (fragment 0x8053C4B0): the Ness-physics branch is taken when
//               Character.ness_jump.table[fkind] != 0 (byte table, lb) or fkind == 0x19 (NNess); the vanilla fkind == 0xB
//               test is dropped (Ness is in the table).
//   0x8013FE58  Marina.jump_height_patch_ (fragment 0x8056C434): Marina (0x3F) and NMarina (0x54) use
//               Marina.jump_height_table[jumps_used] (byte) as the stick-range-Y factor instead of 80.
//   0x8013FE64  Size.adjust_jumping_height_multiplier_2 (fragment 0x80505680, jal; delay slot lbu t6,0xd(s0)):
//               s = Size.multiplier_table[port]; jump_height_mul *= 1 + m1*(s-1); jump_height_base *= 1 + m2*(s-1);
//               jumpaerial_height *= 1 + m3*(s-1) and, while Item.Pwing.pwing_jump_flag[port] != 0, *= 0.8.
//   0x8013FE80  NessShared.ness_jump2_ (fragment 0x8053C4D8): same Ness test (table[fkind] != 0 || fkind == 0x19) selects
//               the vel_x store: status_vars.common.jumpaerial.vel_x (+0xB1C) vs physics.vel_air.x.
// Live-in: none from the caller; the fragments read s0 = fp (= ftGetStruct(fighter_gobj)), t0 = attr, v0 = fkind, v1 =
// stick_range.x, all set by the parent itself (reproduced here from fp).
#include <ft/fighter.h>
#include "rmx.h"

extern s8 rmxNessJumpTable[];              // Character.ness_jump.table (byte per fkind)
extern u8 rmxMarinaJumpHeightTable[];      // Marina.jump_height_table (byte per jumps_used)
extern f32 rmxSizeMultiplier[];            // Size.multiplier_table (per port)
extern f32 rmxSizeJumpHeightMultiplier;    // Size.jumping_height_multiplier
extern f32 rmxSizeBaseJumpHeightMultiplier;    // Size.base_jumping_height_multiplier
extern f32 rmxSizeSecondJumpHeightMultiplier;  // Size.second_jumping_height_multiplier
RMX_PWING_DECL();              // Item.Pwing.pwing_jump_flag (per port)

#define RMX_FKIND_JYOSHI 0x31
#define RMX_FKIND_MARINA 0x3F
#define RMX_FKIND_NMARINA 0x54

// 0x8013FD74
void rmxHP_ftCommonJumpAerialSetStatus(GObj *fighter_gobj, s32 input_source)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    s32 status_id = ((fp->input.pl.stick_range.x * fp->lr) >= FTCOMMON_JUMPAERIAL_F_OR_B_RANGE) ? nFTCommonStatusJumpAerialF : nFTCommonStatusJumpAerialB;
    s32 stick_range_y = I_CONTROLLER_RANGE_MAX;
    s32 stick_range_x;
    f32 size_s;
    f32 height;

    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_PLAYERTAG);

    // YoshiShared.yoshi_dj_fix_1: JYoshi joins Yoshi / NYoshi
    if ((fp->fkind == nFTKindYoshi) || (fp->fkind == RMX_FKIND_JYOSHI) || (fp->fkind == nFTKindNYoshi))
    {
        fp->proc_physics = ftYoshiJumpAerialProcPhysics;
        fp->knockback_resist_status = FTYOSHI_JUMPAERIAL_KNOCKBACK_RESIST;

        // JYoshi.joshi_armor
        if (fp->fkind == RMX_FKIND_JYOSHI)
        {
            fp->knockback_resist_status = 110.0F;
        }
    }
    // NessShared.ness_jump1_
    else if ((rmxNessJumpTable[fp->fkind] != 0) || (fp->fkind == nFTKindNNess))
    {
        fp->proc_physics = ftNessJumpAerialProcPhysics;
        fp->status_vars.common.jumpaerial.drift = 0.0F;
    }
    switch (input_source) // Last minute bruh moment from HAL
    {
    case FTCOMMON_JUMPAERIAL_INPUT_TYPE_BUTTON:
        stick_range_x = fp->input.pl.stick_range.x;
        break;

    case FTCOMMON_JUMPAERIAL_INPUT_TYPE_STICK:
    default:
        stick_range_x = fp->input.pl.stick_range.x;
        break;
    }
    // Marina.jump_height_patch_
    if ((fp->fkind == RMX_FKIND_MARINA) || (fp->fkind == RMX_FKIND_NMARINA))
    {
        stick_range_y = rmxMarinaJumpHeightTable[fp->jumps_used];
    }
    // Size.adjust_jumping_height_multiplier_2
    size_s = rmxSizeMultiplier[fp->player] - 1.0F;
    height = attr->jumpaerial_height * (1.0F + (rmxSizeSecondJumpHeightMultiplier * size_s));

    if (RMX_PWING_JUMP(fp) != 0)
    {
        height *= 0.8F;
    }
    fp->physics.vel_air.y = (((stick_range_y * (attr->jump_height_mul * (1.0F + (rmxSizeJumpHeightMultiplier * size_s)))) +
                              (attr->jump_height_base * (1.0F + (rmxSizeBaseJumpHeightMultiplier * size_s)))) * height);

    // NessShared.ness_jump2_
    if ((rmxNessJumpTable[fp->fkind] != 0) || (fp->fkind == nFTKindNNess))
    {
        fp->status_vars.common.jumpaerial.vel_x = stick_range_x * attr->jumpaerial_vel_x;
    }
    else fp->physics.vel_air.x = stick_range_x * attr->jumpaerial_vel_x;

    fp->jumps_used++;

    fp->tap_stick_y = FTINPUT_STICKBUFFER_TICS_MAX;

    fp->is_special_interrupt = TRUE;

    // turn_tics: a0 left as 6 / fkind / 0x31 by yoshi_dj_fix_1, so JYoshi matches here too
    if (((fp->fkind == nFTKindYoshi) || (fp->fkind == RMX_FKIND_JYOSHI) || (fp->fkind == nFTKindNYoshi)) && ((fp->input.pl.stick_range.x * fp->lr) < FTCOMMON_JUMPAERIAL_TURN_STICK_RANGE_MIN))
    {
        fp->status_vars.common.jumpaerial.turn_tics = FTCOMMON_JUMPAERIAL_TURN_FRAMES;
    }
    else fp->status_vars.common.jumpaerial.turn_tics = 0;

    ftCommonJumpAerialUpdateModelYaw(fp);
}
