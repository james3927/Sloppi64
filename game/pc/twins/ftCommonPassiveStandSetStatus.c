/* SRD twin of src/remix/hook-parents/ftCommonPassiveStandSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 5b19cbaded480d0353068d89ea724f2de61bdafda5d7ea5f4bd85f50eff875ac
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonPassiveStandSetStatus -> BSR's ftCommonPassiveStandSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonPassiveStandSetStatus (ft/ftcommon/ftcommonpassivestand.c, ovl3 vram 0x80144700, rom 0x0BF140, 96 bytes).
// Folds Remix 2.0.1 hook:
//   0x80144714 jal 0x80515084 WallTeching.track_successful_roll (increments VsStats.tech_success_tracker[fp->player])
#include <ft/fighter.h>
#include "rmx.h"

RMX_TECH_DECL();

void rmxHP_ftCommonPassiveStandSetStatus(GObj *fighter_gobj, s32 status_id)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    RMX_TECH_COUNT(fp->player);

    if (fp->ga == nMPKineticsAir)
    {
        mpCommonSetFighterGround(fp);
    }
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftParamVelDamageTransferGround(fp);
}
