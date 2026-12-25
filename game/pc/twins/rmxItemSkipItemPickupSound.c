/* SRD twin of pc/callee/rmxItemSkipItemPickupSound.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 31c57a1eaf3e043fe1a478dd49254f9ca3a8d68b201bf37d1991d3839bea1427
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.skip_item_pickup_sound_ (0x804539C0), rmxItemSkipItemPickupSound from src/remix/verified/rc_804539c0_item_skip_item_pickup_sound.c.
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
extern void itRemixPickupSoundTail(u32 sfx_id);
#define PICKUP_SKIP() itRemixPickupSkipSoundIsActive()
#define PICKUP_CALL(sfx_id) itRemixPickupSoundTail(sfx_id)
#else
#include "rmx_n64.h"
#define PICKUP_SKIP() (*(u32 *)RMX_VS(0x804539F4, unused))
#define PICKUP_CALL(sfx_id) RMX_CALL(0x800269C0, void (*)(u32))(sfx_id)
#endif

void rmxItemSkipItemPickupSound(u32 sfx_id)
{
    if (PICKUP_SKIP() == 0)
    {
        PICKUP_CALL(sfx_id);
    }
}
