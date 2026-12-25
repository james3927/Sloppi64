/* SRD twin of src/remix/hook-parents/lbParticleMakeChildScriptID.c (written by make_twin.py).
 * source-sha256-lf: af82fa2edf7c151ef2c8ca022e8a97f747544f5a8d7b4fe3824c7866bec8cd6a
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_lbParticleMakeChildScriptID -> BSR's lbParticleMakeChildScriptID through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: lbParticleMakeChildScriptID (vanilla 0x800CE6B8, ovl0, ROM 0x04A098, 240 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/lb/lbparticle.c, with every Remix 2.0.1 patch inside
// [0x800CE6B8, 0x800CE7A8) folded in:
//
//   0x800CE6F0  GFX.extend_gfx_instructions_map_ (src/GFX.asm:100, j 0x80470A34, 64 bytes)
//       script_id >= 0x77: the script is GFX.extended_gfx_instructions_map (0x80485FE8)[script_id - 0x77];
//       the vanilla bound check against sLBParticleScriptBanksNum and the bank lookup are skipped.
//   0x800CE75C  GFX.extend_gfx_texture_block_map_ (src/GFX.asm:128, j 0x80470A74, 44 bytes)
//       texture_id >= 0x2F: the texture is GFX.extended_gfx_texture_block_map (0x80486070)[texture_id - 0x2F]
//       instead of sLBParticleTextureBanks[id][texture_id].
//
// Rule 2 scan of 0x02C00000..+4 MB: only the two fragments' j-backs (0x800CE6F8, 0x800CE71C, 0x800CE764)
// enter the interior.
#include <lb/library.h>
#include "rmx.h"

#define RMX_GFX_INSTRUCTIONS_FIRST_NEW 0x77         // GFX.asm: slti at, t6, 0x0077
#define RMX_GFX_TEXTURE_BLOCK_FIRST_NEW 0x2F        // GFX.asm: slti t6, a3, 0x002F

extern s32 sLBParticleScriptBanksNum[LBPARTICLE_BANKS_NUM_MAX];
extern LBScript **RMX_XN(sLBParticleScriptBanks)[LBPARTICLE_BANKS_NUM_MAX];
extern LBTexture **RMX_XN(sLBParticleTextureBanks)[LBPARTICLE_BANKS_NUM_MAX];
extern LBScript *RMX_XN(rmxExtendedGfxInstructionsMap)[];   // GFX.extended_gfx_instructions_map
extern LBTexture *RMX_XN(rmxExtendedGfxTextureBlockMap)[];  // GFX.extended_gfx_texture_block_map

LBParticle* rmxHP_lbParticleMakeChildScriptID(LBParticle *pc, s32 bank_id, s32 script_id)
{
    LBScript *script;
    LBTexture *texture;
    s32 id = RMX_CHILD_BANK(bank_id, script_id);

    if (id >= LBPARTICLE_BANKS_NUM_MAX)
    {
        return NULL;
    }
    // GFX.extend_gfx_instructions_map_
    if (script_id < RMX_GFX_INSTRUCTIONS_FIRST_NEW)
    {
        if (script_id >= sLBParticleScriptBanksNum[id])
        {
            return NULL;
        }
        script = RMX_RT(LBScript *, sLBParticleScriptBanks[id][script_id]);
    }
    else script = RMX_CHILD_SCRIPT(script_id);

    // GFX.extend_gfx_texture_block_map_
    if (script->texture_id < RMX_GFX_TEXTURE_BLOCK_FIRST_NEW)
    {
        texture = RMX_RT(LBTexture *, sLBParticleTextureBanks[id][script->texture_id]);
    }
    else texture = RMX_CHILD_TEXTURE(script);

    return lbParticleMakeStruct
    (
        pc,
        bank_id,
        script->flags,
        script->texture_id,
        script->bytecode,
        script->particle_lifetime,
        0.0F, 0.0F, 0.0F,
        script->vel.x, script->vel.y, script->vel.z,
        script->size,
        script->gravity,
        script->friction,
        texture->flags,
        NULL
    );
}
