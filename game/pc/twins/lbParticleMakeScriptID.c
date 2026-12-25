/* SRD twin of src/remix/hook-parents/lbParticleMakeScriptID.c (written by make_twin.py).
 * source-sha256-lf: 97751cde47429be0c5de3549b7d02af5def2164774ab371ee0ea6cbd105a2b5f
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_lbParticleMakeScriptID -> BSR's lbParticleMakeScriptID through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: lbParticleMakeScriptID (vanilla 0x800CE9E8, ovl0, ROM 0x04A3C8, 44 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/lb/lbparticle.c, with the one Remix 2.0.1 patch folded in
// (the only OS.patch_start site in [0x800CE9E8, 0x800CEA14) in analysis/hooks.csv; the same label's second
// site 0x800CE87C is in another function):
//
//   0x800CE9EC  GFX.augment_gfx_instructions_loader_  (src/GFX.asm:38, `sw ra` kept, then jal 0x804709B0,
//       60 bytes). Reads GFX.current_gfx_id (0x804709A0): when non-zero, the script id is taken from
//       GFX.gfx_id_to_gfx_instructions_id_map (0x80485F64)[current_gfx_id - 0x5C] and current_gfx_id is cleared;
//       otherwise the caller's script id is used. a1 (the child call's bank id) = a0.
//
// Rule 2 scan of 0x02C00000..+4 MB: no j or jal into the interior of [0x800CE9E8, 0x800CEA14).
#include <lb/library.h>
#include "rmx.h"

#define RMX_GFX_ID_FIRST_NEW 0x5C                   // GFX.asm: addiu a2, a2, -0x005C

extern s32 rmxCurrentGfxId;                         // GFX.current_gfx_id
extern s32 rmxGfxInstructionsIdMap[];               // GFX.gfx_id_to_gfx_instructions_id_map

LBParticle* rmxHP_lbParticleMakeScriptID(s32 bank_id, s32 script_id)
{
    s32 gfx_id = rmxCurrentGfxId;

    // GFX.augment_gfx_instructions_loader_
    if (gfx_id != 0)
    {
        script_id = rmxGfxInstructionsIdMap[gfx_id - RMX_GFX_ID_FIRST_NEW];
        rmxCurrentGfxId = 0;
    }
    return lbParticleMakeChildScriptID(NULL, bank_id, script_id);
}
