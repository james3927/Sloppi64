/* SRD twin of src/remix/m6/rmxStaminaEggCrash.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: f17d95f545812161e7c9ea115c00bf6b44890068e6eda170ba03835acb4137e4
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class C1): Stamina.egg_crash_prevent (0x8050DC00, 112 B), entered by j from
// ftCommonDeadInitStatusVars with the fighter in $s0 and a value in $t6. It stores $t6 to fp +0xB18 (the displaced
// line) unless this is a VS battle (scene 22) on Stamina rules (0x800A4D0B == 5) with the fighter in status 178,
// then calls 0x800D9444 with the parent's registers ($t0-$t2 restored first) and goes on at 0x8013C13C with $ra at
// its own return site. The call goes through a thunk at the fragment's entry depth; $ra comes back in the image.
// Retyped 12 Dec from raw offsets (+0x24 status_id, +0xB18 status_vars.common.dead.wait) to FTStruct:
// retype_check.py shows the IDO object identical to the gated one.
#include <PR/ultratypes.h>
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_REG_A0 3
#define RMX_REG_A1 4
#define RMX_REG_A2 5
#define RMX_REG_A3 6
#define RMX_REG_RA 17

extern void rmxStaminaEggCrashCall(u32, u32, u32, u32);   // 0x800D9444, returns to 0x8050DC68
extern u32 rmxShimRegs_rmxShim_StaminaEggCrash[];
extern u8 rmxSceneCurrByte;   // 0x800A4AD0
extern u8 rmxVSBattleByte;    // 0x800A4D0B

void rmxStaminaEggCrash(FTStruct *fp, u32 t6)
{
    u32 *regs = rmxShimRegs_rmxShim_StaminaEggCrash;

    if ((rmxSceneCurrByte != 22) || (rmxVSBattleByte != 5) || (fp->status_id != 178))
    {
        fp->status_vars.common.dead.wait = t6;
    }
    rmxStaminaEggCrashCall(regs[RMX_REG_A0], regs[RMX_REG_A1], regs[RMX_REG_A2], regs[RMX_REG_A3]);
    regs[RMX_REG_RA] = 0x8050DC68;
}
