/* SRD twin of src/remix/verified/bulk050_phantasm.c (G-seams, Phantasm.set_variables_).
 * source-sha256-lf: e95423b1f7c19dc1eb430e58e1d5fb8b5c153da5f0f21b9fc85b6c4319734acd
 * Phantasm.set_variables_ (0x8053F680): ftFoxSpecialNInitStatusVars delegates to the verified variable initializer. */
/* GATE (10 Nov 2026 project): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn scn-wolf-sonic, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch1/bulk050_phantasm.c. */
/* project unit bulk050_phantasm (Phantasm): rmxPhantasmSetVariables
 * Written from the Remix 2.0.1 ROM bytes and ref/smashremix source. */
#include "../bulk-batch1/bulk_batch1.h"
#include "rmx.h"

// Address:  0x8053f680
void rmxPhantasmSetVariables(GObj *fighter_gobj)
{
    FTStruct *fp = *(FTStruct **)(RMX_AT(fighter_gobj, 0x84, user_data.p));

    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 1;
}
