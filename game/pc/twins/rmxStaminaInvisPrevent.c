/* SRD twin of src/remix/m6/rmxStaminaInvisPrevent.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: 9a735fa127081add43bcf4bfa8f78aaf441f801a4cb54e6eb8859705c41fa83f
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class C1): Stamina.stamina_invis_prevent (0x8050DABC, 144 B), entered by j from
// ftCommonDeadInitStatusVars with fp in $s0, a screen id in $a0 and a byte in $t9; exits j 0x8013C158. It stores the
// byte to fp +0x18D (the displaced original line) unless the scene is that screen, the VS byte 0x800A4D0B is 5
// (Stamina), and the fighter's status (fp +0x24) is one that must keep it: 0x34, 0xAB, 0xAC, 0xB3-0xBC, or 0xF2/0xF6
// for character 0x4A.
#include <ft/fighter.h>
#include "rmx.h"

extern u8 rmxSceneCurrByte;   // 0x800A4AD0 (gSCManagerSceneData.scene_curr)
extern u8 rmxVSBattleByte;    // 0x800A4D0B

void rmxStaminaInvisPrevent(FTStruct *fp, s32 screen, s32 value)
{
    s32 status;

    if ((rmxSceneCurrByte == screen) && (rmxVSBattleByte == 5))
    {
        status = fp->status_id;
        if ((status == 0x34) || (status == 0xAB) || (status == 0xAC))
        {
            return;
        }
        if ((fp->fkind == 0x4A) && ((status == 0xF2) || (status == 0xF6)))
        {
            return;
        }
        if ((status >= 0xB3) && (status <= 0xBC))
        {
            return;
        }
    }
    fp->is_invisible = TRUE;   // the caller's byte is fp +0x18D with bit 0 (is_invisible) set
}
