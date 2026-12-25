/* SRD twin of src/remix/verified/t136_wario_body_slam_invincible.c (G-seams, Wario.check_body_slam_invincible_).
 * source-sha256-lf: 2a1859c1fb2b959744807838f6f2c4f960100a4dae797f2958b30f3a45948a45
 * ftRemixHitRecoilIsBodySlamInvincible delegates directly to the verified check. */
/*
 * Verified Remix routine: Wario.check_body_slam_invincible_ (0x80547614, 172 B, src/Wario/Wario.asm).
 * Draft: src/remix/bulk-t136/t136_wario_body_slam_invincible.c.
 * Gate: run_gate.sh 3x3000f strict IDENTICAL (ms3-clang-v3 52p, tf-clang-announcer 52p, lp-ebi-goemon 52p).
 * Mutable globals/statics added: none (0).
 */
#include "../bulk-t136/bulk_t136.h"
#include <ft/ftdef.h>
#include "rmx.h"

#ifdef T136_MIPS
#define t136_wario_body_slam_invincible t136_wario_body_slam_invincible_o32
#endif

s32 t136_wario_body_slam_invincible(const FTStruct *fp)
{
    const u8 *fighter = (const u8 *)fp;
    u32 kind = *(const u32 *)(RMX_DX(fighter + 0x08, &fp->fkind));
    u32 action;

    if (kind == 0x21) /* Wario */
    {
        action = *(const u32 *)(RMX_DX(fighter + 0x24, &fp->status_id));
        return (action == 0xDF || action == 0xE0) &&
               *(const u32 *)(RMX_DX(fighter + 0x5BC, &fp->damage_colls[0].hitstatus)) == 2;
    }
    if (kind == 0x08 || kind == 0x30) /* Kirby and J Kirby use a different shoulder. */
    {
        action = *(const u32 *)(RMX_DX(fighter + 0x24, &fp->status_id));
        return (action == 0x138 || action == 0x139) &&
               *(const u32 *)(RMX_DX(fighter + 0x640, &fp->damage_colls[3].hitstatus)) == 2;
    }
    return 0;
}

#ifdef T136_MIPS
#undef t136_wario_body_slam_invincible
const u32 t136_wario_body_slam_invincible[] =
{
    T136_ENTER,
    T136_CALL(t136_wario_body_slam_invincible_o32),
    T136_LEAVE
};
#endif
