/* SRD twin of src/remix/callee/rmxMarthUSPChangeDirection.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 5a5549baea1501e7ab4f0ec7c94bdbedffa16c40ad1f168a8e626fc93d863fc6
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarthUSP.change_direction_ (0x8055C784), rmxMarthUSPChangeDirection from src/remix/verified/marth_marina_usp_change_direction.c.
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
void rmxMarthUSPChangeDirection(GObj *g) { rmxUSPChangeDirection(g); }
