/* SRD twin of pc/callee/rmxConkerDSPGrenadeBlastZone.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 456569ff966e461c28dfc270b40930baf7723fa10956be7be82f552a1aa7f5d0
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.grenade_blast_zone_ (0x80557D10), rmxConkerDSPGrenadeBlastZone from src/remix/verified/bulk212_conkerdsp.c.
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#ifdef PORT
#include <stddef.h>
#include <it/itremix/itremixconkergrenadevars.h>
#endif
#include "rmx.h"
void rmxConkerDSPGrenadeBlastZone(GObj *arg0)
{
    ITStruct *t0;
    FTStruct *t1;

    t0 = *(void **)(RMX_AT(arg0, 0x0084, user_data.p));
    t1 = *(FTStruct **)RMX_SX(t0, 0x1C4, item_vars, offsetof(ITRemixConkerGrenadeVars, fp));
    RMX_FWM_GOBJ(RMX_FP_PTR, t1, 0x0ADC) = 0;
}
