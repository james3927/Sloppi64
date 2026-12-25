/* SRD twin of src/remix/callee/rmxPeachUSPChangeDirection.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 8991f8285dcb47e247e88d55acab89bc8553b84e2bf0922fab5026611bb72736
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeachUSP.change_direction_ (0x805837BC), rmxPeachUSPChangeDirection from src/remix/verified/usp_change_direction.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
static void rmxUSPChangeDirection(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag1 == 2)
    {
        ftCaptainSpecialHiProcInterrupt(fighter_gobj);
    }
}
void rmxPeachUSPChangeDirection(GObj *g) { rmxUSPChangeDirection(g); }
