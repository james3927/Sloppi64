/* SRD twin of pc/callee/rmxItemTurnipThrowCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 2ca09c96f01a1ddfa8c9539410fbb87bfbae514efdab37d1b316fa747b9ee3d8
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.Turnip.throw_collision_ (0x80451030), rmxItemTurnipThrowCollision from src/remix/verified/rc_80451030_item_turnip_throw_collision.c.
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
#ifdef PORT
#include <it/itmap.h>
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
s32 rmxItemTurnipThrowCollision(GObj *item_gobj) {
    s32 var_v0;

    var_v0 = RMX_CF(0x801737B8, s32 (*)(GObj *, u32), itMapTestAllCollisionFlag)(item_gobj, 0xC21);
    if (var_v0 != 0) {
        var_v0 = 1;
    }
    return var_v0;
}
