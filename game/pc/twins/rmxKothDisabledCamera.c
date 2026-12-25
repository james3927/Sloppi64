/* SRD twin of src/remix/m6/rmxKothDisabledCamera.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: 814c9d05df02d081241ff00c32d36128953dd3ac9bfda777176f4f0e835bb472
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class C2): KingOfTheHill.delay_respawn_._disabled_camera (0x805037D8, 44 B), entered by jal from
// ftCommonDeadCommonProcUpdate with the fighter struct in $v0 and its revive wait timer in $t6. In King of the Hill
// (VsRemixMenu.vs_mode_flag == 3), 45 frames into the wait (timer == 0x4B) it turns the player's camera off (fp +0x191
// bit 0, the low bit of camera_mode). The shim replays its words for the registers ($t0, $t1, $t7 = timer - 1) with the store nopped.
#include <ft/fighter.h>
#include "rmx.h"

#ifdef PORT
extern void *srd_home_rmxVsModeFlag(void);
#else
extern u32 rmxVsModeFlag;   // VsRemixMenu.vs_mode_flag
#endif

void rmxKothDisabledCamera(FTStruct *fp, s32 timer)
{
#ifdef PORT
    const s32 *mode = srd_home_rmxVsModeFlag();
    if (((u32)*mode == 3) && (timer == 0x4B))
#else
    if ((rmxVsModeFlag == 3) && (timer == 0x4B))
#endif
    {
        fp->camera_mode |= 1;   // fp +0x191 bit 0
    }
}
