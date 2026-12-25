/* SRD twin of src/remix/callee/rmxBanjoNSPGroundShootBackwardCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 5bb43e1f1c9c00228062df50710a82fc8f2259c6f5ee47d918f325dfb6d99628
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoNSP.ground_shoot_backward_collision_ (0x805781C4), rmxBanjoNSPGroundShootBackwardCollision from src/remix/verified/banjo_nsp_ground_shoot_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxBanjoNSPAirShootBackwardTransition srd_pull_rmxBanjoNSPGroundShootBackwardCollision_rmxBanjoNSPAirShootBackwardTransition
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH22_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include "rmx.h"
#define FTKIND_BANJO       68   /* 0x44: Banjo & Kazooie */
#define BANJO_ACTION_NSP_BACKWARD_AIR       230  /* 0x00E6: NSP Backward Air */
#define KIRBY_ACTION_BANJO_NSP_BACKWARD_AIR    416 /* 0x01A0: Kirby copied Banjo Backward Air */
void rmxBanjoNSPAirShootBackwardTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH22_H_ */
void rmxBanjoNSPAirShootBackwardTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    mpCommonSetFighterAir(fp);

    status_id = (fp->fkind == FTKIND_BANJO) ? BANJO_ACTION_NSP_BACKWARD_AIR : KIRBY_ACTION_BANJO_NSP_BACKWARD_AIR;

    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, FTSTATUS_PRESERVE_COLANIM);
}
sb32 rmxBanjoNSPGroundShootBackwardCollision(GObj *fighter_gobj)
{
    return mpCommonProcFighterOnEdge(fighter_gobj, rmxBanjoNSPAirShootBackwardTransition);
}
