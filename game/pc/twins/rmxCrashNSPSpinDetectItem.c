/* SRD twin of src/remix/callee/rmxCrashNSPSpinDetectItem.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 2ea09a2c548fc0141471d7a3dcde47a355c5dec46d86ab9683e1c4c5af9b1214
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashNSP.spin_detect_item_ (0x8057FC58), rmxCrashNSPSpinDetectItem from src/remix/verified/mvp_crash_spin_detect_item.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
GObj *rmxCrashNSPSpinDetectItem(GObj *fighter_gobj)
{
    GObj *item_gobj = *(GObj **)RMX_DX(0x80046700, &gGCCommonLinks[4]);
    DObj *dobj;
    f32 fx;
    f32 fy;

    if (item_gobj == NULL)
    {
        return NULL;
    }

    dobj = *(DObj **)(RMX_AT(fighter_gobj, 0x74, obj));
    fx = *(f32 *)RMX_AT(dobj, 0x1C, translate.vec.f.x);
    fy = *(f32 *)RMX_AT(dobj, 0x20, translate.vec.f.y) + 300.0F;

    while (item_gobj != NULL)
    {
        ITStruct *ip = item_gobj->user_data.p;
#ifdef PORT
        if (ip->is_allow_pickup && (ip->weight == nITWeightLight))
#else
        if ((RMX_BR(s16, ip, 0x2CE) < 0) && ((RMX_BR(u8, ip, 0x2CE) & 1U) != 0))
#endif
        {
            f32 dx = fx - *(f32 *)RMX_AT(ip, 0x40, coll_data.pos_prev.x);
            f32 dy = fy - *(f32 *)RMX_AT(ip, 0x44, coll_data.pos_prev.y);
            if (dx < 0.0F)
            {
                dx = -dx;
            }
            if (dx <= 300.0F)
            {
                if (dy < 0.0F)
                {
                    dy = -dy;
                }
                if (dy <= 300.0F)
                {
                    return item_gobj;
                }
            }
        }
        item_gobj = *(GObj **)(RMX_AT(item_gobj, 4, link_next));
    }

    return NULL;
}
