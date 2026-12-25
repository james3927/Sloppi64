/* SRD twin of src/remix/callee/rmxDragonKingNSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 1348310f22f8a80d263fb2a0808d301bd510a2d25b883d70f96e82d07fce1123
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DragonKingNSP.air_collision_ (0x8057DBC8), rmxDragonKingNSPAirCollision from src/remix/verified/dragonking_nsp_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDragonKingNSPDestroyBallOnHit from src/remix/verified/turbo_dking_nsp_destroy_ball_on_hit.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDragonKingNSPDestroyBallOnHit srd_pull_rmxDragonKingNSPAirCollision_rmxDragonKingNSPDestroyBallOnHit
#define rmxDragonKingNSPAirToGround srd_pull_rmxDragonKingNSPAirCollision_rmxDragonKingNSPAirToGround
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH62_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
void rmxDragonKingNSPDestroyBallOnHit(GObj *fighter_gobj);
void rmxDragonKingNSPAirToGround(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH62_H_ */
void rmxDragonKingNSPAirToGround(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Delegate to stock Captain Falcon air-to-ground transition */
    ftCaptainSpecialAirNSwitchStatusGround(fighter_gobj);

    /* Re-install on-damage lightning ball cleanup callback */
    fp->proc_damage = rmxDragonKingNSPDestroyBallOnHit;
}
void rmxDragonKingNSPAirCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterLanding(fighter_gobj, rmxDragonKingNSPAirToGround);
}

// ---- pulled in: rmxDragonKingNSPDestroyBallOnHit from src/remix/verified/turbo_dking_nsp_destroy_ball_on_hit.c
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include "rmx.h"
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
void rmxDragonKingNSPDestroyBallOnHit(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    GObj *ball = (GObj *)RMX_AM(RMX_FP_PTR, fp, 0xB20, status_vars.common.tarucann.tarucann_gobj);

    if (ball != NULL)
    {
        ((void (*)(GObj *))RMX_VS(0x8057DAC4, ftRemixDragonKingNSPDestroyBall))(ball);
    }
}
