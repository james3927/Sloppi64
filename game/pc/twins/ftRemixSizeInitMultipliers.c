/* SRD twin of src/remix/m6/ftRemixSizeInitMultipliers.c (M6 seam twin, written by hand for the prototype; make_twin.py seam mode is a server task).
 * source-sha256-lf: 4bf607c04b117840023b71cea5ba93a1cd0511ef75e2496a23d6387b3c840915
 * Class remix-seam: the source is a Remix hook fragment as an O32 C function; PC binding: BSR's own seam of the same
 * name (pc/patches/decomp/0002-srd-m6-size-init-seam.patch splits it out of ftRemixSizeInitFighter). Checked by
 * check_twins.py. */
// M6 seam unit: the Size part of Size.initialize_base_multiplier_table_ (0x8050522C, entered by
// jal from ftManagerInitFighter 0x800D7CB4 with the fighter in $v1 and the body size in $f0, from the delay slot
// lwc1 f0, 0(a2)). The KirbyHats part of the same fragment is a separate seam. Register contract of the fragment:
// inputs $v1 = fp, $f0 = body size; it writes three Size tables; on return $a2 = fp + 0xF0 (the displaced original
// line 2) and $t4/$t6/$t9/$at are clobbered. This C takes the inputs as O32 arguments. N64 status: not gated yet
// (needs the shim gate, our notes); PC status: the twin of BSR's ftRemixSizeInitMultipliers seam.
// Remix quirk kept: any screen id >= 0x3C except 0x77 forces 1.0 (the comment in Size.asm names only 0x3C and 0x3D).
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

extern f32 rmxSizeMultiplierTable[];         // Size.multiplier_table (Size.asm:13)
extern f32 rmxSizeBaseMultiplierTable[];     // Size.base_multiplier_table (Size.asm:16)
extern s32 rmxSizeMatchStateTable[];         // Size.match_state_table (Size.asm:29): 0 NORMAL, 1 GIANT, 2 TINY

void ftRemixSizeInitMultipliers(FTStruct *fp, f32 size)
{
    s32 port = fp->player;
    s32 state;
    f32 multiplier;

    rmxSizeBaseMultiplierTable[port] = size;
    state = rmxSizeMatchStateTable[port];

    if (state == 0)
    {
        multiplier = 1.0F;
    }
    else if ((gSCManagerSceneData.scene_curr != 0x77) && (gSCManagerSceneData.scene_curr >= 0x3C))
    {
        multiplier = 1.0F;
    }
    else if (state == 1)
    {
        multiplier = 2.25F;
    }
    else multiplier = 0.5F;

    rmxSizeMultiplierTable[port] = multiplier;
}
