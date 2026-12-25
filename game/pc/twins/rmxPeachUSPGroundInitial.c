/* SRD twin of src/remix/callee/rmxPeachUSPGroundInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 9eb844ccd1bcc9c4a25ec0a79050af0580b1ccd1d00e0dc30a7327cb53940c1d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeachUSP.ground_initial_ (0x805835B4), rmxPeachUSPGroundInitial from src/remix/verified/bs_032_peachusp_ground_initial.c.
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
void rmxPeachUSPGroundInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);

    ftMainSetStatus(gobj, 0xE3, 0.0F, 1.0F, 0x20);
    ftMainPlayAnimEventsAll(gobj);

    fp->motion_vars.flags.flag0 = 0;
    fp->motion_vars.flags.flag1 = 0;
    fp->motion_vars.flags.flag2 = 1;
}
