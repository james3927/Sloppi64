/* SRD twin of src/remix/callee/rmxDragonKingDSPCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f4641317cd2ea2bf5e0fe487883a9558d349bbdf3d3cd10d878a2cdd9fe94016
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DragonKingDSP.collision_ (0x8057DEEC), rmxDragonKingDSPCollision from src/remix/verified/banjo_dragonking_dsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDragonKingDSPLandingInitial from src/remix/verified/bulk039_dragonkingdsp_r3.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDragonKingDSPLandingInitial srd_pull_rmxDragonKingDSPCollision_rmxDragonKingDSPLandingInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH20_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <gm/gmcollision.h>
#include <it/itmain.h>
#include <PR/os.h>
#define DRAGONKING_ACTION_DSP_AIR_LOOP      231 /* 0x00E7: Down Special Aerial Descent Loop */
#define DRAGONKING_DSP_PHASE_MOVE           2   /* Active descent phase in flag2 */
void rmxDragonKingDSPLandingInitial(GObj *gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH20_H_ */
void rmxDragonKingDSPCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->ga == nMPKineticsGround)
    {
        mpCommonSetFighterFallOnEdgeBreak(fighter_gobj);
        return;
    }

    if ((fp->motion_vars.flags.flag2 == DRAGONKING_DSP_PHASE_MOVE) ||
        (fp->status_id == DRAGONKING_ACTION_DSP_AIR_LOOP))
    {
        mpCommonProcFighterCliff(fighter_gobj, rmxDragonKingDSPLandingInitial);
    }
    else
    {
        mpCommonProcFighterCliffWaitOrLanding(fighter_gobj);
    }
}

// ---- pulled in: rmxDragonKingDSPLandingInitial from src/remix/verified/bulk039_dragonkingdsp_r3.c
#include <ft/fttypes.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_F32(fp, off) (*(f32 *)((u8 *)(fp) + (off)))
void rmxDragonKingDSPLandingInitial(GObj *gobj)
{
    FTStruct *fp;

    mpCommonSetFighterGround(ftGetStruct(gobj));

    fp = ftGetStruct(gobj);
    RMX_AM(RMX_FP_F32, fp, 0x0060, physics.vel_ground.x) *= 0.5F;

    ftMainSetStatus(gobj, 0x00E8, 0.0F, 1.0F, 0);
}
