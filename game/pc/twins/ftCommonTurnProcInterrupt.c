/* SRD twin of src/remix/hook-parents/ftCommonTurnProcInterrupt.c (written by make_twin.py).
 * source-sha256-lf: 9a94ca07f5983aeefacc1d16d3a87a5fd32a5c3682d0a7a45864e4c70faec6b3
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonTurnProcInterrupt -> BSR's ftCommonTurnProcInterrupt through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonTurnProcInterrupt (ft/ftcommon/ftcommonturn.c, ovl3 vram 0x8013E700, rom 0x0B9140, 520 bytes).
// Folds Remix 2.0.1 hook:
//   0x8013E8F0 jal 0x8050FCB8 Tripping.trip_turn_hitstun_retention_1 (keeps is_allow_turn_direction when Tripping enabled & player tripped)
#include <ft/fighter.h>
#include "rmx.h"

extern s32 rmxEntryTripping[];
extern u8 rmxPlayerTripFlag[];

void rmxHP_ftCommonTurnProcInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    sb32 is_interrupt_attacks4;

    if (fp->status_vars.common.turn.is_allow_turn_direction != FALSE)
    {
        fp->input.pl.button_tap |= fp->status_vars.common.turn.button_mask;
    }

    if (fp->status_vars.common.turn.is_disable_sa_interrupts == FALSE)
    {
        goto skip_interrupt_specials;
    }
    if (ftCommonSpecialNCheckInterruptCommon(fighter_gobj) != FALSE) return;
    if (ftCommonSpecialHiCheckInterruptCommon(fighter_gobj) != FALSE) return;
    if (ftCommonSpecialLwCheckInterruptCommon(fighter_gobj) != FALSE) return;

skip_interrupt_specials:
    if (ftCommonCatchCheckInterruptCommon(fighter_gobj) == FALSE)
    {
        if (fp->status_vars.common.turn.attacks4_buffer < 256)
        {
            fp->status_vars.common.turn.attacks4_buffer++;
        }
        is_interrupt_attacks4 = (fp->status_vars.common.turn.attacks4_buffer < 6) ? ftCommonAttackS4CheckInterruptTurn(fighter_gobj) : ftCommonAttackS4CheckInterruptCommon(fighter_gobj);

        if (is_interrupt_attacks4 == FALSE)
        {
            if (fp->status_vars.common.turn.is_disable_sa_interrupts == FALSE)
            {
                goto skip_interrupt_attacks;
            }
            if (ftCommonAttackHi4CheckInterruptCommon(fighter_gobj) != FALSE) return;
            if (ftCommonAttackLw4CheckInterruptCommon(fighter_gobj) != FALSE) return;
            if (ftCommonAttackS3CheckInterruptCommon(fighter_gobj) != FALSE) return;
            if (ftCommonAttackHi3CheckInterruptCommon(fighter_gobj) != FALSE) return;
            if (ftCommonAttackLw3CheckInterruptCommon(fighter_gobj) != FALSE) return;
            if (ftCommonAttack1CheckInterruptCommon(fighter_gobj) != FALSE) return;

        skip_interrupt_attacks:
            if
            (
                (ftCommonGuardOnCheckInterruptCommon(fighter_gobj) != FALSE) ||
                (ftCommonAppealCheckInterruptCommon(fighter_gobj) != FALSE)  ||
                (ftCommonKneeBendCheckInterruptCommon(fighter_gobj) != FALSE)
            )
            {
                return;
            }
            ftCommonDashCheckTurn(fighter_gobj);

            if (fp->status_vars.common.turn.is_allow_turn_direction != FALSE)
            {
                if (fp->status_vars.common.turn.lr_dash != 0)
                {
                    if ((fp->input.pl.stick_range.x * fp->status_vars.common.turn.lr_turn) >= FTCOMMON_DASH_STICK_RANGE_MIN)
                    {
                        ftCommonDashSetStatus(fighter_gobj, 0);
                    }
                }
            }
            if (fp->input.pl.button_tap & fp->input.button_mask_a)
            {
                fp->status_vars.common.turn.button_mask |= fp->input.button_mask_a;
            }
            if (fp->input.pl.button_tap & fp->input.button_mask_b)
            {
                fp->status_vars.common.turn.button_mask |= fp->input.button_mask_b;
            }
            if (fp->status_vars.common.turn.is_allow_turn_direction != FALSE)
            {
                if ((rmxEntryTripping[1] == 0) || (rmxPlayerTripFlag[fp->player] == 0))
                {
                    fp->status_vars.common.turn.is_allow_turn_direction = FALSE;
                }
            }
        }
    }
}
