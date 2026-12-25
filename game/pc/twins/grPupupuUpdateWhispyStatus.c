/* SRD twin of src/remix/hook-parents/grPupupuUpdateWhispyStatus.c (written by make_twin.py).
 * source-sha256-lf: c4fc1569b1a538d4075bdf006200f3e36440adf6dca007f3d782c412e4565aef
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_grPupupuUpdateWhispyStatus -> BSR's grPupupuUpdateWhispyStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: grPupupuUpdateWhispyStatus (vanilla 0x80105EF4, ovl2, ROM 0x0816F4, 160 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/gr/grcommon/grpupupu.c, with 1 Remix 2.0.1 patch folded in:
//   0x80105F34  Hazards.dream_land_wind_ (src/Hazards.asm:76, fragment 0x8048B1BC, 112 bytes), `jal`:
//               on scene_curr == 0x16 (VS Battle) or 0x36 (Training Mode), if (Toggles.entry_hazard_mode[1] & 1) != 0,
//               skips grPupupuWhispyUpdateWait().
#include <gr/ground.h>
#include <sc/scene.h>
#include "rmx.h"

extern void grPupupuWhispyUpdateSleep(void);
extern void grPupupuWhispyUpdateWait(void);
extern void grPupupuWhispyUpdateTurn(void);
extern void grPupupuWhispyUpdateOpen(void);
extern void grPupupuWhispyUpdateBlow(void);
extern void grPupupuWhispyUpdateStop(void);
extern void grPupupuWhispyUpdateBlink(void);

extern u32 rmxToggleHazardMode[];   // Toggles.entry_hazard_mode (0x80466F0C); [1] = value

void rmxHP_grPupupuUpdateWhispyStatus(void)
{
    switch (gGRCommonStruct.pupupu.whispy_status)
    {
    case 0:
        grPupupuWhispyUpdateSleep();
        break;

    case 1:
        if (((gSCManagerSceneData.scene_curr != 0x16) && (gSCManagerSceneData.scene_curr != 0x36)) || !(rmxToggleHazardMode[1] & 1))
        {
            grPupupuWhispyUpdateWait();
        }
        break;

    case 2:
        grPupupuWhispyUpdateTurn();
        break;

    case 3:
        grPupupuWhispyUpdateOpen();
        break;

    case 4:
        grPupupuWhispyUpdateBlow();
        break;

    case 5:
        grPupupuWhispyUpdateStop();
        break;
    }
    grPupupuWhispyUpdateBlink();
}
