/* SRD twin of pc/callee/rmxBanjoNSPGroundShootBackwardTransition.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 842359232116b7ced04d05b00306637e2f6da4d19cdde6111017862a73d43d50
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifdef PORT
#define SRD_BANJO_TRANSITION_UNIT
#endif
// SRD callee unit (make_callee.py): BanjoNSP.ground_shoot_backward_transition_ (0x80578284), rmxBanjoNSPGroundShootBackwardTransition from src/remix/verified/bulk004_banjonsp_p1.c.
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
void rmxBanjoNSPGroundShootBackwardTransition(GObj* fighter_gobj)
{
    FTStruct* fp = ftGetStruct(fighter_gobj);
    s32 action_id;

    mpCommonSetFighterGround(fp);

    if (fp->fkind == 0x44) {
        action_id = 0xE3;
    } else {
        action_id = 0x19D;
    }
    ftMainSetStatus(fighter_gobj, action_id, fighter_gobj->anim_frame, 1.0f, 2);
}
