/* SRD twin of src/remix/hook-parents/ftPhysicsGetAirVelTransN.c (written by make_twin.py).
 * source-sha256-lf: 147d75e9a75b5e0e4056e186b1b55a68e55f31a9ec93295706df76b1c995590d
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftPhysicsGetAirVelTransN -> BSR's ftPhysicsGetAirVelTransN through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftPhysicsGetAirVelTransN (vanilla 0x800D9260, ovl2, ROM 0x054A60, 300 bytes).
// Vanilla body from ref/ssb-decomp-re ft/ftphysics.c with three Remix 2.0.1 patches folded in (src/Command.asm:716,
// :768, :821; fragments 0x804704F0, 0x80470580, 0x80470610, each 144 bytes, `j` at 0x800D9294 / 0x800D92B0 /
// 0x800D9364): the TopN DObj scale factor of each axis (z, y, x) is first multiplied by the per-port translation
// multiplier (Command.translation_multiplier_.multiplier_table[fp->player]), then by a size factor from
// Size.multiplier_table[port]: unchanged when exactly 1.0, x 1.59375 (lui 0x3FCC) when <= 1.0, x 0.59765625
// (lui 0x3F19) when > 1.0. The fragments use a0 = fp, v1 = joints[nFTPartsJointTopN] (set by the parent itself).
// The hooked `mul.s` words (0x800D9298 / 0x800D92B4 / 0x800D9368) are re-executed inside the fragments.
#include <ft/fighter.h>
#include "rmx.h"

extern f32 rmxTranslationMultiplier[];   // Command.translation_multiplier_.multiplier_table (per port)
extern f32 rmxSizeMultiplier[];          // Size.multiplier_table (per port)

void rmxHP_ftPhysicsGetAirVelTransN(FTStruct *fp, f32 *z, f32 *y, f32 *x)
{
    DObj *topn_joint = fp->joints[nFTPartsJointTopN];
    DObj *transn_joint = fp->joints[nFTPartsJointTransN];
    f32 scale;
    f32 anim_vel_z;
    f32 anim_vel_y;
    f32 cos;
    f32 sin;

    // Command.translation_multiplier_.apply_air_z_
    scale = topn_joint->scale.vec.f.z * rmxTranslationMultiplier[fp->player];

    if (rmxSizeMultiplier[fp->player] != 1.0F)
    {
        if (rmxSizeMultiplier[fp->player] <= 1.0F)
        {
            scale = 1.59375F * scale;
        }
        else scale = 0.59765625F * scale;
    }
    anim_vel_z = (transn_joint->translate.vec.f.z - fp->anim_vel.z) * fp->lr * scale;

    // Command.translation_multiplier_.apply_air_y_
    scale = topn_joint->scale.vec.f.y * rmxTranslationMultiplier[fp->player];

    if (rmxSizeMultiplier[fp->player] != 1.0F)
    {
        if (rmxSizeMultiplier[fp->player] <= 1.0F)
        {
            scale = 1.59375F * scale;
        }
        else scale = 0.59765625F * scale;
    }
    anim_vel_y = (transn_joint->translate.vec.f.y - fp->anim_vel.y) * scale;

    cos = cosf(transn_joint->rotate.vec.f.z);
    sin = __sinf(transn_joint->rotate.vec.f.z);

    if (z != NULL)
    {
        *z = (anim_vel_z * cos) - (anim_vel_y * sin);
    }
    if (y != NULL)
    {
        *y = (anim_vel_z * sin) + (anim_vel_y * cos);
    }
    if (x != NULL)
    {
        // Command.translation_multiplier_.apply_air_x_
        scale = topn_joint->scale.vec.f.x * rmxTranslationMultiplier[fp->player];

        if (rmxSizeMultiplier[fp->player] != 1.0F)
        {
            if (rmxSizeMultiplier[fp->player] <= 1.0F)
            {
                scale = 1.59375F * scale;
            }
            else scale = 0.59765625F * scale;
        }
        *x = (transn_joint->translate.vec.f.x - fp->anim_vel.x) * -fp->lr * scale;
    }
}
