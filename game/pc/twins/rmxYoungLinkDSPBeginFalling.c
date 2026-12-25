/* SRD twin of pc/units/t9/rmxYoungLinkDSPBeginFalling.c (callee twin, written by make_callee.py).
 * source-sha256-lf: dfde4877936c476af5a1b181018cd70cdd4b8904b6c2a073054283c94b0ab74d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): YoungLinkDSP.begin_falling_ (0x80542428), rmxYoungLinkDSPBeginFalling from src/remix/verified/bulk350_younglinkdsp.c.
// verified-sha256-lf: 30fbc8c1710399692c68d2f76d183567e1a70dd8cc34e5aad8c957ff2c42ee38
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
#ifdef PORT
#include <it/itfighter/itlinkbomb.h>
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
extern ITStatusDesc rmxYLinkBombchuStatusDescs[];
extern void rmxYoungLinkDSPUpdateDirection(GObj *item_gobj);
sb32 rmxYoungLinkDSPBeginFalling(GObj *volatile arg0)
{
    ITStruct *ip;
#ifndef PORT /* IDO frame padding only */
    volatile s32 pad[4]; /* Original frame 0x28, no saved s registers. */

    (void)pad[0];
#endif
    itLinkBombCommonSetHitStatusNormal(arg0);
    ip = itGetStruct(arg0);
    *(u16 *)(RMX_AT(ip, 0x0352, item_vars.linkbomb.drop_update_wait)) = 0;
    RMX_BS(u8, ip, 0x02CF, 0x80, (ip->is_damage_all = TRUE));
    itMainSetStatus(arg0, (ITStatusDesc *)RMX_DX(0x80542210, rmxYLinkBombchuStatusDescs), 4);
    ip = itGetStruct(arg0);
    *(u32 *)(RMX_AT(ip, 0x0030, physics.vel_air.y)) = 0xC1A00000; /* -20.0F (MOVING_FALL_SPEED) */
    *(s32 *)(RMX_AT(ip, 0x0108, ga)) = 1;
    rmxYoungLinkDSPUpdateDirection(arg0);
    return 0;
}
