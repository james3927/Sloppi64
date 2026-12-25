/* SRD twin of src/remix/callee/rmxGfxClearOverrideTable.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a6bd73b8df910776bb64c13e1b4d7ba82207433c9e6d5c203a28d1d672e482b9
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GFXRoutine.port_override.clear_gfx_override_table_ (0x8050A100), rmxGfxClearOverrideTable from src/remix/verified/turbo_gfx_clear_override_table.c.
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
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
extern u32 rmxGfxOverrideTable[];
void rmxGfxClearOverrideTable(void)
{
    rmxGfxOverrideTable[0] = 0U;
    rmxGfxOverrideTable[1] = 0U;
    rmxGfxOverrideTable[2] = 0U;
    rmxGfxOverrideTable[3] = 0U;
}
