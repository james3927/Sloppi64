/* SRD twin of src/remix/callee/rmxWarioUSPChangeDirection.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7ca8ad3021ad977a343c26fecc1e43e0dbb4b32094efe839e5ea9fce4afdddc3
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WarioUSP.change_direction_ (0x805454C8), rmxWarioUSPChangeDirection from src/remix/verified/usp_change_direction.c.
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
void rmxWarioUSPChangeDirection(GObj *g) { rmxUSPChangeDirection(g); }
