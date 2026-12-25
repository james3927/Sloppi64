/* SRD twin of src/remix/hook-parents/ftParamClearAttackCollAll.c (written by make_twin.py).
 * source-sha256-lf: 6628b12cc4a4d1896e66a6305c4d6d3d3dbcf9e2506858e8da60077f24095145
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamClearAttackCollAll -> BSR's ftParamClearAttackCollAll through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamClearAttackCollAll (vanilla 0x800E8518, ovl2, ROM 0x063D18, 36 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftparam.c, with the one Remix 2.0.1 patch inside it:
//
//   0x800E852C  Command.end_hitbox_  (src/Command.asm:150, fragment 0x8046FFCC)
//               `j`, replaces `sw zero, 0x4E0(v0)` and `sw zero, 0x294(v0)` (both done by the fragment, which returns to
//               0x800E8534). Clears this port's hitbox direction table (4 words) and sets its FGM override (2 words) to -1.
//
// Rule 2 scan: the only Remix `j` into the interior is the fragment's `j 0x800E8534`. Two Remix `jal`s call the function
// (Phantasm.ground_subroutine_ 0x8053F2C8, Phantasm.air_subroutine_ 0x8053F4A8). The air one reads t0 after the call
// (0x8053F4B4): the vanilla leaf and the fragment leave t0 unchanged.
// The compiled C keeps no such promise by itself. As compiled, its only write to t0 is `li t0, -1`, so the caller's
// `t0 != 5` test goes the same way (the vanilla path always reaches it with t0 = 3 or 4). Checked by disassembly;
// re-check if this file or the compiler changes.
// Live-in registers: none beyond a0. The fragment reads v0 = fp, set by the parent.
#include <ft/fighter.h>
#include "rmx.h"

extern s32 *rmxHitboxDirTable[];            // Command.hitbox_direction_.apply_direction_.hitbox_dir_table (per port)
extern RMX_HITBOX_FGM_PTR(rmxHitboxFgmTable)[];            // Command.set_hitbox_fgm_.apply_fgm_.hitbox_fgm_table (per port)

void rmxHP_ftParamClearAttackCollAll(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 i;
    s32 *dir;
    RMX_HITBOX_FGM_PTR(fgm);
    s32 port;

    // Command.end_hitbox_ (Command.asm:150)
    port = fp->player;
    dir = RMX_HITBOX_DIR_ROW(port);
    dir[0] = 0;
    dir[1] = 0;
    dir[2] = 0;
    dir[3] = 0;
    fgm = RMX_HITBOX_FGM_ROW(port);
    RMX_HITBOX_FGM_NONE(fgm, 0);
    RMX_HITBOX_FGM_NONE(fgm, 1);

    for (i = 0; i < ARRAY_COUNT(fp->attack_colls); i++)
    {
        FTAttackColl *attack_coll = &fp->attack_colls[i];

        attack_coll->attack_state = nGMAttackStateOff;
    }
    fp->is_attack_active = FALSE;
}
