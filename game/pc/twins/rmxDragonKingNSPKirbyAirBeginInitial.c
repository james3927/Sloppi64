/* SRD twin of src/remix/callee/rmxDragonKingNSPKirbyAirBeginInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4faee5c2067691d82401b664b1ea3057815cd387b8557fc41891fe3852a28a3f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): DragonKingNSP.kirby_air_begin_initial_ (0x8057D84C), rmxDragonKingNSPKirbyAirBeginInitial from src/remix/verified/bs_014_dragonkingnsp_kirby_air_begin_initial.c.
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
extern void ftKirbyCopyCaptainSpecialNInitStatusVars(GObj *);
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
void rmxDragonKingNSPKirbyAirBeginInitial(GObj *gobj)
{
    ftMainSetStatus(gobj, 0x1AC, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    ftKirbyCopyCaptainSpecialNInitStatusVars(gobj);
    RMX_FWM_GOBJ(RMX_FP_PTR, ftGetStruct(gobj), 0xB20) = NULL;
}
