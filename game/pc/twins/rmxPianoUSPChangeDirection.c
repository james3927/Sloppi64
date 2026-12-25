/* SRD twin of src/remix/callee/rmxPianoUSPChangeDirection.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 28761be7b5d1de8bf85086313a77ba1bada06495a4f6706caa36a05ba5f34357
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PianoUSP.change_direction_ (0x805519EC), rmxPianoUSPChangeDirection from src/remix/verified/usp_change_direction.c.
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
void rmxPianoUSPChangeDirection(GObj *g) { rmxUSPChangeDirection(g); }
