/* SRD twin of src/remix/m6/rmxFireballBounceEffect.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: dfc77a5919cc26bf22a27567704cd1c378a723df27daa81b075abb4c6fd0db62
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class C1): Fireball.bounce_effect_ (0x805368FC, 124 B), entered from the fireball bounce code with
// the weapon struct in $v0; it leaves by j 0x801686A8 with $t0/$t1 restored and $ra at the return site of the one call
// it made. The effect depends on the weapon: kind (+0x10C) 4 or 3 calls func_800FF048, else id (+0xC) 33 plays sound
// 0x506 (func_800269C0), else func_80102DEC. Each call goes through a thunk with the fragment's registers ($t0/$t1 as
// the fragment set them before its jal) and stack depth (sp-16).
// Retyped 12 Dec from raw offsets (+0x10C attack_coll.element, +0xC kind) to WPStruct: retype_check.py
// shows the IDO object identical to the gated one. On PC the thunks are context thunks.
#include <PR/ultratypes.h>
#include <wp/weapon.h>
#include "rmx.h"

#define RMX_REG_T0 7
#define RMX_REG_T1 8
#define RMX_REG_RA 17

extern void rmxFireballEffectD(u32 a0, u32 a1, u32 a2, u32 a3);    // func_80102DEC, returns to 0x80536934
extern void rmxFireballSfx(u32 a0, u32 a1, u32 a2, u32 a3);        // func_800269C0, returns to 0x80536944
extern void rmxFireballEffectA(u32 a0, u32 a1, u32 a2, u32 a3);    // func_800FF048, returns to 0x80536954
extern void rmxFireballEffectB(u32 a0, u32 a1, u32 a2, u32 a3);    // func_800FF048, returns to 0x80536964
extern u32 rmxShimRegs_rmxShim_FireballBounceEffect[];

void rmxFireballBounceEffect(u32 a0, u32 a1, u32 a2, u32 a3, WPStruct *wp)
{
    u32 *regs = rmxShimRegs_rmxShim_FireballBounceEffect;
    s32 kind = wp->attack_coll.element;
    s32 id;

    regs[RMX_REG_T1] = 3;
    if (kind == 4)
    {
        regs[RMX_REG_T0] = kind;
        rmxFireballEffectA(a0, a1, a2, a3);
        regs[RMX_REG_RA] = 0x80536954;
        return;
    }
    id = wp->kind;
    regs[RMX_REG_T0] = id;
    if (kind == 3)
    {
        rmxFireballEffectB(a0, a1, a2, a3);
        regs[RMX_REG_RA] = 0x80536964;
        return;
    }
    regs[RMX_REG_T1] = 33;
    if (id == 33)
    {
        rmxFireballSfx(0x506, a1, a2, a3);
        regs[RMX_REG_RA] = 0x80536944;
        return;
    }
    rmxFireballEffectD(a0, a1, a2, a3);
    regs[RMX_REG_RA] = 0x80536934;
}
