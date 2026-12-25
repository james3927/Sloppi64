/* SRD twin of src/remix/callee/rmxEbiDSPAirInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b99e63e7f55d2cea6cf6612a6061817759b4d9b2e718fd9701b6433157c12378
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): EbiDSP.air_initial_ (0x8057B96C), rmxEbiDSPAirInitial from src/remix/verified/bulk044_ebidsp.c.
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
#ifndef RMX_FP_U8
#define RMX_FP_U8(fp, off) (*(u8 *)((u8 *)(fp) + (off)))
#endif
void rmxEbiDSPAirInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (RMX_AM(RMX_FP_S32, fp, 0x0AE0, passive_vars.samus.charge_recoil) == 0)
    {
        if (RMX_AM(RMX_FP_S32, fp, 0x0024, status_id) != 0xF2)
        {
            ftMainSetStatus(fighter_gobj, 0xF0, 0.0F, 1.0F, 8);
            ftMainPlayAnimEventsAll(fighter_gobj);

            fp = ftGetStruct(fighter_gobj);
            RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
            RMX_AM(RMX_FP_S32, fp, 0x0180, motion_vars.flags.flag1) = 0;
            RMX_AM(RMX_FP_S32, fp, 0x0184, motion_vars.flags.flag2) = 1;

            RMX_BC(u8, fp, 0x018D, ~7, (fp->is_absorb = 0, fp->absorb_lr = 0, fp->is_goto_attack100 = 0, fp->is_fastfall = 0));
        }
    }
}
