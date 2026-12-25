/* SRD twin of src/remix/m6/rmxLVoiceSfx.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: 825ae2eb3fbe53960595d62042aa4b862c85442a5c33af30a2d3dda092bad658
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class B): Command.L_voice_sfx (0x80470214, 72 B), a moveset-command callee with the fighter struct in
// $s2 and the command in $v0. The voice id is the halfword at command +2, or +6 when the fighter's halfwords +0x1BA and
// +0x1BC share a bit; it calls func_800E80F0(fp, id) and returns with $t8 = 8. The call goes through the thunk
// rmxLVoiceSfxCall; the registers the fragment sets before the jal ($t0, $t1, $t7) go into the register image the
// thunk loads.
#include <PR/ultratypes.h>
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_REG_T0 7
#define RMX_REG_T1 8
#define RMX_REG_T7 14

extern void rmxLVoiceSfxCall(void *fp, s32 id);   // thunk to func_800E80F0
extern u32 rmxShimRegs_rmxShim_LVoiceSfx[];

void rmxLVoiceSfx(FTStruct *fp, u32 *cmd)
{
    u32 *regs = rmxShimRegs_rmxShim_LVoiceSfx;
    s32 t0 = (s16)fp->input.button_mask_l;
    s32 t1 = (s16)fp->input.pl.button_hold & t0;
    s32 id = (s16)cmd[0];

    if (t1 != 0)
    {
        id = (s16)cmd[1];
    }
    regs[RMX_REG_T0] = t0;
    regs[RMX_REG_T1] = t1;
    regs[RMX_REG_T7] = id;
    rmxLVoiceSfxCall(fp, id);
}
