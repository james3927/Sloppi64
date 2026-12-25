/* SRD twin of pc/callee/rmxGoemonNSPAirToGround.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 39e617b1f48ad697199ef7d28581b97dacd2201e831b2886dbcccf159b711000
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.air_to_ground_ (0x80570BE8), rmxGoemonNSPAirToGround from src/remix/verified/bulk059_goemonnsp_p2.c.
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
void rmxGoemonNSPAirToGround(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);

    mpCommonSetFighterGround(fp);
    ftMainSetStatus(gobj, ((u16*)RMX_RA(0x80570D14))[fp->status_id - 0xEC], gobj->anim_frame, 1.0f, 0x802);
}
