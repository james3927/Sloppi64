/* SRD twin of src/remix/verified/bulk259_conkerusp.c (G-seams, ConkerUSP.{air,ground}_initial_.ConkerUSP_part2_).
 * source-sha256-lf: 3bdb5eb0a1b23a04aa3ef052263f94b2e6f4f9aba7efe5b477f82d49bcf775a4
 * ConkerUSP.air_initial_.ConkerUSP_part2_ (0x80556384): ftRemixConkerUSPInitialPart2 delegates both air and ground part2 initializers. */
/* GATE (project, gate IDENTICAL): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn d10-conker-b, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch1/bulk259_conkerusp.c. test rig promote-batch-1 gate 28 Nov 2026 (steer strict, IDENTICAL; review + static check, our notes)
 * Candidate: docs/loop/driver/candidates/bulk259_conkerusp-3200d904cde3aa24.c sha1 fe35da40b29842532e73f84baae1dc37d93545f7. */
/* project unit bulk259_conkerusp (ConkerUSP): rmxConkerUSPAirInitialConkerUSPPart2, rmxConkerUSPGroundInitialConkerUSPPart2
 * Written from the Remix 2.0.1 ROM bytes and ref/smashremix source. */
#include "../bulk-batch1/bulk_batch1.h"
#include "rmx.h"

// Address:  0x80556384
void rmxConkerUSPAirInitialConkerUSPPart2(GObj *gobj, s32 arg1)
{
    FTStruct *fp = ftGetStruct(gobj);
    void *t6 = RMX_AM(RMX_FP_PTR, fp, 0x9C8, attr);

    ftMainSetStatus(gobj, 0xE4, 0.0f, 1.0f, 0);
    ftMainPlayAnimEventsAll(gobj);
    ftPhysicsClampAirVelX(fp, 38.0f);

    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0xB18, status_vars.common.dead.wait) = 9;

    *(u8 *)(RMX_AT(fp, 0x148, jumps_used)) = *(s32 *)(RMX_DX((u8 *)t6 + 0x64, &((FTAttributes *)t6)->jumps_max));

    if (arg1 == 0)
    {
        RMX_BC(u8, fp, 0x28E, 8, fp->is_fastfall = FALSE);
    }
}

// Address:  0x8055644c
void rmxConkerUSPGroundInitialConkerUSPPart2(GObj *gobj, s32 arg1)
{
    FTStruct *fp = ftGetStruct(gobj);
    void *t6 = RMX_AM(RMX_FP_PTR, fp, 0x9C8, attr);

    ftMainSetStatus(gobj, 0xE3, 0.0f, 1.0f, 0);
    ftMainPlayAnimEventsAll(gobj);
    ftPhysicsClampAirVelX(fp, 38.0f);

    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0xB18, status_vars.common.dead.wait) = 9;

    *(u8 *)(RMX_AT(fp, 0x148, jumps_used)) = *(s32 *)(RMX_DX((u8 *)t6 + 0x64, &((FTAttributes *)t6)->jumps_max));

    if (arg1 == 0)
    {
        RMX_BC(u8, fp, 0x28E, 8, fp->is_fastfall = FALSE);
    }
}
