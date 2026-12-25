/* SRD twin of pc/callee/rmxItemSkipItemSpawnGfxPickup.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 473872593e5e77c3f57e06eb87c02a1edf46043f9ff9dc2b966ececa06ac9a65
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.skip_item_spawn_gfx_._pickup (0x80453990), rmxItemSkipItemSpawnGfxPickup from src/remix/verified/rc_80453990_item_skip_item_spawn_gfx_pickup.c.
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
#ifdef PORT
#include <it/itremix/itremixpickupskip.h>
extern GObj *itRemixPickupGfxTail(Vec3f *pos);
#define PICKUP_SKIP() itRemixPickupSkipGfxIsActive()
#define PICKUP_CALL(pos) itRemixPickupGfxTail(pos)
#else
#include "rmx_n64.h"
#define PICKUP_SKIP() (*(u32 *)RMX_VS(0x804539BC, unused))
#define PICKUP_CALL(pos) RMX_CALL(0x80104458, GObj *(*)(Vec3f *))(pos)
#endif

GObj *rmxItemSkipItemSpawnGfxPickup(Vec3f *pos)
{
    if (PICKUP_SKIP() == 0)
    {
        return PICKUP_CALL(pos);
    }
    return NULL;
}
