/* SRD twin of src/remix/hook-parents/ftPhysicsApplyGroundVelTransN.c (written by make_twin.py).
 * source-sha256-lf: ff4160eb9bb1710df9fc762784f5882f19b1e3dc38c1aec43bfd4edf599b73e6
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftPhysicsApplyGroundVelTransN -> BSR's ftPhysicsApplyGroundVelTransN through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftPhysicsApplyGroundVelTransN (vanilla 0x800D8C14, ovl2, ROM 0x054414, 184 bytes).
// Vanilla body from ref/ssb-decomp-re ft/ftphysics.c with two Remix 2.0.1 patches folded in (src/Command.asm:612 and
// :664, fragments 0x804703D0 and 0x80470460, each 144 bytes, `j` at 0x800D8C2C and 0x800D8C68): the DObj scale
// factor of each axis (z for the forward velocity, x for the sideways one) is first multiplied by the per-port
// translation multiplier (Command.translation_multiplier_.multiplier_table), then by a size factor read from
// Size.multiplier_table[port]: unchanged when the size is exactly 1.0, x 1.59375 (lui 0x3FCC) when it is at most 1.0, x 0.59765625 (lui 0x3F19) when it is
// above. Live-in: v0 = fp, v1 = joints[nFTPartsJointTransN], t6 / t8 = the
// DObj, all set by the parent before the `j`.
#include <ft/fighter.h>
#include "rmx.h"

extern f32 rmxTranslationMultiplier[];   // Command.translation_multiplier_.multiplier_table (per port)
extern f32 rmxSizeMultiplier[];          // Size.multiplier_table (per port)

void rmxHP_ftPhysicsApplyGroundVelTransN(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 scale_z;
    f32 scale_x;

    // Command.translation_multiplier_.apply_ground_z_
    scale_z = DObjGetStruct(fighter_gobj)->scale.vec.f.z * rmxTranslationMultiplier[fp->player];

    if (rmxSizeMultiplier[fp->player] != 1.0F)
    {
        if (rmxSizeMultiplier[fp->player] <= 1.0F)
        {
            scale_z = 1.59375F * scale_z;
        }
        else scale_z = 0.59765625F * scale_z;
    }
    fp->physics.vel_ground.x = ((fp->joints[nFTPartsJointTransN]->translate.vec.f.z - fp->anim_vel.z) * scale_z);

    // Command.translation_multiplier_.apply_ground_x_
    scale_x = DObjGetStruct(fighter_gobj)->scale.vec.f.x * rmxTranslationMultiplier[fp->player];

    if (rmxSizeMultiplier[fp->player] != 1.0F)
    {
        if (rmxSizeMultiplier[fp->player] <= 1.0F)
        {
            scale_x = 1.59375F * scale_x;
        }
        else scale_x = 0.59765625F * scale_x;
    }
    fp->physics.vel_ground.z = ((fp->joints[nFTPartsJointTransN]->translate.vec.f.x - fp->anim_vel.x) * -fp->lr * scale_x);

    if ((fp->lr * DObjGetStruct(fighter_gobj)->rotate.vec.f.y) < 0.0F)
    {
        fp->physics.vel_ground.x = -fp->physics.vel_ground.x;
        fp->physics.vel_ground.z = -fp->physics.vel_ground.z;
    }
    ftPhysicsSetGroundVelTransferAir(fighter_gobj);
}
