/* SRD twin of pc/callee/rmxFuncRemix02c539d4.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 79ef0f143ca02a76da0926270c8e62afdec71344324f2806d554161de64ce99f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.skip_item_pickup_sound_ + 0x14 (0x804539D4), rmxFuncRemix02c539d4 from src/remix/verified/rc_804539d4_func_remix_02c539d4.c.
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
#define PICKUP_CALL(sfx_id) func_800269C0_275C0((u16)sfx_id)
#else
#include "rmx_n64.h"
#define PICKUP_CALL(sfx_id) RMX_CALL(0x800269C0, void (*)(u32))(sfx_id)
#endif
#include "rmx.h"

void rmxFuncRemix02c539d4(u32 sfx_id)
{
    PICKUP_CALL(sfx_id);
}
