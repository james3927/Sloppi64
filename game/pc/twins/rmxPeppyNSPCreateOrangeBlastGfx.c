/* SRD twin of src/remix/verified/bulk110_peppynsp.c (G-seams, PeppyNSP.create_orange_blast_gfx_).
 * source-sha256-lf: 7a084640b31318614e6ae019a6df12f39367d6f331de356e26ff596fac4c2766
 * PeppyNSP.create_orange_blast_gfx_ (0x80574A5C): ftRemixPeppyNSPCreateBlastGfx delegates here. */
/* GATE (project, gate IDENTICAL): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn s159-peppy-roy-nsp, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch1/bulk110_peppynsp.c. draft (15 Nov 2026), gates IDENTICAL */
/* project unit bulk110_peppynsp (PeppyNSP): rmxPeppyNSPCreateOrangeBlastGfx, rmxPeppyNSPBlasterProjectileCollision
 * Written from the Remix 2.0.1 ROM bytes and ref/smashremix source. */
#include "../bulk-batch1/bulk_batch1.h"
#include "rmx.h"

extern s32 gEFManagerParticleBankID; /* 0x801313C4 */

// Address:  0x80574a5c
void *rmxPeppyNSPCreateOrangeBlastGfx(f32 *volatile pos)
{
    void *gfx;
    f32 *source;

    /* Keep pos in its argument home slot across the call (0x18-byte frame). */
    /* Read the bank word by address because the manifest has no data binding. */
    gfx = lbParticleMakeCommon(*(s32 *)RMX_DX(0x801313C4, &gEFManagerParticleBankID), 0x8D);
    source = pos;
    if (gfx != NULL)
    {
        *(f32 *)(RMX_DX((u8 *)gfx + 0x20, &((LBParticle *)gfx)->pos.x)) = source[0];
        *(f32 *)(RMX_DX((u8 *)gfx + 0x24, &((LBParticle *)gfx)->pos.y)) = source[1];
        *(f32 *)(RMX_DX((u8 *)gfx + 0x28, &((LBParticle *)gfx)->pos.z)) = source[2];
    }
    return gfx;
}

// Address:  0x80574ab0
s32 rmxPeppyNSPBlasterProjectileCollision(GObj *gobj)
{
    rmxPeppyNSPCreateOrangeBlastGfx((f32 *)(RMX_DX((u8 *)RMX_FP_PTR(gobj, 0x74) + 0x1C, &DObjGetStruct(gobj)->translate.vec.f)));
    return 1;
}
