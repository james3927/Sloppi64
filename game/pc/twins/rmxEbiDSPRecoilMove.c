/* SRD twin of src/remix/callee/rmxEbiDSPRecoilMove.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 0e9762271a29eacc052e38587c1cf3e0af827a68bf15b3d3edab28cf1baed186
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): EbiDSP.recoil_move_ (0x8057BD20), rmxEbiDSPRecoilMove from src/remix/verified/ebi_dsp_recoil_move.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH60_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <sys/objanim.h>
#include <sys/utils.h>
#include <PR/os.h>
#include <PR/gu.h>
#include <math.h>
#include "rmx.h"
extern void ftCommonStopCeilSetStatus(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH60_H_ */
void rmxEbiDSPRecoilMove(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Check for ceiling bonk contact */
    if (fp->coll_data.mask_curr & MAP_FLAG_CEIL)
    {
        ftCommonStopCeilSetStatus(fighter_gobj);
    }
    else
    {
        /* 2. No ceiling contact: permit aerial interrupts */
        ftCommonJumpProcInterrupt(fighter_gobj);
    }
}
