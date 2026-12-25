/* SRD twin of src/remix/callee/rmxDededeUSPCancelMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b8b4b2213d5404bcef47819d5040f5d16c7ec86e6a010d0566c7123ee7d92420
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeUSP.cancel_main_ (0x8056C9FC), rmxDededeUSPCancelMain from src/remix/verified/dedede_usp_cancel_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH37_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <it/itmain.h>
#include <it/item.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH37_H_ */
void rmxDededeUSPCancelMain(GObj *fighter_gobj)
{
    /* Check if cancel animation has completed (anim_frame <= 0.0F at offset 0x0078) */
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        /* Transition into Special Fall (action 0x3A) */
        ftCommonFallSpecialSetStatus(fighter_gobj, 1.0F, FALSE, TRUE, FALSE, 1.0F, FALSE);
    }
}
