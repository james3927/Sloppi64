/* SRD twin of src/remix/callee/rmxDragonKingNSPKirbyGroundBeginInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 2cb51588020c9b8b8fb2e2257a8c4aae80628dcb23f9ebb72d05d034a4fcd9d6
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DragonKingNSP.kirby_ground_begin_initial_ (0x8057D804), rmxDragonKingNSPKirbyGroundBeginInitial from src/remix/verified/bulk266_dragonkingnsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
extern void ftMainPlayAnimEventsAll(GObj *fighter_gobj);
extern void ftKirbyCopyCaptainSpecialNInitStatusVars(GObj *fighter_gobj);
void rmxDragonKingNSPKirbyGroundBeginInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    ftMainSetStatus(fighter_gobj, 0x1AB, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
    ftKirbyCopyCaptainSpecialNInitStatusVars(fighter_gobj);
    fp = ftGetStruct(fighter_gobj);
    RMX_FWM_GOBJ(RMX_FP_S32, fp, 0xB20) = 0;
}
