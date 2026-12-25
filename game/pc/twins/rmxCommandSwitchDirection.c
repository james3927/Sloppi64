/* SRD twin of src/remix/verified/t136_command_switch_direction.c (G-seams, Command.switch_direction_).
 * source-sha256-lf: 5b11969a57d93abca22d6f1fdf23cbc81679d0b4e21a01d296c8ba15bd9beb0c
 * ftremixcommand.c nFTRemixCommandSwitchDirection delegates to the verified direction flip. */
/*
 * Verified Remix routine: Command.switch_direction_ (0x8047028c, 24 B, src/Command.asm).
 * Draft: src/remix/bulk-t136/t136_command_switch_direction.c.
 * Gate: run_gate.sh 3x3000f strict IDENTICAL (krec2-261129-429-m1 52p, krec2-261129-429-m2 52p, sf-misc-r34-3-tg 52p).
 * Mutable globals/statics added: none (0).
 */
#include "../bulk-t136/bulk_t136.h"
#include <ft/ftdef.h>
#include "rmx.h"

#ifdef T136_MIPS
#define t136_command_switch_direction t136_command_switch_direction_o32
#endif

void t136_command_switch_direction(FTStruct *fp)
{
    u32 *direction = (u32 *)(RMX_AT(fp, 0x44, lr));

    /* Reverse +1 and -1 by flipping all bits except the low bit. */
    *direction ^= 0xFFFFFFFEU;
}

#ifdef T136_MIPS
#undef t136_command_switch_direction
/* The command loop keeps the fighter in s2 and the command length in t8. */
const u32 t136_command_switch_direction[] =
{
    T136_ENTER,
    T136_SW(2, 84),
    0x02402025,     /* move a0, s2 */
    T136_CALL(t136_command_switch_direction_o32),
    T136_LW(2, 84),
    T136_LEAVE
};
#endif
