/* SRD twin of pc/callee/rmxConkerDSPGrenadeRestingCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 618c043e6a61ed86b8fb8064a56f4b53675e51367d46155876f3b034ec084d21
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.grenade_resting_collision_ (0x80557630), rmxConkerDSPGrenadeRestingCollision from src/remix/verified/bulk200_conker.c.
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
extern void rmxConkerDSPGrenadeBeginMain(GObj *volatile gobj);
#ifdef PORT
#include <it/itmap.h>
#endif
#include "rmx.h"
s32 rmxConkerDSPGrenadeRestingCollision(GObj *gobj)
{
    itMapCheckLRWallProcNoFloor(gobj, rmxConkerDSPGrenadeBeginMain);
    return 0;
}
