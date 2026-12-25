/* SRD twin of src/remix/hook-parents/lbParticleMakeCommon.c (written by make_twin.py).
 * source-sha256-lf: 1bbe6e9bd65cf12ee799149f47227e986d4a4e197645de3288913c4a886f01cb
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_lbParticleMakeCommon -> BSR's lbParticleMakeCommon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: lbParticleMakeCommon (vanilla 0x800CE870, ovl0, ROM 0x04A250, 80 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/lb/lbparticle.c, with the one Remix 2.0.1 patch inside it:
//
//   0x800CE87C  GFX.augment_gfx_instructions_loader_  (src/GFX.asm:43, fragment 0x804709B0)
//               `jal`, replaces `move a2, a1; lw a1, 0x20(sp)`. If GFX.current_gfx_id is nonzero, the script id is taken
//               from gfx_id_to_gfx_instructions_id_map[current_gfx_id - 0x5C] and current_gfx_id is cleared.
//   The same fragment is also called from 0x800CE9EC in the next-but-one function, so it stays in the extension.
//
// Rule 2 scan: no Remix `j` into the interior. Remix `jal`s to the entry: 0x80448DE4, 0x80574A74.
// Live-in registers: none beyond a0 and a1.
#include <lb/library.h>
#include "rmx.h"

extern s32 rmxCurrentGfxId;                 // GFX.current_gfx_id
extern s32 rmxGfxIdToInstructionsId[];      // GFX.gfx_id_to_gfx_instructions_id_map

LBParticle* rmxHP_lbParticleMakeCommon(s32 bank_id, s32 script_id)
{
    LBParticle *pc;

    // GFX.augment_gfx_instructions_loader_ (GFX.asm:43)
    if (rmxCurrentGfxId != 0)
    {
        script_id = rmxGfxIdToInstructionsId[rmxCurrentGfxId - 0x5C];
        rmxCurrentGfxId = 0;
    }

    pc = lbParticleMakeChildScriptID(NULL, bank_id, script_id);

    if (pc != NULL)
    {
        lbParticleUpdateStruct(pc, NULL, bank_id >> 3);
    }
    return pc;
}
