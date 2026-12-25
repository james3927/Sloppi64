/* SRD twin of src/remix/hook-parents/ftCommonSpecialLwCheckInterruptCommon.c (written by make_twin.py).
 * source-sha256-lf: b64d99a5dcb71114ce9b1912efc6813661f94e1e8472cbc3b35535d81900599b
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonSpecialLwCheckInterruptCommon -> BSR's ftCommonSpecialLwCheckInterruptCommon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonSpecialLwCheckInterruptCommon (0x801511e0). Folds VsStats.increment_special_tracker (jal 0x80151238) and the Remix status table pointer.
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"


RMX_DSP_TABLE_DECL();  // Character.ground_dsp.table
RMX_DSP_TRACKER_DECL();            // VsStats.usp_tracker

// 0x801511E0
sb32 rmxHP_ftCommonSpecialLwCheckInterruptCommon(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    void (*proc)(GObj*);
    volatile s32 at;   // the table offset sits in a register at run time (delay slot of the jal)

    if ((fp->input.pl.button_tap & fp->input.button_mask_b) && (attr->is_have_speciallw) && (fp->input.pl.stick_range.y <= FTCOMMON_SPECIALLW_STICK_RANGE_MIN))
    {
        // the Remix down special table; VsStats.increment_special_tracker counts it first (per port, words 8..11)
        proc = RMX_DSP_HANDLER(fp);
        at = 0x20;
        RMX_DSP_COUNT(at, fighter_gobj);
        RMX_DSP_CALL(proc, fighter_gobj);

        return TRUE;
    }
    else return FALSE;
}
