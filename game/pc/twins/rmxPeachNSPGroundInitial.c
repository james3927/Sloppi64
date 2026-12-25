/* SRD twin of src/remix/callee/rmxPeachNSPGroundInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 053340029d09cc4ce2dbce17738a58f8e5bc1c5d487adaf203bbc3ee0bdaf1b5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): PeachNSP.ground_initial_ (0x80583B68), rmxPeachNSPGroundInitial from src/remix/verified/bulk204_peach.c.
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
extern void ftLinkSpecialNProcStatus(GObj *gobj);
extern void PeachNSP_shield_clang_hit_(GObj *gobj); RMX_XL(PeachNSP_shield_clang_hit_, ftRemixPeachNSPShieldClangHit)
extern void PeachNSP_recoil_initial_(GObj *gobj); RMX_XL(PeachNSP_recoil_initial_, ftRemixPeachNSPRecoilInitial)
void rmxPeachNSPGroundInitial(GObj *gobj)
{
    FTStruct *fp = (FTStruct *)*(void **)RMX_AT(gobj, 0x84, user_data.p);
    s32 status;
    volatile s32 stack_pad[4]; /* Retain the original 0x30-byte frame. */

    (void)stack_pad[0];
    if (RMX_AM(RMX_FP_S32, fp, 0x08, fkind) == 0x49)
    {
        status = 0xDF;
    }
    else
    {
        status = 0x1B2;
    }
    ftMainSetStatus(gobj, status, 0.0F, 1.0F, 0x20);
    ftMainPlayAnimEventsAll(gobj);
    ftLinkSpecialNProcStatus(gobj);
    fp = (FTStruct *)*(void **)RMX_AT(gobj, 0x84, user_data.p);
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;
    *(void (**)(GObj *))RMX_AT(fp, 0x9F4, proc_shield) = PeachNSP_shield_clang_hit_;
    *(void (**)(GObj *))RMX_AT(fp, 0x9F8, proc_hit) = PeachNSP_recoil_initial_;
}
