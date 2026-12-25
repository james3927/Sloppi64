/* SRD twin of pc/callee/rmxItemWaddleDeeGroundMoveInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3723cea968af56e2627d225306d72c76062e4eb9257e407793d4c6e9cd3ad418
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): Item.WaddleDee.ground_move_initial (0x8044C400), rmxItemWaddleDeeGroundMoveInitial from src/remix/verified/b2_115_item_ground_move_initial.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#define RMX_IT_S32(ip, off) (*(s32 *)((u8 *)(ip) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#ifdef PORT
#include <it/itremix/itremixwaddledee.h>
#include <it/itmap.h>
#include <mp/mpprocess.h>
#include <gm/gmcollision.h>
#include <stddef.h>
#endif
#include "rmx.h"
void rmxItemWaddleDeeGroundMoveInitial(GObj *item_gobj, u8 lr)
{
#ifdef PORT
    ITStruct *ip = itGetStruct(item_gobj);
    DObj *dobj = DObjGetStruct(item_gobj);
#else
    u8 *ip = *(u8 **)(RMX_AT(item_gobj, 0x84, user_data.p));
    u8 *dobj = *(u8 **)(RMX_AT(item_gobj, 0x74, obj));
    u32 base = *(u32 *)(*(u8 **)(ip + 0x2D4)) - 0x33F8U;
#endif

    if (lr != 0)
    {
        RMX_AM(RMX_IT_S32, ip, 0x24, lr) = 1;
        *(f32 *)RMX_AT(ip, 0x2C, physics.vel_air.x) = 15.0F;
#ifdef PORT
        dobj->dv = itGetPData(ip, 0x33F8, 0x3310);
#else
        *(u32 *)(dobj + 0x50) = base + 0x3310U;
#endif
    }
    else
    {
        RMX_AM(RMX_IT_S32, ip, 0x24, lr) = -1;
        *(f32 *)RMX_AT(ip, 0x2C, physics.vel_air.x) = -15.0F;
#ifdef PORT
        dobj->dv = itGetPData(ip, 0x33F8, 0x34C0);
#else
        *(u32 *)(dobj + 0x50) = base + 0x34C0U;
#endif
    }
}
