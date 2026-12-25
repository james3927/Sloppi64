/* SRD twin of src/remix/m6/rmxPokeKoSounds.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: f3fb68b193680d3414528db0431ccd845705d212419376abbc04093d22c9d7bc
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class C1): PokemonAnnouncer.pokemon_ko_sounds_ (0x8050FF28, 124 B), a register-convention callee
// ($v0 and $ra restored). If PokemonAnnouncer.toggle_announcer_ returns nonzero it does nothing more. Otherwise it saves
// $a0-$a3, $v1, $t8, $t9, $t6 as that call left them (frame words), calls announcer_main_(1), plays the sound in $v1
// with func_800269C0 and reloads the saved registers. The calls go through thunks at the fragment's stack depth
// (sp-48); register values flow through the register image.
#include <PR/ultratypes.h>
#include "rmx.h"

#define RMX_REG_V0 1
#define RMX_REG_V1 2
#define RMX_REG_A0 3
#define RMX_REG_A1 4
#define RMX_REG_A2 5
#define RMX_REG_A3 6
#define RMX_REG_T6 13
#define RMX_REG_T8 15
#define RMX_REG_T9 16

extern s32 rmxPokeKoToggle(u32, u32, u32, u32);   // PokemonAnnouncer.toggle_announcer_, returns to 0x8050FF38
extern s32 rmxPokeKoMain(u32, u32, u32, u32);     // PokemonAnnouncer.announcer_main_, returns to 0x8050FF68
extern void rmxPokeKoPlay(u32, u32, u32, u32);    // func_800269C0, returns to 0x8050FF70
extern u32 rmxShimRegs_rmxShim_PokeKoSounds[];

void rmxPokeKoSounds(u32 *frame)
{
    u32 *regs = rmxShimRegs_rmxShim_PokeKoSounds;
    u32 v0 = regs[RMX_REG_V0];   // saved in the first jal's delay slot, reloaded at the end

    if (rmxPokeKoToggle(regs[RMX_REG_A0], regs[RMX_REG_A1], regs[RMX_REG_A2], regs[RMX_REG_A3]) != 0)
    {
        regs[RMX_REG_V0] = v0;
        return;
    }
    frame[1] = regs[RMX_REG_A0];
    frame[2] = regs[RMX_REG_A1];
    frame[3] = regs[RMX_REG_A2];
    frame[4] = regs[RMX_REG_A3];
    frame[6] = regs[RMX_REG_V1];
    frame[7] = regs[RMX_REG_T8];
    frame[9] = regs[RMX_REG_T9];
    frame[10] = regs[RMX_REG_T6];
    regs[RMX_REG_A0] = 1;
    rmxPokeKoMain(1, regs[RMX_REG_A1], regs[RMX_REG_A2], regs[RMX_REG_A3]);
    regs[RMX_REG_A0] = regs[RMX_REG_V1];
    rmxPokeKoPlay(regs[RMX_REG_V1], regs[RMX_REG_A1], regs[RMX_REG_A2], regs[RMX_REG_A3]);
    regs[RMX_REG_A0] = frame[1];
    regs[RMX_REG_A1] = frame[2];
    regs[RMX_REG_A2] = frame[3];
    regs[RMX_REG_A3] = frame[4];
    regs[RMX_REG_V1] = frame[6];
    regs[RMX_REG_T8] = frame[7];
    regs[RMX_REG_T9] = frame[9];
    regs[RMX_REG_T6] = frame[10];
    regs[RMX_REG_V0] = v0;
}
