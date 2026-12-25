/* SRD twin of pc/callee/rmxBanjoNSPGroundBeginTransition.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a06c816dbff40f83c132b21b913266aa2e9b60a7b53e62ea47000dc15b523e28
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifdef PORT
#define SRD_BANJO_TRANSITION_UNIT
#endif
// SRD callee unit (make_callee.py): BanjoNSP.ground_begin_transition_ (0x80577C18), rmxBanjoNSPGroundBeginTransition from src/remix/verified/bulk003_banjonsp_p2.c.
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
#define RMX_B_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
void rmxBanjoNSPGroundBeginTransition(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 action;

    mpCommonSetFighterGround(fp);
    action = (RMX_AM(RMX_B_S32, fp, 0x0008, fkind) == 0x44) ? 225 : 411;
    ftMainSetStatus(gobj, action, gobj->anim_frame, 1.0F, 2);
}
