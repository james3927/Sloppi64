/* SRD twin of pc/callee/rmxBanjoNSPGroundShootForwardTransition.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 929fb38ff3754b1f497d82781c5229462c7ff9b8d0e0ffe257fb17d22af1b605
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifdef PORT
#define SRD_BANJO_TRANSITION_UNIT
#endif
// SRD callee unit (make_callee.py): BanjoNSP.ground_shoot_forward_transition_ (0x80578230), rmxBanjoNSPGroundShootForwardTransition from src/remix/verified/bulk004_banjonsp_p1.c.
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
void rmxBanjoNSPGroundShootForwardTransition(GObj* fighter_gobj)
{
    FTStruct* fp = ftGetStruct(fighter_gobj);
    s32 action_id;

    mpCommonSetFighterGround(fp);

    if (fp->fkind == 0x44) {
        action_id = 0xE2;
    } else {
        action_id = 0x19C;
    }
    ftMainSetStatus(fighter_gobj, action_id, fighter_gobj->anim_frame, 1.0f, 2);
}
