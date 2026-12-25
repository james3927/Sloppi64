/* SRD twin of src/remix/hook-parents/ftCommonDownAttackCheckInterruptDownBounce.c (written by make_twin.py).
 * source-sha256-lf: 5249ef233a87031f10c4f82e920042d383ed2494a3b6fa3d66ebab9881825c9b
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonDownAttackCheckInterruptDownBounce -> BSR's ftCommonDownAttackCheckInterruptDownBounce through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
/* Hook parent: ftCommonDownAttackCheckInterruptDownBounce (ovl3, ftcommondownattack.c). */
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_JABLOCK_BOOL 0xB28

extern s32 rmxToggleJabLock[];  /* Toggles.entry_jab_lock, value at +4 */

sb32 rmxHP_ftCommonDownAttackCheckInterruptDownBounce(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    /* JabLock.handle_reset_ takes priority even when no attack was buffered. */
    if ((rmxToggleJabLock[1] != 0) && (*(s32 *)(RMX_FW(s32, fp, RMX_JABLOCK_BOOL)) != 0))
    {
        ftCommonDownStandSetStatus(fighter_gobj);
        return TRUE;
    }
    if (fp->status_vars.common.downbounce.attack_buffer != 0)
    {
        if (fp->status_id == nFTCommonStatusDownBounceD)
        {
            status_id = nFTCommonStatusDownAttackD;
        }
        else status_id = nFTCommonStatusDownAttackU;

        ftCommonDownAttackSetStatus(fighter_gobj, status_id);
        return TRUE;
    }
    else return FALSE;
}
