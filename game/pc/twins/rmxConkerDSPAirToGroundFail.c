/* SRD twin of pc/callee/rmxConkerDSPAirToGroundFail.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 05a85476c81207305ac772b2f017c4ef632a1f5d1729263b681547f3dbe139a8
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.air_to_ground_fail (0x80557CC8), rmxConkerDSPAirToGroundFail from src/remix/verified/bulk210_conkerdsp.c.
#ifndef PORT
#include "rmx_n64.h"
#endif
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
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxConkerDSPAirToGroundFail(GObj * volatile gobj)
{
    FTStruct * volatile saved_fp = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    GObj *fighter;

    /* The fifth argument is the word 2 stored at 0x10(sp). */
    mpCommonSetFighterGround(saved_fp);
    fighter = gobj;
    ftMainSetStatus(fighter, 0xEF, *(f32 *)(RMX_AT(fighter, 0x78, anim_frame)), 1.0F, 2);
    (void)saved_fp;
}
