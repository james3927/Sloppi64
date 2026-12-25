/* SRD twin of src/remix/hook-parents/ftCommonAttackAirLwProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: 20156af322fa8d08f3020c15f75f134e3439b8e6061a799f6c787f96189c688f
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonAttackAirLwProcUpdate -> BSR's ftCommonAttackAirLwProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonAttackAirLwProcUpdate (0x80150980). Vanilla body from ref/ssb-decomp-re with LinkShared.dair_fix_ folded in
// (fragment 0x8053AF50, jal in place of the Link kind test): the test also accepts the Remix Links
// (Young Link 0x1F, E Link 0x23, J Link 0x27 and 0x5B).
#include <ft/fighter.h>
#include <it/item.h>

#define RMX_IS_LINK(k) (((k) == nFTKindLink) || ((k) == nFTKindNLink) || ((k) == 0x1F) || ((k) == 0x5B) || ((k) == 0x23) || ((k) == 0x27))
#include <ft/ftcommondata.h>
#include "rmx.h"

void rmxHP_ftCommonAttackAirLwProcUpdate(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (RMX_IS_LINK(fp->fkind))
    {
        if (fp->status_vars.common.attackair.rehit_timer != 0)
        {
            fp->status_vars.common.attackair.rehit_timer--;

            if ((fp->status_vars.common.attackair.rehit_timer == 0) && (fighter_gobj->anim_frame < FTCOMMON_ATTACKAIRLW_LINK_REHIT_FRAME_END))
            {
                ftParamRefreshAttackCollID(fighter_gobj, 0);
                ftParamRefreshAttackCollID(fighter_gobj, 1);
            }
        }
    }
    ftAnimEndSetFall(fighter_gobj);
}
