/* SRD twin of src/remix/callee/rmxDragonKingNSPGroundInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4af88fb2deba6f72db64d82715cf4f6ec6dfb7a503012b354063d3d3bc39d7e1
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): DragonKingNSP.ground_initial_ (0x8057D774), rmxDragonKingNSPGroundInitial from src/remix/verified/bulk040_dragonkingnsp.c.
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define fp ftGetStruct(fighter_gobj)
void rmxDragonKingNSPGroundInitial(GObj *fighter_gobj)
{
    ftMainSetStatus(fighter_gobj, 0xE4, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
    ftCaptainSpecialNInitStatusVars(fighter_gobj);
    *(s32 *)RMX_FW(s32, fp, 0x0B20) = 0;
}
#undef fp
