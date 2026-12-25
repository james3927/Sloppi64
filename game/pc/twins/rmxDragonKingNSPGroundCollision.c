/* SRD twin of src/remix/callee/rmxDragonKingNSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e0a13a2a6a84b9a295f8ad6337c470d14baed6d7f182b13b59b779d9fc51a1ea
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DragonKingNSP.ground_collision_ (0x8057DB80), rmxDragonKingNSPGroundCollision from src/remix/verified/dragonking_nsp_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDragonKingNSPDestroyBallOnHit from src/remix/verified/turbo_dking_nsp_destroy_ball_on_hit.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDragonKingNSPDestroyBallOnHit srd_pull_rmxDragonKingNSPGroundCollision_rmxDragonKingNSPDestroyBallOnHit
#define rmxDragonKingNSPGroundToAir srd_pull_rmxDragonKingNSPGroundCollision_rmxDragonKingNSPGroundToAir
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
void rmxDragonKingNSPGroundToAir(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH62_H_ */
void rmxDragonKingNSPGroundToAir(GObj *fighter_gobj)
{
    FTStruct *fp;
    volatile s32 frame_pad[2];   /* the asm frame is 0x28; the callee runs below it (bulk136 class) */

    frame_pad[0] = 0;
    /* Delegate to stock Captain Falcon ground-to-air transition */
    ftCaptainSpecialNSwitchStatusAir(fighter_gobj);

    /* Load fp after the transition call (matches asm order and avoids callee-saved s0 spill) */
    fp = ftGetStruct(fighter_gobj);

    /* Re-install on-damage lightning ball cleanup callback */
    fp->proc_damage = rmxDragonKingNSPDestroyBallOnHit;
}
void rmxDragonKingNSPGroundCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxDragonKingNSPGroundToAir);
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
