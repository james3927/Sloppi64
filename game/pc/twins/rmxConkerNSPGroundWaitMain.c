/* SRD twin of src/remix/callee/rmxConkerNSPGroundWaitMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3f9a6c54299c0cbef6890f9a2b90489425703d0df238e15cfd8dde701444d0c4
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerNSP.ground_wait_main_ (0x80556A88), rmxConkerNSPGroundWaitMain from src/remix/verified/conker_nsp_wait_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH10_H_
#include <ft/fighter.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftparam.h>
#include "rmx.h"
#define IN_BUTTON_B     0x4000
extern void rmxConkerNSPGroundEndInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH10_H_ */
void rmxConkerNSPGroundWaitMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Continue holding while B button remains held */
    if ((fp->input.pl.button_hold & IN_BUTTON_B) != 0)
    {
        return;
    }

    /* B button was released: release slingshot shot on ground */
    rmxConkerNSPGroundEndInitial(fighter_gobj);
}
