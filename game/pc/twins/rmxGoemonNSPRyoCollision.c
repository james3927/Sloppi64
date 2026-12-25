/* SRD twin of pc/callee/rmxGoemonNSPRyoCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 5ccb126716215700c63ada721e482061139fa2126fa1570e7d8ad1150889962e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.ryo_collision_ (0x80570FF8), rmxGoemonNSPRyoCollision from src/remix/verified/bulk061_goemonnsp.c.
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
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
extern s32 wpMapTestAllCheckCollEnd(GObj *gobj);
/* o32 leaves the last call's result in v0. Use an explicit return on PC.
 * The host adapter also covers effect allocation failure. */
#ifdef PORT
extern s32 rmxGoemonNSPDestroyOnMap(GObj *);
#define RYO_MAP_RESULT s32
#define RYO_MAP_HIT(g) return rmxGoemonNSPDestroyOnMap(g)
#define RYO_MAP_CLEAR return 0;
#else
extern s32 rmxGoemonNSPRyoDestruction(GObj *gobj);
#define RYO_MAP_RESULT void
#define RYO_MAP_HIT(g) rmxGoemonNSPRyoDestruction(g)
#define RYO_MAP_CLEAR
#endif
RYO_MAP_RESULT rmxGoemonNSPRyoCollision(GObj *gobj)
{
    if (wpMapTestAllCheckCollEnd(gobj) != 0)
    {
        RYO_MAP_HIT(gobj);
    }
    RYO_MAP_CLEAR
}
