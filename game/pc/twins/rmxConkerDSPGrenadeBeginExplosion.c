/* SRD twin of pc/callee/rmxConkerDSPGrenadeBeginExplosion.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e78ba65779fd984f7c899a287615ec23f0af04c4cdd9d1941e443d662ea9e021
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.grenade_begin_explosion_ (0x805577CC), rmxConkerDSPGrenadeBeginExplosion from src/remix/verified/bulk210_conkerdsp.c.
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
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifdef PORT
extern ITStatusDesc *srdBsrConkerGrenadeStates(void);
#endif
void rmxConkerDSPGrenadeBeginExplosion(GObj * volatile gobj)
{
    ITStruct *ip = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);

    /* Home gobj in its argument slot, retaining the original 0x18-byte frame. */
    RMX_BC(u8, ip, 0x340, 0xF0, (ip->event_id = 0));
    *(u16 *)RMX_AT(ip, 0x33E, multi) = 0;
    RMX_AM(RMX_FP_U32, ip, 0x114, attack_coll.throw_mul) = 0x3F800000;
    RMX_AM(RMX_FP_S32, ip, 0x140, attack_coll.knockback_scale) = 70;
    RMX_AM(RMX_FP_S32, ip, 0x148, attack_coll.knockback_base) = 50;
    RMX_CF(0x805576A8, void (*)(GObj *), itRemixConkerGrenadeExplosionAttackEvent)(gobj);
    itMainSetStatus(gobj, (ITStatusDesc *)RMX_DX(0x80557AD4, srdBsrConkerGrenadeStates()), 2);
}
