/* SRD twin of src/remix/callee/rmxPianoDSPGroundBeginInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c25f64969f6d3824c07f0342f4fe3bffbbe9d65f4d38cd7b180e48c74c59d672
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): PianoDSP.ground_begin_initial_ (0x80551CCC), rmxPianoDSPGroundBeginInitial from src/remix/verified/bulk112_pianodsp.c.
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
extern void ftNessSpecialLw_InitStatusVars(GObj *fighter_gobj);
#define fp ftGetStruct(fighter_gobj)
void rmxPianoDSPGroundBeginInitial(GObj *fighter_gobj)
{
    ftMainSetStatus(fighter_gobj, 0xE5, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
    ftNessSpecialLw_InitStatusVars(fighter_gobj);
    RMX_AM(RMX_FP_S32, fp, 0x0180, motion_vars.flags.flag1) = 0;
}
#undef fp
