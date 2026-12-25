/* SRD twin of src/remix/callee/rmxDragonKingNSPDestroyBallObject.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3fa1c6e5f0ce12c63f94b25d515cffcfa7cceb4af7928cea8cd6fc3eb0bc7025
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DragonKingNSP.destroy_ball_object_ (0x8057DAC4), rmxDragonKingNSPDestroyBallObject from src/remix/verified/bulk040_dragonkingnsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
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
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifdef PORT
#include <ef/effect.h>
#endif
#include "rmx.h"
void rmxDragonKingNSPDestroyBallObject(GObj *effect_gobj)
{
    void *effect_data = RMX_AM(RMX_FP_PTR, effect_gobj, 0x0084, user_data.p);
    FTStruct *fp = RMX_AM(RMX_FP_PTR, ((EFStruct *)effect_data), 0x0004, fighter_gobj);
#ifdef PORT
    GObj *volatile saved_a0;
#else
    volatile s32 saved_a0;
#endif

    RMX_FWM_GOBJ(RMX_FP_PTR, fp, 0x0B20) = NULL;
    RMX_AM(RMX_FP_PTR, fp, 0x09EC, proc_damage) = NULL;

#ifdef PORT
    saved_a0 = effect_gobj;
#else
    saved_a0 = (s32)effect_gobj;
#endif

    efManagerSetPrevStructAlloc(effect_data);
#ifdef PORT
    gcEjectGObj(saved_a0);
#else
    gcEjectGObj((GObj *)saved_a0);
#endif
}
