/* SRD twin of src/remix/callee/rmxDragonKingNSPKirbyGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 89388da92fd6d836770f3d851e251130a4e3416c1c1103cf3f42ae231cd6b68d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DragonKingNSP.kirby_ground_collision_ (0x8057DBA4), rmxDragonKingNSPKirbyGroundCollision from src/remix/verified/dragonking_nsp_kirby_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDragonKingNSPDestroyBallOnHit from src/remix/verified/turbo_dking_nsp_destroy_ball_on_hit.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDragonKingNSPDestroyBallOnHit srd_pull_rmxDragonKingNSPKirbyGroundCollision_rmxDragonKingNSPDestroyBallOnHit
#define rmxDragonKingNSPKirbyGroundToAir srd_pull_rmxDragonKingNSPKirbyGroundCollision_rmxDragonKingNSPKirbyGroundToAir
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
#define JKIRBY_ACTION_DRAGONKING_NSP_AIR        428 /* 0x01AC: Kirby Copied Dragon King NSP Air */
#define RMX_DRAGONKING_KIRBY_STATUS_FLAGS       0x4006 /* FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_TEXTUREPART | 0x4000 */
void rmxDragonKingNSPDestroyBallOnHit(GObj *fighter_gobj);
void rmxDragonKingNSPKirbyGroundToAir(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH62_H_ */
void rmxDragonKingNSPKirbyGroundToAir(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Switch kinetics to aerial state */
    mpCommonSetFighterAir(fp);

    /* Change action to aerial copied Dragon Ball preserving anim frame and flags 0x4006 */
    ftMainSetStatus(
        fighter_gobj,
        JKIRBY_ACTION_DRAGONKING_NSP_AIR,
        fighter_gobj->anim_frame,
        1.0F,
        RMX_DRAGONKING_KIRBY_STATUS_FLAGS /* 0x4006 */
    );

    /* Clamp aerial horizontal momentum */
    ftPhysicsClampAirVelXMax(fp);

    /* Re-install hitlag effect pause and resume callbacks */
    fp->proc_lagstart = ftParamProcPauseEffect;
    fp->proc_lagend = ftParamProcResumeEffect;

    /* Re-install on-damage lightning ball cleanup callback */
    fp->proc_damage = rmxDragonKingNSPDestroyBallOnHit;
}
void rmxDragonKingNSPKirbyGroundCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnFloor(fighter_gobj, rmxDragonKingNSPKirbyGroundToAir);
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
