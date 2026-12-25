/* SRD twin of src/remix/verified/bulk049_falco.c (G-seams, Falco.up_special_delay_).
 * source-sha256-lf: 9357d9c3a73a7895d46201be3562824c3db3719ee60042a2310cfaa30bfc69d1
 * Falco.up_special_delay_ (0x80540804): ftFoxSpecialHiHoldInitStatusVars delegates to the verified launch delay. */
/* GATE (10 Nov 2026 project): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn s159-slippy-roy-usp, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch1/bulk049_falco.c. */
/* project unit bulk049_falco (Falco): rmxFalcoUpSpecialDelay
 * Written from the Remix 2.0.1 ROM bytes and ref/smashremix source. */
#include "../bulk-batch1/bulk_batch1.h"
#include "rmx.h"

// Address:  0x80540804
void rmxFalcoUpSpecialDelay(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 kind = RMX_AM(RMX_FP_S32, fp, 0x8, fkind);
    s32 delay;

    if (kind == 0x1D)
    {
        delay = 0x16;
    }
    else if (kind == 0x43)
    {
        delay = 12;
    }
    else if (kind == 0x42)
    {
        delay = 16;
    }
    else
    {
        delay = 0x23;
    }
    RMX_AM(RMX_FP_S32, fp, 0xB18, status_vars.fox.specialhi.launch_delay) = delay;
}
