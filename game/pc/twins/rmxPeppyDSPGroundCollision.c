/* SRD twin of src/remix/callee/rmxPeppyDSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 057d4beb738f03eeaf1ac28b52211f468dc8acbeda789d98f72e368d7e880bdd
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeppyDSP.ground_collision (0x80574E2C), rmxPeppyDSPGroundCollision from src/remix/verified/bs_024_peppydsp_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxPeppyDSPGroundToAir from src/remix/verified/bs_027_peppydsp_ground_to_air.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeppyDSPGroundToAir srd_pull_rmxPeppyDSPGroundCollision_rmxPeppyDSPGroundToAir
#endif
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
void rmxPeppyDSPGroundToAir(GObj *fighter_gobj);
void rmxPeppyDSPGroundCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxPeppyDSPGroundToAir);
}

// ---- pulled in: rmxPeppyDSPGroundToAir from src/remix/verified/bs_027_peppydsp_ground_to_air.c
void rmxPeppyDSPGroundToAir(GObj *fighter_gobj)
{
    FTStruct *fp = *(FTStruct **)(RMX_AT(fighter_gobj, 0x84, user_data.p));
    
    mpCommonSetFighterAir(fp);
    ftMainSetStatus(fighter_gobj, 0xF1, *(f32 *)(RMX_AT(fighter_gobj, 0x78, anim_frame)), 1.0F, 2);
    ftPhysicsClampAirVelXMax(fp);
}
