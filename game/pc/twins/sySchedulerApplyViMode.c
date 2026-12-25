/* SRD twin of src/remix/hook-parents/sySchedulerApplyViMode.c (written by make_twin.py).
 * source-sha256-lf: 205d08354af295f45cf819838bab7eb2fd2b14f2df424ec04f7d1ae1354e9421
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_sySchedulerApplyViMode -> BSR's sySchedulerApplyViMode through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: sySchedulerApplyViMode (main, vanilla 0x80000EAC, ROM 0x001AAC, 132 bytes).
// Folded Remix 2.0.1 patch (exact 2/2 ROM word-diffs):
//   0x80000F20  Widescreen.menu_fix_aspect_ratio_ (src/Widescreen.asm:53, 0x804E7A88, 128 B)
//               + inline delay nop (0x80000F24): when Toggles.entry_widescreen[1] != 0 and
//               gSCManagerSceneData.scene_curr is not one of the gameplay/credits screens
//               {0x16, 0x33, 0x01, 0x36, 0x35, 0x77, 0x38}, overwrites sSYSchedulerPendingViMode's
//               comRegs.xScale (+0x20 = 0x2A1) and comRegs.hStart (+0x1C = 0x00B402A0).
#include <ssb_types.h>
#include <PR/os.h>
#include <sys/video.h>
#include <sys/scheduler.h>
#include <sc/scene.h>
#include "rmx.h"

extern OSViMode sSYSchedulerPendingViMode;
extern OSViMode sSYSchedulerCurrentViMode;
extern sb32 sSYSchedulerIsViModePending;
extern u32 sSYSchedulerImageSetup;
extern u32 rmxEntryWidescreen[];

void rmxHP_sySchedulerApplyViMode(void)
{
    sSYSchedulerPendingViMode = sSYSchedulerCurrentViMode;
    osViSetMode(&sSYSchedulerPendingViMode);
    osViBlack((u8)((sSYSchedulerImageSetup << 4) >> 31));

    if (rmxEntryWidescreen[1] != 0)
    {
        s8 sc = (s8)gSCManagerSceneData.scene_curr;
        if ((sc != 0x16) && (sc != 0x33) && (sc != 0x01) && (sc != 0x36) &&
            (sc != 0x35) && (sc != 0x77) && (sc != 0x38))
        {
            sSYSchedulerPendingViMode.comRegs.xScale = 0x2A1;
            sSYSchedulerPendingViMode.comRegs.hStart = 0x00B402A0;
        }
    }
    sSYSchedulerIsViModePending = FALSE;
}
