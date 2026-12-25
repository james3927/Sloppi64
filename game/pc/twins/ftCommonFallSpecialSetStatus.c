/* SRD twin of src/remix/hook-parents/ftCommonFallSpecialSetStatus.c (written by make_twin.py).
 * source-sha256-lf: e3760aa96a0811a43f6ea946857c0ce0285438c36e2ee5bf6908cdef72df5f02
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonFallSpecialSetStatus -> BSR's ftCommonFallSpecialSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonFallSpecialSetStatus
#include <ft/fighter.h>
#include "rmx.h"

void rmxHP_ftCommonFallSpecialSetStatus(GObj *fighter_gobj, f32 drift, sb32 unknown, sb32 is_fall_accelerate, sb32 is_goto_landing, f32 landing_lag, sb32 is_allow_interrupt)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    s32 status_id = nFTCommonStatusFallSpecial;

    /* PeachUSP.fall_special_patch_: Peach (0x49) transitioning from USPClose (0xE7) goes to USPFall (0xE8). */
    if ((fp->fkind == 0x49) && (fp->status_id == 0xE7))
    {
        status_id = 0xE8;
    }

    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_FASTFALL);

    fp->status_vars.common.fallspecial.drift = (attr->air_speed_max_x * drift);

    ftPhysicsClampAirVelX(fp, fp->status_vars.common.fallspecial.drift);

    if (fp->ga == nMPKineticsGround)
    {
        mpCommonSetFighterAir(fp);
    }
    fp->jumps_used = attr->jumps_max;

    fp->status_vars.common.fallspecial.is_allow_pass = TRUE;
    fp->status_vars.common.fallspecial.is_goto_landing = is_goto_landing;
    fp->status_vars.common.fallspecial.landing_lag = landing_lag;
    fp->status_vars.common.fallspecial.is_allow_interrupt = is_allow_interrupt;
    fp->status_vars.common.fallspecial.is_fall_accelerate = is_fall_accelerate;

    ftParamCheckSetFighterColAnimID(fighter_gobj, nGMColAnimFighterFallSpecial, 0);
    ftPublicTryPlayFallSpecialReact(fighter_gobj);

    fp->is_special_interrupt = TRUE;
}
