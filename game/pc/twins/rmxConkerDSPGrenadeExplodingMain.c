/* SRD twin of pc/callee/rmxConkerDSPGrenadeExplodingMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: fda4175f933a5e09cefeda6f9e210f736b1807278cc91ae9a3a68e7ca8a3cd80
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.grenade_exploding_main_ (0x80557658), rmxConkerDSPGrenadeExplodingMain from src/remix/verified/bulk200_conker.c.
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
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
extern void grenade_explosion_hitboxes_(GObj *gobj); RMX_XL(grenade_explosion_hitboxes_, itRemixConkerGrenadeExplosionAttackEvent)
#ifdef PORT
#include <stddef.h>
#include <it/itremix/itremixconkergrenadevars.h>
#endif
s32 rmxConkerDSPGrenadeExplodingMain(GObj *gobj)
{
    ITStruct *ip = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    ITStruct *volatile ip_slots[1];
    FTStruct *fp;
    s32 timer;

    /* Keep both the callee-saved item pointer and its stack copy, reserving
     * local space toward the original 0x28-byte frame. */
    ip_slots[0] = ip;
    grenade_explosion_hitboxes_(gobj);
    timer = *(u16 *)(RMX_AT(ip, 0x33E, multi)) + 1;
    *(u16 *)(RMX_AT(ip, 0x33E, multi)) = (u16)timer;
    if (timer == 6)
    {
        fp = *(FTStruct **)RMX_SX(ip_slots[0], 0x1C4, item_vars, offsetof(ITRemixConkerGrenadeVars, fp));
        RMX_FWM_GOBJ(RMX_FP_S32, fp, 0xADC) = 0;
        return 1;
    }
    return 0;
}
