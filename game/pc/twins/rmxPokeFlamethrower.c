/* SRD twin of src/remix/m6/rmxPokeFlamethrower.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: 30fde59cbbbbf268fdaae5c0d7752dee49dfd4dcab9bd7f69fea02f4d76328de
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class C1): PokemonAnnouncer.flamethrower_announcement_ (0x80510890, 132 B), a register-convention
// callee ($ra restored). If PokemonAnnouncer.toggle_announcer_ returns nonzero it restores $v0 and returns. Otherwise it
// saves $a0-$a3, $v1, $t6 as that call left them ($a1 over the $v0 slot), calls
// announcer_main_(3, 1, flamethrower_call), plays the sound in $v1 with func_800269C0 unless that returned nonzero,
// and reloads the saved registers; $v0 comes back as the saved $a1. The calls go through thunks at the fragment's
// stack depth (sp-48); register values flow through the register image.
#include <PR/ultratypes.h>
#include "rmx.h"

#define RMX_REG_V0 1
#define RMX_REG_V1 2
#define RMX_REG_A0 3
#define RMX_REG_A1 4
#define RMX_REG_A2 5
#define RMX_REG_A3 6
#define RMX_REG_T6 13

extern s32 rmxPokeFlameToggle(u32, u32, u32, u32);   // PokemonAnnouncer.toggle_announcer_, returns to 0x805108A4
extern s32 rmxPokeFlameMain(u32, u32, u32, u32);     // PokemonAnnouncer.announcer_main_, returns to 0x805108D8
extern void rmxPokeFlamePlay(u32, u32, u32, u32);    // func_800269C0, returns to 0x805108E8
extern u32 rmxShimRegs_rmxShim_PokeFlamethrower[];
extern u8 rmxPokeFlamethrowerCall[];                 // PokemonAnnouncer.flamethrower_call

void rmxPokeFlamethrower(u32 *frame)
{
    u32 *regs = rmxShimRegs_rmxShim_PokeFlamethrower;
    u32 v0 = regs[RMX_REG_V0];

    if (rmxPokeFlameToggle(regs[RMX_REG_A0], regs[RMX_REG_A1], regs[RMX_REG_A2], regs[RMX_REG_A3]) != 0)
    {
        regs[RMX_REG_V0] = v0;
        return;
    }
    frame[2] = regs[RMX_REG_A0];
    frame[3] = regs[RMX_REG_A1];
    frame[4] = regs[RMX_REG_A2];
    frame[5] = regs[RMX_REG_A3];
    frame[6] = regs[RMX_REG_V1];
    frame[7] = regs[RMX_REG_T6];
    regs[RMX_REG_A0] = 3;
    regs[RMX_REG_A1] = 1;
#ifdef PORT
    /* The PC thunk selects its own table and ignores the N64 address in a2. */
    regs[RMX_REG_A2] = 0;
    if (rmxPokeFlameMain(3, 1, regs[RMX_REG_A2], regs[RMX_REG_A3]) == 0)
#else
    regs[RMX_REG_A2] = (u32)rmxPokeFlamethrowerCall;
    if (rmxPokeFlameMain(3, 1, (u32)rmxPokeFlamethrowerCall, regs[RMX_REG_A3]) == 0)
#endif
    {
        regs[RMX_REG_A0] = regs[RMX_REG_V1];
        rmxPokeFlamePlay(regs[RMX_REG_V1], regs[RMX_REG_A1], regs[RMX_REG_A2], regs[RMX_REG_A3]);
    }
    regs[RMX_REG_A0] = frame[2];
    regs[RMX_REG_A1] = frame[3];
    regs[RMX_REG_A2] = frame[4];
    regs[RMX_REG_A3] = frame[5];
    regs[RMX_REG_V1] = frame[6];
    regs[RMX_REG_T6] = frame[7];
    regs[RMX_REG_V0] = frame[3];
}
