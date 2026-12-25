/* SRD twin of src/remix/verified/bulk031_damage.c (G-seams, Damage.flashbang_initial_modified_).
 * source-sha256-lf: 969d3d07f303cb9497ae2ec948935aa0bb8e54250d10d89276df1af34863805c
 * Damage.flashbang_initial_modified_ (0x8050A484): ftRemixDamageFlashbangSetStatus delegates to the verified flashbang stun initializer. */
/* GATE (project, gate IDENTICAL): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn s159-peppy-roy-dsp, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch1/bulk031_damage.c. */
/* project unit bulk031_damage (Damage): rmxDamageFlashbangInitialModified
 * Written from the Remix 2.0.1 ROM bytes and ref/smashremix source. */
#include "../bulk-batch1/bulk_batch1.h"
#include "rmx.h"

extern void stun_main_aerial_(GObj *fighter_gobj); RMX_XL(stun_main_aerial_, srdBsrDamageStunMainAerial)

// Address:  0x8050a484
void rmxDamageFlashbangInitialModified(GObj *fighter_gobj, s32 do_stun)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 stun_time;

    if (do_stun != 0)
    {
        ftMainSetStatus(fighter_gobj, (RMX_AM(RMX_FP_S32, fp, 0x14C, ga) == 0) ? 0xA4 : 0x9F, 0.0F, 1.0F, 0);

        if (RMX_AM(RMX_FP_S32, fp, 0x14C, ga) == 0)
        {
            stun_time = 0x96;
        }
        else
        {
            RMX_AM(RMX_FP_PTR, fp, 0x9D4, proc_update) = (void *)stun_main_aerial_;
            stun_time = 0;
            *(f32 *)(RMX_AT(fp, 0x48, physics.vel_air.x)) = *(f32 *)(RMX_AT(fp, 0x48, physics.vel_air.x)) * 0.5F;
            *(f32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y)) = *(f32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y)) * 0.5F;
        }
        RMX_AM(RMX_FP_S32, fp, 0x34, shield_health) = 0x1E;

        ftCommonCaptureTrappedInitBreakoutVars((void *)fp, stun_time + RMX_AM(RMX_FP_S32, fp, 0x2C, percent_damage) + 0x5A);
        ftParamCheckSetFighterColAnimID(fighter_gobj, 0x25, 0);
    }
}
