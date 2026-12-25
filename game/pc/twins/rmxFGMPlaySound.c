/* SRD twin of src/remix/verified/t137_fgm_play.c (FGM.play_).
 * source-sha256-lf: 73db612b1110f9edaeb597f7ecf8537e0d7009d906e80c810b83c203bbcddbab
 * Route untracked effect requests through the host's rollback-aware sound player. */
/*
 * Verified Remix routine: FGM.play_ (0x8041309c, 240 B, src/FGM.asm).
 * Draft: src/remix/bulk-t137/t137_fgm_play.c.
 * Gate: run_gate.sh 3x3000f strict IDENTICAL (hp2c-params-kcrash2 52p, lg-conker 52p, sf-conker-r162-1 58p).
 * Mutable globals/statics added: none (0).
 */
#include "../bulk-t137/bulk_t137.h"
#include "rmx.h"

extern struct ALWhatever8009EDD0_siz34* RMX_XN(func_800269C0_275C0)(u16 fgm_id);

#ifdef T137_MIPS
#define t137_fgm_play t137_fgm_play_o32
#endif

/* FGM.play_ preserves the caller's registers, including the incoming v0.
 * The sound handle returned by the vanilla routine is discarded. */
void t137_fgm_play(u16 fgm_id)
{
    func_800269C0_275C0(fgm_id);
}

#ifdef T137_MIPS
#undef t137_fgm_play
const u32 t137_fgm_play[] =
{
    T137_ENTER,
    T137_SW(2, 84),
    T137_CALL(t137_fgm_play_o32),
    T137_LW(2, 84),
    T137_LEAVE
};
#endif
