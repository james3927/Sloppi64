/* SRD twin of src/remix/hook-parents/ftNessSpecialLwInitVars.c (written by make_twin.py).
 * source-sha256-lf: 5d81340f1c374fd1812a7b0dce5b484f1db145f2eda7a5d9c47878ea565b2aaa
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftNessSpecialLwInitVars -> BSR's ftNessSpecialLwInitVars through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftNessSpecialLwInitVars (vanilla 0x801556E0, ovl3, ROM 0x0D0120, 112 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftchar/ftness/ftnessspeciallw.c, with the one Remix 2.0.1 patch folded in:
//
//   0x80155738  Lucas.dsp_absorption_position_fix_   (src/Lucas/Lucas.asm:648, fragment 0x8054B7E8, 36 bytes)
//       For fighter kind 0x26 (Lucas; `ori t7, zero, 0x26` in the bytes) fp->special_coll is
//       Lucas.psi_magnet_struct_lucas (0x8054B860) instead of the PSI Magnet absorb collision in Ness's main motion
//       file. Every other kind keeps the vanilla pointer. Reads v1 = fp, which the parent sets itself.
//
// No other Remix j/jal targets the parent's interior (only the fragment's j-back to 0x80155740).
#include <ft/fighter.h>
#include <ft/ftchar/ftness/ftness.h>
#include <reloc_data.h>
#include "rmx.h"

#define RMX_FTKIND_LUCAS 0x26

extern FTSpecialColl rmxLucasPsiMagnetStruct;

void rmxHP_ftNessSpecialLwInitVars(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (!(fp->is_effect_attach))
    {
        if (efManagerNessPsychicMagnetMakeEffect(fighter_gobj) != NULL)
        {
            fp->is_effect_attach = TRUE;
        }
    }
    fp->is_absorb = TRUE;

    fp->motion_vars.flags.flag1 = 0;

    // Lucas.dsp_absorption_position_fix_
    if (fp->fkind == RMX_FTKIND_LUCAS)
    {
        fp->special_coll = &rmxLucasPsiMagnetStruct;
    }
    else fp->special_coll = (FTSpecialColl*) ((uintptr_t)gFTNessFileMainMotion + (intptr_t)RMX_LL(llNessMainMotionLwAbsorbFTSpecialColl));
}
