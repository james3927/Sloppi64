#ifndef BULK_T137_H
#define BULK_T137_H

#include <ssb_types.h>

/* The injector jumps to the stem. On MIPS that entry adapts the Remix
 * registers to an O32 call. Other builds expose the C function directly. */
#if defined(__sgi) || defined(__mips) || defined(__mips__)
#define T137_MIPS

#define T137_SW(reg, offset) (0xAFA00000U | ((reg) << 16) | (offset))
#define T137_LW(reg, offset) (0x8FA00000U | ((reg) << 16) | (offset))

/* As in bulk-t130, bal skips a relocated pointer and puts its address in ra.
 * ENTER reserves 16 bytes for the O32 argument registers. Render entries
 * lower sp further for stack arguments at 16(sp) and up, then undo that
 * adjustment before LEAVE so the saved registers never overlap arguments. */
#define T137_CALL(body)                     \
    0x04110002,     /* bal over pointer */   \
    0x00000000,     /* nop */                \
    (u32)(body),                             \
    0x8FF90000,     /* lw t9, 0(ra) */       \
    0x0320F809,     /* jalr t9 */            \
    0x00000000      /* nop */

/* Remix leaf callers can keep every temporary live. Leave v0 free for
 * a result, or use the spare word at 84(sp) to preserve it too. */
#define T137_REGS(op)                                                   \
    op(1, 16), op(3, 20),                       /* at, v1 */             \
    op(4, 24), op(5, 28), op(6, 32), op(7, 36), /* a0-a3 */             \
    op(8, 40), op(9, 44), op(10, 48), op(11, 52),                       \
    op(12, 56), op(13, 60), op(14, 64), op(15, 68), /* t0-t7 */         \
    op(24, 72), op(25, 76), op(31, 80)          /* t8, t9, ra */

#define T137_ENTER 0x27BDFFA8, T137_REGS(T137_SW)
#define T137_LEAVE T137_REGS(T137_LW), 0x03E00008, 0x27BD0058
#endif

#endif
