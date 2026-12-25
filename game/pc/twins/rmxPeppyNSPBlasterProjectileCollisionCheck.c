/* SRD twin of src/remix/verified/bulk109_peppynsp_p2.c (G-seams, PeppyNSP.blaster_projectile_collision_check_).
 * source-sha256-lf: 4857afd6c9c3e6635bfe6a17fd0e63fa6f0f52f0709069ee843c023b23cc36f2
 * PeppyNSP.blaster_projectile_collision_check_ (0x80574A20): ftRemixPeppyNSPLaserProcMap delegates here. */
/* GATE (10 Nov 2026 project): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn s159-peppy-roy-nsp, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch1/bulk109_peppynsp_p2.c. */
/* project unit bulk109_peppynsp_p2 (PeppyNSP): rmxPeppyNSPBlasterProjectileCollisionCheck
 * Written from the Remix 2.0.1 ROM bytes and ref/smashremix source. */
#include "../bulk-batch1/bulk_batch1.h"
#include "rmx.h"

extern s32 wpMapTestAllCheckCollEnd(void *arg0);
extern void rmxPeppyNSPCreateOrangeBlastGfx(void *arg0);

// Address:  0x80574a20
s32 rmxPeppyNSPBlasterProjectileCollisionCheck(void *a0)
{
    void *sp18;
    s32 v0;

    sp18 = a0;
    v0 = wpMapTestAllCheckCollEnd(a0);
    if (v0 != 0) {
        void *t6 = sp18;
        void *temp_a0 = (void *)RMX_DX(RMX_IT_S32(t6, 0x74), ((GObj *)t6)->obj);
        rmxPeppyNSPCreateOrangeBlastGfx((void *)(RMX_DX((uintptr_t)temp_a0 + 0x1C, &((DObj *)temp_a0)->translate.vec.f)));
        v0 = 1;
    } else {
        v0 = 0;
    }
    return v0;
}
