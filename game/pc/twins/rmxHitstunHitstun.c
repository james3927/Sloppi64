/* SRD twin of src/remix/callee/rmxHitstunHitstun.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3234ed93e7d9d5ea492e7a1c99301e63ab69ac50649d3ead8494394917699ac7
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Hitstun.hitstun_ (0x80514E80), rmxHitstunHitstun from src/remix/verified/bulk066_hitstun.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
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
#include "rmx.h"
#ifdef PORT
#include <gm/gmremixtoggle.h>
#else
#define Global_match_info (*(u8 **)RMX_VS(0x800A50E8, gSCManagerBattleState))
#endif
extern s32 Toggles_entry_hitstun[];
f32 rmxHitstunHitstun(f32 knockback)
{
#ifdef PORT
    if (gmRemixToggleModeIsGuarded())
#else
    u8 mode = *Global_match_info;

    if (mode == 2 || mode == 5)
#endif
    {
        return knockback / 1.875F;
    }
#ifdef PORT
    if (gmRemixToggle(hitstun) != 0)
#else
    if (Toggles_entry_hitstun[1] != 0)
#endif
    {
        return knockback / 2.5F;
    }
    return knockback / 1.875F;
}
