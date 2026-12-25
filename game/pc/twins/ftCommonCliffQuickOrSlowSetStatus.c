/* SRD twin of src/remix/hook-parents/ftCommonCliffQuickOrSlowSetStatus.c (written by make_twin.py).
 * source-sha256-lf: b63f41071be8018d02607a62938a43ac871adc61825eabf2f6b74b97643d0f38
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonCliffQuickOrSlowSetStatus -> BSR's ftCommonCliffQuickOrSlowSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonCliffQuickOrSlowSetStatus
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_FKIND_PEACH  0x49
#define RMX_FKIND_NPEACH 0x5F

void rmxHP_ftCommonCliffQuickOrSlowSetStatus(GObj *fighter_gobj, s32 status_kind)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id, status_speed;

    if (fp->percent_damage < FTCOMMON_CLIFF_DAMAGE_HIGH)
    {
        status_id = nFTCommonStatusCliffQuick, status_speed = nFTCommonCliffStatusClimbQuick;
    }
    else status_id = nFTCommonStatusCliffSlow, status_speed = nFTCommonCliffStatusClimbSlow;

    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);

    fp->status_vars.common.cliffmotion.status_id = status_kind + status_speed;
    fp->status_vars.common.cliffmotion.cliff_id = fp->coll_data.cliff_id;

    fp->is_cliff_hold = TRUE;

    fp->proc_damage = ftCommonCliffCommonProcDamage;

    if ((fp->fkind == RMX_FKIND_PEACH) || (fp->fkind == RMX_FKIND_NPEACH))
    {
        *(u32 *)(RMX_AU(0xADC, fp, passive_vars.mario.is_expend_tornado, 0)) = 0;
    }
}
