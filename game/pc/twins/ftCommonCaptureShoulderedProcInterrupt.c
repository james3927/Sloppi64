/* SRD twin of src/remix/hook-parents/ftCommonCaptureShoulderedProcInterrupt.c (written by make_twin.py).
 * source-sha256-lf: b65cec81641d14c4190edae6dd333797bdbd68c9d17edef93dac0bf9317b2842
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonCaptureShoulderedProcInterrupt -> BSR's ftCommonCaptureShoulderedProcInterrupt through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonCaptureShoulderedProcInterrupt (vanilla 0x8014E4D4, ovl3, ROM 0x0C8F14, 132 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftcommon/ftcommoncapture.c, with the one Remix 2.0.1 patch inside it
// folded in:
//
//   0x8014E4D4  CustomGrabAction.capture_dk_break_fix_  (src/CustomGrabAction.asm:78, fragment 0x8053F134, 104 bytes
//               including its _vanilla and _skip_function labels)
//               `j` over the prologue. Looks up the grabbing fighter's kind in Character.custom_capture_dk_interrupt
//               .table; a nonzero entry is called, and if it returns nonzero the whole function is skipped.
//               Otherwise _vanilla redoes the prologue and returns with `j 0x8014E4DC`.
//
// Rule 2 scan: the only j/jal in the ROM into the interior of [0x8014E4D4, 0x8014E558) is that `j 0x8014E4DC`.
// Only caller: the Proc Interrupt slot of the common status table (ROM 0x0A5440), called through the pointer by
// ftMainProcUpdateInterrupt with a0 = fighter gobj; the return value is unused. The fragment reads only a0.
// The custom routines stay calls. Their register contract (CustomGrabAction.asm:80-109; Marina.asm:685,
// Piano.asm:392, Wario.asm:629): a0 = captured fighter gobj, a2 = grabbing fighter's FTStruct (read by Marina and
// Piano), v0 = 0 on entry (Marina leaves v0 alone when it does not skip). C cannot set v0 on entry, so the call goes
// through rmxHPCaptureCallDkInterruptCode.
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

// vanilla ftcommoncapture.c data
extern FTThrowReleaseDesc dFTCommonCaptureKnockbackCatch;
extern FTThrowReleaseDesc dFTCommonCaptureKnockbackCapture;

// Remix data (bound by the manifest's data_syms)
extern u32 rmxCustomCaptureDkInterruptTable[];      // Character.custom_capture_dk_interrupt.table

// (a0 = captured gobj, a1 = grabber fp, a2 = routine): a2 = grabber fp, v0 = 0, call; returns the routine's v0.
// In the blob's .rodata, which the boot DMA loads with .text and nothing writes.
static const u32 rmxHPCaptureCallDkInterruptCode[] =
{
    0x27BDFFE8,     // addiu   sp, sp, -0x18
    0xAFBF0014,     // sw      ra, 0x14(sp)
    0x00C0C825,     // or      t9, a2, r0          t9 = routine
    0x00A03025,     // or      a2, a1, r0          a2 = grabber fp
    0x0320F809,     // jalr    t9
    0x00001025,     // or      v0, r0, r0          (delay slot) v0 = 0
    0x8FBF0014,     // lw      ra, 0x14(sp)
    0x03E00008,     // jr      ra
    0x27BD0018      // addiu   sp, sp, 0x18
};
#define rmxHPCaptureCallDkInterrupt(gobj, grabber_fp, func) \
    (((sb32 (*)(GObj*, FTStruct*, u32))rmxHPCaptureCallDkInterruptCode)((gobj), (grabber_fp), (func)))

void rmxHP_ftCommonCaptureShoulderedProcInterrupt(GObj *fighter_gobj)
{
    FTStruct *this_fp;
    GObj *capture_gobj;
    FTStruct *capture_fp;

    // CustomGrabAction.capture_dk_break_fix_ (CustomGrabAction.asm:78)
    {
        FTStruct *grabber_fp = ftGetStruct(ftGetStruct(fighter_gobj)->capture_gobj);
        u32 func = RMX_DK_ROW(grabber_fp->fkind);

        if (func != 0)
        {
            if (RMX_DK_INTERRUPT(fighter_gobj, grabber_fp, func) != 0)
            {
                return;
            }
        }
    }
    this_fp = ftGetStruct(fighter_gobj);
    capture_gobj = this_fp->capture_gobj;
    capture_fp = ftGetStruct(capture_gobj);

    ftCommonCaptureTrappedUpdateBreakoutVars(this_fp);

    if (this_fp->breakout_wait <= 0)
    {
        ftCommonCaptureApplyCatchKnockback(capture_gobj, &dFTCommonCaptureKnockbackCatch);
        ftCommonCaptureApplyCaptureKnockback(fighter_gobj, &dFTCommonCaptureKnockbackCapture);

        capture_fp->catch_gobj = NULL;
        this_fp->capture_gobj = NULL;
    }
}
