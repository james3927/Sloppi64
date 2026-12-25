/* SRD twin of src/remix/verified/s7_joypad_check_buttons.c (T9-7, Joypad.check_buttons_).
 * source-sha256-lf: b5c20edc61c03640b77b55c1c791014b4fc2f3b2b0dc0203507ccc40510723e4
 * one live controller at a checked byte offset including connected-only map releases. */
/* GATE (test rig, hooks-turbo s7-std-w1): strict DELAYS=1,8,24,40 3000 frames IDENTICAL (REF==CAND, cutrc=0);
 * IDO 7.1 -O2 -mips2, pure C translation of Joypad.check_buttons_ (+120 B; leaf touching only v0/v1/t6-t8, zero t0/t5/a0-a3 clobber).
 * scn tf-crash-dsp-ann:IDENTICAL (u=30, 16/16 calls), scn-goemon-ebi:IDENTICAL (u=21, 16/16 calls),
 * manifest_sha1 474238a112f1160baccdd9f8a6986918a7fe88e8. Static check: flagged (1 audited row: const 0xA strength-reduced by IDO to shifts+add).
 * Draft: src/remix/bulk-turbo-folds/s7_joypad_check_buttons.c. */
#include <ssb_types.h>
#include "rmx.h"

extern u8 RMX_XN(gSYControllerDevices)[];

s32 rmxJoypadCheckButtons(u32 mask, s32 port, u32 type_offset, s32 any_flag)
{
    u16 buttons = *(u16 *)(RMX_DX(gSYControllerDevices, srdBsrJoypadDevices()) + (port * 10) + type_offset);

    if (any_flag == 0)
    {
        return (buttons == mask) ? 1 : 0;
    }
    return ((buttons & mask) != 0U) ? 1 : 0;
}
