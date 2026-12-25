/* SRD twin of pc/callee/rmxFuncRemix02c539a0.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f8dcb4b19fe49f187ba29279fde352067dd9e502b450d0da2d182aa254d19e66
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.skip_item_spawn_gfx_._pickup + 0x10 (0x804539A0), rmxFuncRemix02c539a0 from src/remix/verified/rc_804539a0_func_remix_02c539a0.c.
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
#define PICKUP_CALL(pos) efManagerItemGetSwirlProcUpdate(pos)
#else
#include "rmx_n64.h"
#define PICKUP_CALL(pos) RMX_CALL(0x80104458, GObj *(*)(Vec3f *))(pos)
#endif
#include "rmx.h"

GObj *rmxFuncRemix02c539a0(Vec3f *pos)
{
    /* efManagerItemGetSwirlProcUpdate (0x80104458): pos and the returned GObj pass straight through, as in the asm. */
    return PICKUP_CALL(pos);
}
