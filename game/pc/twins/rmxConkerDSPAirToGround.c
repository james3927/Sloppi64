/* SRD twin of pc/callee/rmxConkerDSPAirToGround.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 463fab7ec688ad4d153bcb15a262b4b1154ea7cecc3c4ebc5044e177df9494b3
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.air_to_ground (0x80557C58), rmxConkerDSPAirToGround from src/remix/verified/bulk210_conkerdsp.c.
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
void rmxConkerDSPAirToGround(GObj * volatile gobj)
{
    FTStruct * volatile saved_fp = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    GObj *fighter;

    /* The fifth argument and saved fp retain the original 0x28-byte frame. */
    mpCommonSetFighterGround(saved_fp);
    fighter = gobj;
    ftMainSetStatus(fighter, 0xEC, *(f32 *)(RMX_AT(fighter, 0x78, anim_frame)), 1.0F, 2);
    (void)saved_fp;
}
