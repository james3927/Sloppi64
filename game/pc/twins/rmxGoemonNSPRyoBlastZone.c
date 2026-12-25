/* SRD twin of pc/callee/rmxGoemonNSPRyoBlastZone.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a341e27c1daa93317798245d05236ceb36f96ecbdd9f40f5245c4e2ff06ae2df
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.ryo_blast_zone_ (0x805710E8), rmxGoemonNSPRyoBlastZone from src/remix/verified/bulk061_goemonnsp.c.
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
#include <wp/weapon.h>
#ifdef PORT
#include <ft/ftremix/goemon/ftremixgoemonryo.h>
#define RYO_VARS(wp) ((FTRemixGoemonRyoVars *)&((WPStruct *)(wp))->weapon_vars)
#else
#define RYO_VARS(wp) (wp)
#endif
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
s32 rmxGoemonNSPRyoBlastZone(GObj *gobj)
{
    void *sp = RMX_AM(RMX_FP_PTR, (GObj *)gobj, 0x84, user_data.p);
    void *eff = RMX_AM(RMX_FP_PTR, RYO_VARS(sp), 0x1B8, linked_gobj);

    if (eff != NULL)
    {
        void *eff_sp = RMX_AM(RMX_FP_PTR, (GObj *)eff, 0x84, user_data.p);

        RMX_AM(RMX_FP_S32, RYO_VARS(eff_sp), 0x1B4, charge_flag) = 1;
    }
    return 1;
}
