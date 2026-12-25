/* SRD twin of src/remix/hook-parents/lbParticleMakeGenerator.c (written by make_twin.py).
 * source-sha256-lf: ea6295cdbb57e67495ced8f77be2b519b4b7a35c5179e38f654e49e544a439d9
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_lbParticleMakeGenerator -> BSR's lbParticleMakeGenerator through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: lbParticleMakeGenerator (vanilla 0x800D35DC, ovl0, ROM 0x04EFBC, 680 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/lb/lbparticle.c, with the three Remix 2.0.1 patches inside it folded in:
//
//   0x800D3610  GFX.extend_referenced_gfx_instructions_map_ (src/GFX.asm:535), inline: `slt at, a3, t6` becomes
//               `slti at, a3, 0x98` (0x77 vanilla ids + 33 new ones): the per-bank script count is no longer used.
//   0x800D364C  GFX.extend_referenced_gfx_instructions_map_ (src/GFX.asm:529, fragment 0x80486094, 48 bytes)
//               script_id >= 0x77: the script array comes from extended_gfx_instructions_map_pointer (0x8048606C),
//               for any bank, and script_id is reduced by 0x77.
//   0x800D37B0  GFX.extend_referenced_gfx_texture_block_map_ (src/GFX.asm:152, fragment 0x80470AA0, 36 bytes)
//               texture_id >= 0x2F: the texture array is extended_gfx_texture_block_map (0x80486070), index
//               texture_id - 0x2F.
//
// Live-in registers: none beyond a0 and a1.
#include <lb/library.h>
#include "rmx.h"

extern LBScript **RMX_XN(rmxExtendedScripts);       // GFX.extended_gfx_instructions_map_pointer
extern LBTexture *RMX_XN(rmxExtendedTextures)[];    // GFX.extended_gfx_texture_block_map

extern s32 sLBParticleScriptBanksNum[];
extern LBScript **RMX_XN(sLBParticleScriptBanks)[];
extern LBTexture **RMX_XN(sLBParticleTextureBanks)[];
extern void (*sLBParticleGeneratorFuncSetup)(LBGenerator*);

LBGenerator* rmxHP_lbParticleMakeGenerator(s32 bank_id, s32 script_id)
{
    LBGenerator *gn;
    RMX_GEN_DECL();

    if ((bank_id & 7) >= LBPARTICLE_BANKS_NUM_MAX)
    {
        return NULL;
    }
    *(volatile s32*)&sLBParticleScriptBanksNum[(bank_id & 7)];     // Remix keeps the vanilla load; its result is now unused
    if (RMX_GEN_INVALID(script_id))                  // GFX.asm:535
    {
        return NULL;
    }
    gn = lbParticleGetGenerator();

    if (gn != NULL)
    {
        // GFX.extend_referenced_gfx_instructions_map_ (GFX.asm:529)
        if (script_id < 0x77)
        {
            bank = RMX_GEN_STANDARD();
        }
        else
        {
            bank = RMX_GEN_EXTENDED();
            script_id -= 0x77;
        }
        gn->kind = RMX_GEN_SCRIPT()->kind;
        gn->bank_id = bank_id;
        gn->flags = RMX_GEN_SCRIPT()->flags;
        gn->texture_id = RMX_GEN_SCRIPT()->texture_id;
        gn->particle_lifetime = RMX_GEN_SCRIPT()->particle_lifetime;
        gn->generator_lifetime = RMX_GEN_SCRIPT()->generator_lifetime;

        gn->pos.x = 0.0F;
        gn->pos.y = 0.0F;
        gn->pos.z = 0.0F;

        gn->vel.x = RMX_GEN_SCRIPT()->vel.x;
        gn->vel.y = RMX_GEN_SCRIPT()->vel.y;
        gn->vel.z = RMX_GEN_SCRIPT()->vel.z;

        gn->gravity = RMX_GEN_SCRIPT()->gravity;
        gn->friction = RMX_GEN_SCRIPT()->friction;
        gn->size = RMX_GEN_SCRIPT()->size;

        gn->bytecode = RMX_GEN_SCRIPT()->bytecode;

        gn->unk_gn_0x38 = RMX_GEN_SCRIPT()->unk_script_0x20;
        gn->unk_gn_0x3C = RMX_GEN_SCRIPT()->unk_script_0x24;
        gn->update_rate = RMX_GEN_SCRIPT()->update_rate;

        gn->frame = 0.0F;

        // GFX.extend_referenced_gfx_texture_block_map_ (GFX.asm:152)
        if
        (
            ((RMX_GEN_SCRIPT()->texture_id >= 0x2F) ?
                RMX_GEN_EXT_TEXTURE() :
                RMX_GEN_TEXTURE())->flags != 0
        )
        {
            gn->flags |= LBPARTICLE_FLAG_SHAREDPAL;
        }
        gn->dobj = NULL;

        switch (gn->kind)
        {
        case 0:
        case 3:
        case 4:
            gn->generator_vars.rotate.base = 0;
            gn->generator_vars.rotate.target = F_CST_DTOR32(360.0F);
            break;

        case 1:
            gn->generator_vars.move.x = gn->pos.x + gn->vel.x;
            gn->generator_vars.move.y = gn->pos.y + gn->vel.y;
            gn->generator_vars.move.z = gn->pos.z + gn->vel.z;
            break;

        case 2:
            gn->generator_vars.vortex.lifetime = 0;
            break;

        default:
            if (sLBParticleGeneratorFuncSetup != NULL)
            {
                sLBParticleGeneratorFuncSetup(gn);
            }
            break;
        }
    }
    return gn;
}
