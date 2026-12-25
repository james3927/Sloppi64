/* SRD twin of src/remix/callee/rmxWarioDSPGroundMove.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 06d8658fac1e8a3085d48cde505cdbcd2e195e321773a6d6dccd347ab6ce7364
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WarioDSP.ground_move_ (0x805458B0), rmxWarioDSPGroundMove from src/remix/verified/turbo_wario_dsp_ground_move.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
void rmxWarioDSPGroundMove(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    *(f32 *)(RMX_AT(fp, 0x48, physics.vel_air.x)) *= 0.875F;

    if (RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) == 1)
    {
        *(f32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y)) *= 0.875F;
    }

    if (RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) != 0)
    {
        RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
        *(f32 *)(RMX_AT(fp, 0x48, physics.vel_air.x)) = 90.0F * (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr);
        *(f32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y)) = 180.0F;
        mpCommonSetFighterAir(fp);
    }
}
