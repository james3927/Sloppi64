/* SRD twin of src/remix/hook-parents/ftCommonJumpAerialCheckInterruptCommon.c (written by make_twin.py).
 * source-sha256-lf: aa8b4d895ef8cf42e579dc84ea8fad8a43e1a5cce596361459a86ea62848c051
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonJumpAerialCheckInterruptCommon -> BSR's ftCommonJumpAerialCheckInterruptCommon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonJumpAerialCheckInterruptCommon (vanilla 0x8014019C, ovl3, ROM 0x0BABDC, 420 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftcommon/ftcommonjumpaerial.c (the mid-air jump check), with the eight
// Remix 2.0.1 patches inside it folded in (sites from the ROM diff, base vs Remix: exactly these eight words pairs):
//
//   0x801401AC  AirDodge.airdodge_check                 (AirDodge.asm:110)  j; Z-press air dodge / air dash before the hammer check
//   0x801401E0  JigglypuffKirbyShared.jump_fix_3        (jigglypuffkirbyshared.asm:91)  j; multi-jump group adds DEDEDE, JPUFF, EPUFF, JKIRBY, NDEDEDE
//   0x80140220  FootStool.kirby_jump_aerial_1_check     (FootStool.asm:545) jal; footstool before the first multi jump
//   0x80140238  JigglypuffKirbyShared.jump_fix_5        (jigglypuffkirbyshared.asm:151) j; Kirby arm + DEDEDE, JKIRBY, NDEDEDE; Puff arm + JPUFF, EPUFF
//   0x8014028C  FootStool.kirby_jump_aerial_2_check     (FootStool.asm:574) jal; footstool before a later Kirby-arm jump
//   0x801402D0  FootStool.puff_jump_aerial_2_check      (FootStool.asm:603) jal; footstool before a later Puff-arm jump
//   0x80140308  FootStool.aerial_jump_check             (FootStool.asm:33)  jal; footstool before the ordinary double jump (even with no jumps left)
//   0x80140310  Marina.jump_timing_patch_               (Marina.asm:833)    j; Marina/NMarina cannot chain double jumps until flag1 is set
//
// Live-in registers: none from the caller. Every register a fragment reads is set inside the parent:
//   airdodge_check     a0 = fighter_gobj (argument, untouched), a2 = fp (0x801401A4)
//   jump_fix_3 / _5    v1 = fp->fkind, at = the kind just compared (0xA)
//   *_jump_aerial_*    a0 = fp (left by ftCommonKneeBendGetInputTypeCommon / ftCommonJumpAerialMultiGetJumpInputType,
//                      which never write a0, nor do their Remix fragments 0x80527280 and 0x80443494), a1 = input type
//   aerial_jump_check  a0 = fp (same), a1 = input type, at = (jumps_used < jumps_max)
//   jump_timing_patch_ a2 = fp (reloaded at 0x801402EC), a0 = fighter_gobj (its delay slot), a1 = input type
// So the call sites (ft*ProcInterrupt in ovl3, PeachFloat.check_float_, SonicUSP.interrupt_, LankyDSP x2) do not matter.
//
// AirDodge.initial_ (airdodge_check's private helper, 0x805124F8, only called from there) is folded too, because the
// parent returns whatever initial_ leaves in v0: fp->status_id when the port's air-dash flag is set (initial_ does
// nothing and keeps the v0 the fragment loaded), else the v0 of air_dash_initial_ / air_dodge_initial_. Callers such
// as ftCommonDamageFallProcInterrupt test that value.
#include <ft/fighter.h>
#include "rmx.h"

// Remix routines and data (bound by the manifest's data_syms)
extern sb32 rmxFootStoolCheck(GObj *fighter_gobj, s32 input_source); // FootStool.foot_stool_check_ (C ABI: keeps s1, a0-a2)
extern s32 rmxAirDodgeAirDodgeInitial(GObj *fighter_gobj);           // AirDodge.air_dodge_initial_
extern s32 rmxAirDodgeAirDashInitial(GObj *fighter_gobj);            // AirDodge.air_dash_initial_
extern s8 RMX_XN(rmxAirDodgeAirDashPortArray)[];                             // AirDodge.air_dash_player_port_array (per port)
extern u32 rmxToggleEntryAirDodge[];                                 // Toggles.entry_air_dodge; [1] = current value
extern u32 rmxToggleEntrySingleButtonMode[];                         // Toggles.entry_single_button_mode; [1] = current value

#define RMX_FTKIND_BOSS     0x0C    // Master Hand
#define RMX_FTKIND_JPUFF    0x2E
#define RMX_FTKIND_EPUFF    0x2F
#define RMX_FTKIND_JKIRBY   0x30
#define RMX_FTKIND_MARINA   0x3F
#define RMX_FTKIND_DEDEDE   0x40
#define RMX_FTKIND_NMARINA  0x54
#define RMX_FTKIND_NDEDEDE  0x5A

#define RMX_STATUS_JUMPAERIALF  0x18
#define RMX_STATUS_JUMPAERIALB  0x19
#define RMX_STATUS_FALLSPECIAL  0x3A

#define RMX_AIRDODGE_TYPE_AIR_DASH 3

// AirDodge.initial_ (AirDodge.asm:167)
static s32 rmxHPJumpAerialAirDodgeInitial(GObj *fighter_gobj, s32 status_id)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (rmxAirDodgeAirDashPortArray[fp->player] != 0)  // lbu 0xD(fp); lb array[port]: can't air dash again
    {
        return status_id;                              // v0 is still the status the fragment loaded
    }
    if (rmxToggleEntryAirDodge[1] == RMX_AIRDODGE_TYPE_AIR_DASH)
    {
        return rmxAirDodgeAirDashInitial(fighter_gobj);
    }
    return rmxAirDodgeAirDodgeInitial(fighter_gobj);
}

// FootStool.kirby_jump_aerial_1_check / kirby_jump_aerial_2_check / puff_jump_aerial_2_check (all three identical):
// footstool first; only if it did not fire, the original jal ftCommonJumpAerialMultiSetStatus. The parent returns TRUE either way.
static void rmxHPJumpAerialMultiFootStool(GObj *fighter_gobj, FTStruct *fp, s32 input_source)
{
    if (rmxFootStoolCheck(fp->fighter_gobj, input_source) == FALSE)
    {
        ftCommonJumpAerialMultiSetStatus(fighter_gobj, input_source);
    }
}

// Kirby-arm kinds (jump_fix_5 _kirby_jump_5 adds DEDEDE, JKIRBY, NDEDEDE)
#define RMX_IS_KIRBY_ARM(k) (((k) == nFTKindKirby) || ((k) == nFTKindNKirby) || ((k) == RMX_FTKIND_DEDEDE) || ((k) == RMX_FTKIND_JKIRBY) || ((k) == RMX_FTKIND_NDEDEDE))
// Puff-arm kinds (jump_fix_5 _puff_jump_5 adds JPUFF, EPUFF)
#define RMX_IS_PURIN_ARM(k) (((k) == nFTKindPurin) || ((k) == nFTKindNPurin) || ((k) == RMX_FTKIND_JPUFF) || ((k) == RMX_FTKIND_EPUFF))

// 0x8014019C
sb32 rmxHP_ftCommonJumpAerialCheckInterruptCommon(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 input_source;
    s32 fkind;
    sb32 can_jump;

    // AirDodge.airdodge_check (0x801401AC, replaces `jal ftHammerCheckHoldHammer`)
    if ((fp->input.pl.button_tap & (fp->input.button_mask_z | R_TRIG)) &&
        (rmxToggleEntryAirDodge[1] != 0) &&
        (rmxToggleEntrySingleButtonMode[1] == 0) &&
        (fp->fkind != RMX_FTKIND_BOSS) &&
        (fp->status_id != RMX_STATUS_FALLSPECIAL) &&
        !(RMX_JUMP_TAP_LOW(fp) & R_TRIG))  // lb 0x1BF: R itself pressed -> normal path
    {
        // jal initial_; j 0x80140328 (skips the hammer check, returns initial_'s v0)
        return rmxHPJumpAerialAirDodgeInitial(fighter_gobj, fp->status_id);
    }
    if (ftHammerCheckHoldHammer(fighter_gobj) != FALSE)
    {
        return FALSE;
    }
    fkind = fp->fkind;

    // JigglypuffKirbyShared.jump_fix_3 (0x801401E0): DEDEDE, JPUFF, EPUFF, JKIRBY, NDEDEDE join the multi-jump group
    if (RMX_IS_KIRBY_ARM(fkind) || RMX_IS_PURIN_ARM(fkind))
    {
        if (fp->jumps_used < fp->attr->jumps_max)
        {
            if (fp->jumps_used == 1)
            {
                input_source = ftCommonKneeBendGetInputTypeCommon(fp);

                if (input_source != FTCOMMON_JUMPAERIAL_INPUT_TYPE_NONE)
                {
                    // FootStool.kirby_jump_aerial_1_check (0x80140220)
                    rmxHPJumpAerialMultiFootStool(fighter_gobj, fp, input_source);

                    return TRUE;
                }
            }
            // JigglypuffKirbyShared.jump_fix_5 (0x80140238): arms by kind
            else if (RMX_IS_KIRBY_ARM(fkind))
            {
                if ((fp->status_id < nFTKirbyStatusJumpAerialF1) || (fp->status_id > nFTKirbyStatusJumpAerialF5) || (fp->motion_vars.flags.flag1 != 0))
                {
                    input_source = ftCommonJumpAerialMultiGetJumpInputType(fp);

                    if (input_source != FTCOMMON_JUMPAERIAL_INPUT_TYPE_NONE)
                    {
                        // FootStool.kirby_jump_aerial_2_check (0x8014028C)
                        rmxHPJumpAerialMultiFootStool(fighter_gobj, fp, input_source);

                        return TRUE;
                    }
                }
            }
            else if (RMX_IS_PURIN_ARM(fkind))
            {
                if ((fp->status_id < nFTPurinStatusJumpAerialF1) || (fp->status_id > nFTPurinStatusJumpAerialF5) || (fp->motion_vars.flags.flag1 != 0))
                {
                    input_source = ftCommonJumpAerialMultiGetJumpInputType(fp);

                    if (input_source != FTCOMMON_JUMPAERIAL_INPUT_TYPE_NONE)
                    {
                        // FootStool.puff_jump_aerial_2_check (0x801402D0)
                        rmxHPJumpAerialMultiFootStool(fighter_gobj, fp, input_source);

                        return TRUE;
                    }
                }
            }
        }
    }
    else
    {
        input_source = ftCommonKneeBendGetInputTypeCommon(fp);

        if (input_source != FTCOMMON_JUMPAERIAL_INPUT_TYPE_NONE)
        {
            can_jump = (fp->jumps_used < fp->attr->jumps_max);    // `at`, computed before the footstool call

            // FootStool.aerial_jump_check (0x80140308): footstool first, even with no jumps left
            if (rmxFootStoolCheck(fp->fighter_gobj, input_source) != FALSE)
            {
                return TRUE;
            }
            if (can_jump == FALSE)
            {
                return FALSE;
            }
            // Marina.jump_timing_patch_ (0x80140310)
            if ((fp->fkind == RMX_FTKIND_MARINA) || (fp->fkind == RMX_FTKIND_NMARINA))
            {
                if ((fp->status_id == RMX_STATUS_JUMPAERIALF) || (fp->status_id == RMX_STATUS_JUMPAERIALB))
                {
                    if (fp->motion_vars.flags.flag1 == 0)
                    {
                        return FALSE;           // consecutive double jump too soon
                    }
                }
                fp->motion_vars.flags.flag1 = 0;
            }
            ftCommonJumpAerialSetStatus(fighter_gobj, input_source);

            return TRUE;
        }
    }
    return FALSE;
}
