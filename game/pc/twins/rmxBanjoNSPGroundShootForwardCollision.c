/* SRD twin of src/remix/callee/rmxBanjoNSPGroundShootForwardCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 88e62b4578d5f208981a3139accb3993bafb10acb599a1110c9280dfa04435c6
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoNSP.ground_shoot_forward_collision_ (0x805781A0), rmxBanjoNSPGroundShootForwardCollision from src/remix/verified/banjo_nsp_ground_shoot_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxBanjoNSPAirShootForwardTransition srd_pull_rmxBanjoNSPGroundShootForwardCollision_rmxBanjoNSPAirShootForwardTransition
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
#define BANJO_ACTION_NSP_FORWARD_AIR        229  /* 0x00E5: NSP Forward Air */
#define KIRBY_ACTION_BANJO_NSP_FORWARD_AIR     415 /* 0x019F: Kirby copied Banjo Forward Air */
void rmxBanjoNSPAirShootForwardTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH22_H_ */
void rmxBanjoNSPAirShootForwardTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    mpCommonSetFighterAir(fp);

    status_id = (fp->fkind == FTKIND_BANJO) ? BANJO_ACTION_NSP_FORWARD_AIR : KIRBY_ACTION_BANJO_NSP_FORWARD_AIR;

    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, FTSTATUS_PRESERVE_COLANIM);
}
sb32 rmxBanjoNSPGroundShootForwardCollision(GObj *fighter_gobj)
{
    return mpCommonProcFighterOnEdge(fighter_gobj, rmxBanjoNSPAirShootForwardTransition);
}
