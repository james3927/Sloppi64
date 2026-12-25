/* SRD twin of pc/callee/rmxConkerDSPGrenadeBeginResting.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b196a760a43482f9c1e79585e6d85a3780ffd5a52fd49f076cec3462ce710e0f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.grenade_begin_resting_ (0x80557700), rmxConkerDSPGrenadeBeginResting from src/remix/verified/bulk200_conker.c.
#ifndef PORT
#include "rmx_n64.h"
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
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#define RMX_IT_S32(ip, off) (*(s32 *)((u8 *)(ip) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifdef PORT
extern ITStatusDesc *srdBsrConkerGrenadeStates(void);
#define grenade_item_states srdBsrConkerGrenadeStates()
#else
extern ITStatusDesc grenade_item_states[];
#endif
#ifdef PORT
#include <it/itmap.h>
#include <it/itfighter/itlinkbomb.h>
#endif
#include "rmx.h"
void rmxConkerDSPGrenadeBeginResting(GObj *volatile gobj)
{
    ITStruct *ip = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);

    RMX_BC(u8, ip, 0x2CE, 0x30, (ip->times_landed = 0));
    RMX_AM(RMX_IT_S32, ip, 0x30, physics.vel_air.y) = 0;
    RMX_AM(RMX_IT_S32, ip, 0x34, physics.vel_air.z) = 0;
    itMapSetGround(ip);
    itLinkBombCommonSetHitStatusNormal(gobj);
    itMainSetStatus(gobj, grenade_item_states, 1);
}
