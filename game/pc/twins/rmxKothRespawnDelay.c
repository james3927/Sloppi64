/* SRD twin of src/remix/m6/rmxKothRespawnDelay.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: c7a30a49bcf274b6eb3ca51fa8c1792bcc46558141dd7e6ed466862723f5e55d
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class C1): KingOfTheHill.delay_respawn_ (0x805037B8, 32 B), entered by jal from
// ftCommonDeadInitStatusVars 0x8013C12C. It makes no store: it gives the rebirth wait in $t6, 45 frames (the vanilla
// value, the displaced original line) or 120 in King of the Hill (VsRemixMenu.vs_mode_flag == 3). The shim checks this
// return value against the fragment's $t6 on every call.
#include <PR/ultratypes.h>
#include "rmx.h"

extern s32 rmxVsRemixModeFlag;   // VsRemixMenu.vs_mode_flag (3 = King of the Hill)

s32 rmxKothRespawnDelay(void)
{
    if (rmxVsRemixModeFlag == 3)
    {
        return 120;
    }
    return 45;
}
