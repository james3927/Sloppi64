/* SRD twin of src/remix/callee/rmxPeachDSPGroundInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 02bf79c4a7e807c07a5281316578d7d9740e716aec9aeaef7d003bd83c12b99d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeachDSP.ground_initial_ (0x80583360), rmxPeachDSPGroundInitial from src/remix/verified/bs_017_peachdsp_ground_initial.c.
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
void rmxPeachDSPGroundInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    GObj *item;

    fp->motion_vars.flags.flag0 = 0;
    item = fp->item_gobj;
    if (item == NULL)
    {
        ftMainSetStatus(gobj, 0xE9, 0.0F, 1.0F, 0);
    }
    else if (itGetStruct(item)->kind == 0x4B)
    {
        ftCommonItemThrowSetStatus(gobj, 0x6E);
    }
}
