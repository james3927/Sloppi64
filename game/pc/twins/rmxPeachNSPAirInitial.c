/* SRD twin of src/remix/callee/rmxPeachNSPAirInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7f4bd84a64532ff6889c222366e9cb4656292e75b61cc59b9b0e5d818f98712c
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): PeachNSP.air_initial_ (0x80583BE4), rmxPeachNSPAirInitial from src/remix/verified/bulk204_peach.c.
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
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
extern void ftLinkSpecialNProcStatus(GObj *gobj);
extern void PeachNSP_shield_clang_hit_(GObj *gobj); RMX_XL(PeachNSP_shield_clang_hit_, ftRemixPeachNSPShieldClangHit)
extern void PeachNSP_recoil_initial_(GObj *gobj); RMX_XL(PeachNSP_recoil_initial_, ftRemixPeachNSPRecoilInitial)
void rmxPeachNSPAirInitial(GObj *gobj)
{
    FTStruct *fp = (FTStruct *)*(void **)RMX_AT(gobj, 0x84, user_data.p);
    s32 status;
    volatile s32 stack_pad[4]; /* Retain the original 0x30-byte frame. */

    (void)stack_pad[0];
    if (RMX_AM(RMX_FP_S32, fp, 0x08, fkind) == 0x49)
    {
        status = 0xE0;
    }
    else
    {
        status = 0x1B3;
    }
    ftMainSetStatus(gobj, status, 0.0F, 1.0F, 0x20);
    ftMainPlayAnimEventsAll(gobj);
    ftLinkSpecialNProcStatus(gobj);
    fp = (FTStruct *)*(void **)RMX_AT(gobj, 0x84, user_data.p);
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;
    RMX_BC(u8, fp, 0x18D, ~0x07, (fp->is_absorb = 0, fp->absorb_lr = 0, fp->is_goto_attack100 = 0, fp->is_fastfall = 0));
    RMX_AM(RMX_FP_U32, fp, 0x4C, physics.vel_air.y) = 0x41F00000;
    *(void (**)(GObj *))RMX_AT(fp, 0x9F4, proc_shield) = PeachNSP_shield_clang_hit_;
    *(void (**)(GObj *))RMX_AT(fp, 0x9F8, proc_hit) = PeachNSP_recoil_initial_;
}
