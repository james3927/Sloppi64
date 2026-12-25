/* SRD twin of src/remix/callee/rmxPeppyDSPDetonateMainAir.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 50f82305c252f75fe8b2a8ede4c9297cff58e72b0f3daaa43f80e30001d4fd3e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeppyDSP.detonate_main_air (0x80574DC4), rmxPeppyDSPDetonateMainAir from src/remix/verified/dedede_peppy_nsp_dsp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH7_H_
#include <ft/fighter.h>
#include "rmx.h"
extern void ftAnimEndSetFall(GObj *fighter_gobj);
void rmxPeppyDSPDetonateCheck(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH7_H_ */
void rmxPeppyDSPDetonateMainAir(GObj *fighter_gobj)
{
    volatile s32 frame_pad[2];   /* the asm frame is 0x20 (IDO alone gives 0x18); callees run below it */

    frame_pad[0] = 0;
    rmxPeppyDSPDetonateCheck(fighter_gobj);
    ftAnimEndSetFall(fighter_gobj);
}
