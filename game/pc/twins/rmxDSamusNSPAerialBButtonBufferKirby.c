/* SRD twin of src/remix/callee/rmxDSamusNSPAerialBButtonBufferKirby.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 1d2dbdaa4f9576682d7753a917a0bc41c3ee3eeef73f6891f0c71ee7cf3a29b0
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DSamusNSP.aerial_b_button_buffer_kirby (0x8054798C), rmxDSamusNSPAerialBButtonBufferKirby from src/remix/verified/dsamus_nsp_aerial_b_button_buffer_kirby.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH57_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftkirby/ftkirby.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ef/efmanager.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define KIRBY_HAT_DSAMUS                        0x13 /* 19: Dark Samus hat ID (KirbyHats.asm:405) */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH57_H_ */
void rmxDSamusNSPAerialBButtonBufferKirby(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check if Kirby is wearing the Dark Samus copy hat (byte load at 0x980) */
    if (*(s8 *)(RMX_AT(fp, 0x980, modelpart_status[2].modelpart_id_base)) == KIRBY_HAT_DSAMUS)
    {
        ftSamusSpecialNStartProcInterrupt(fighter_gobj);
    }
}
