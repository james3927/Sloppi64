/* SRD twin of src/remix/m6/rmxJapanBoomerangSfx.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: 71aef495f81164ec497a8765e69e21303822872a70061f4c880b5644f1a55138
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class C1): Japan.japanese_sfx_link_boomerang_collide_ (0x804E802C, 92 B), entered by jal from
// wpManagerMakeWeapon with the weapon in $s0 and $a0. It saves the weapon's halfword +0x156 and the owner word
// (a0 +8, then its +0x84 if nonzero) in its frame, calls 0x804E7F60 with $t2 = the parent's $t3 (that callee reads the
// frame), then restores the halfword, and leaves $t3 = the callee's $t2 (also stored to +0x146) and $t4 = the saved
// halfword. The call goes through a thunk at the fragment's depth (sp-48); the C writes the frame words.
// Retyped 12 Dec to the pointer-slot form: owner_gobj (+8), user_data (+0x84) and
// attack_coll.fgm_id (+0x146) are WPStruct/GObj fields; the frame is an array of rmxSlot (u32 on the N64, a pointer
// wide on PC, so the owner fits); the halfword +0x156 (the low half of attack_pos[0].pos_curr.x, which the callee
// clobbers on the N64) goes through RMX_F, bound on PC to a scratch the PC callee never touches.
// retype_check.py shows the IDO object identical to the gated one.
#include <PR/ultratypes.h>
#include <wp/weapon.h>

typedef s16 rmxWpHalf;   // weapon +0x156, saved and restored around the callee

#ifdef PORT
#include <stdint.h>
#include "rmx.h"
typedef uintptr_t rmxSlot;
extern s16 *srdJapanSavedHalf(void *wp);
#define RMX_F_BIND_rmxWpHalf_0x156(ptr) (*srdJapanSavedHalf(ptr))
#else
typedef u32 rmxSlot;
#define RMX_F(ptr, type, off) (*(type *)((u8 *)(ptr) + (off)))   // pc/include/rmx_n64.h's form
#endif

#define RMX_REG_A0 3
#define RMX_REG_A1 4
#define RMX_REG_A2 5
#define RMX_REG_A3 6
#define RMX_REG_T2 9
#define RMX_REG_T3 10
#define RMX_REG_T4 11

extern void rmxJapanBoomerangCall(u32, u32, u32, u32);   // 0x804E7F60, returns to 0x804E8060
extern u32 rmxShimRegs_rmxShim_JapanBoomerangSfx[];

void rmxJapanBoomerangSfx(WPStruct *wp, WPStruct *a0, rmxSlot *frame)
{
    u32 *regs = rmxShimRegs_rmxShim_JapanBoomerangSfx;
    GObj *owner;

    frame[5] = (s32)RMX_F(wp, rmxWpHalf, 0x156);
    owner = a0->owner_gobj;
    if (owner != NULL)
    {
        owner = owner->user_data.p;
    }
    frame[8] = (rmxSlot)owner;
    regs[RMX_REG_T4] = (u32)(rmxSlot)owner;
    regs[RMX_REG_T2] = regs[RMX_REG_T3];
    rmxJapanBoomerangCall(regs[RMX_REG_A0], regs[RMX_REG_A1], regs[RMX_REG_A2], regs[RMX_REG_A3]);
    regs[RMX_REG_T3] = regs[RMX_REG_T2];
    regs[RMX_REG_T4] = frame[5];
    RMX_F(wp, rmxWpHalf, 0x156) = frame[5];
    wp->attack_coll.fgm_id = regs[RMX_REG_T3];
}
