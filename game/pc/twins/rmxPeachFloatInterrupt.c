/* SRD twin of src/remix/callee/rmxPeachFloatInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e780ff1849d335e596c804d651b876f33f78eeb3dd02f91a83e3b4aee7ef7f78
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeachFloat.interrupt_ (0x80583044), rmxPeachFloatInterrupt from src/remix/verified/peach_float_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH49_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define FTSTATUS_COMMON_ATTACKAIRN              209 /* 0x00D1: Action.AttackAirN */
#define FTSTATUS_COMMON_ATTACKAIRD              213 /* 0x00D5: Action.AttackAirD */
#define PEACH_FLOAT_EXPIRED_TIMER               1   /* Stored to fp + 0x0ADC when float terminates */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH49_H_ */
sb32 rmxPeachFloatInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp;
    sb32 interrupted;

    /* Check for aerial special move (B input) interrupts first */
    interrupted = ftCommonSpecialAirCheckInterruptCommon(fighter_gobj);
    if (!interrupted)
    {
        /* Check for aerial attack (A input) interrupts */
        interrupted = ftCommonAttackAirCheckInterruptCommon(fighter_gobj);
        if (!interrupted)
        {
            return FALSE;
        }
    }

    /* An action change occurred: check if the new action is an aerial attack */
    fp = ftGetStruct(fighter_gobj);

    /* If Peach is doing an aerial attack (AttackAirN .. AttackAirD), allow float to continue.
     * Otherwise (e.g. special move), end float by setting float timer to 1.
     */
    if (fp->status_id < FTSTATUS_COMMON_ATTACKAIRN || fp->status_id > FTSTATUS_COMMON_ATTACKAIRD)
    {
        RMX_AM(RMX_FP_S32, fp, 0x0ADC, passive_vars.mario.is_expend_tornado) = PEACH_FLOAT_EXPIRED_TIMER;
    }

    return TRUE;
}
