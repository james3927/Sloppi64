/* SRD twin of pc/callee/rmxConkerDSPGrenadeDetectCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 5be3b0ef8c7359692459c6f0e5b39bb3940a63a65c69f967d8ada3fc24cb22ba
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.grenade_detect_collision_ (0x80557828), rmxConkerDSPGrenadeDetectCollision from src/remix/verified/bulk210_conkerdsp.c.
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifdef PORT
#include <mp/mpprocess.h>
#endif
#include "rmx.h"
sb32 rmxConkerDSPGrenadeDetectCollision(MPCollData *coll_data, GObj *item_gobj, u32 coll_flags)
{
    ITStruct * volatile ip = itGetStruct(item_gobj);
    DObj * volatile joint = DObjGetStruct(item_gobj);

    (void)ip;
    (void)joint;

    if (mpProcessCheckTestLWallCollisionAdjNew(coll_data) != FALSE)
    {
        mpProcessRunLWallCollisionAdjNew(coll_data);
    }
    if (mpProcessCheckTestRWallCollisionAdjNew(coll_data) != FALSE)
    {
        mpProcessRunRWallCollisionAdjNew(coll_data);
    }
    if (mpProcessCheckTestCeilCollisionAdjNew(coll_data) != FALSE)
    {
        mpProcessRunCeilCollisionAdjNew(coll_data);

        if (coll_data->mask_stat & MAP_FLAG_CEIL)
        {
            mpProcessRunCeilEdgeAdjust(coll_data);
        }
    }
    if (mpProcessRunFloorCollisionAdjNewNULL(coll_data) != FALSE)
    {
        mpProcessSetLandingFloor(coll_data);
    }
    if (coll_data->mask_curr & coll_flags)
    {
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}
