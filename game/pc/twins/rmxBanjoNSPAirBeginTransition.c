/* SRD twin of pc/callee/rmxBanjoNSPAirBeginTransition.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 20333f2c1d5c7194e58ddf7dbdeb0507a11fc9d9f197f869e4cf3eb54020dd74
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifdef PORT
#define SRD_BANJO_TRANSITION_UNIT
#endif
// SRD callee unit (make_callee.py): BanjoNSP.air_begin_transition_ (0x80577BB8), rmxBanjoNSPAirBeginTransition from src/remix/verified/bulk003_banjonsp_p1.c.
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
void rmxBanjoNSPAirBeginTransition(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 action;

    mpCommonSetFighterAir(fp);
    ftPhysicsClampAirVelXMax(fp);
    action = (RMX_AM(RMX_B_S32, fp, 0x0008, fkind) == 0x44) ? 228 : 414; /* Character.id.BANJO = 0x44 */
    ftMainSetStatus(gobj, action, gobj->anim_frame, 1.0F, 2);
}
