/* SRD twin of pc/callee/rmxConkerDSPGrenadeBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: bf830256353090225f1e98de8060301d3d8d8bef68e422ae74997740d4437278
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.grenade_begin_main_ (0x805576BC), rmxConkerDSPGrenadeBeginMain from src/remix/verified/bulk200_conker.c.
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
void rmxConkerDSPGrenadeBeginMain(GObj *volatile gobj)
{
    ITStruct *ip = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);

    /* The volatile parameter keeps gobj in its home slot for the 0x18 frame. */
    RMX_AM(RMX_IT_S32, ip, 0x10C, attack_coll.attack_state) = 1;
    itMapSetAir(ip);
    itLinkBombCommonSetHitStatusNormal(gobj);
    itMainSetStatus(gobj, grenade_item_states, 0);
}
