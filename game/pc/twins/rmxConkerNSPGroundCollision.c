/* SRD twin of src/remix/callee/rmxConkerNSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 0ce73fad6442bcdbd427e86a3b46f3cae6bb7b7dfb2e29d158fd7a02362f3638
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerNSP.ground_collision_ (0x80556B88), rmxConkerNSPGroundCollision from src/remix/verified/bulk020_conkernsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxConkerNSPGroundToAir from src/remix/verified/conker_nsp_collision.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxConkerNSPGroundToAir srd_pull_rmxConkerNSPGroundCollision_rmxConkerNSPGroundToAir
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxConkerNSPGroundToAir(GObj *fighter_gobj);
void rmxConkerNSPGroundCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxConkerNSPGroundToAir);
}

// ---- pulled in: rmxConkerNSPGroundToAir from src/remix/verified/conker_nsp_collision.c
#define RMX_CONKER_NSP_FLAGS 0x0800
void rmxConkerNSPGroundToAir(GObj *fighter_gobj) /* 0x80556c28 */
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterAir(fp);
    ftMainSetStatus(fighter_gobj, fp->status_id + 3, fighter_gobj->anim_frame, 1.0F, RMX_CONKER_NSP_FLAGS);
    ftPhysicsClampAirVelXMax(fp);
}
