/* SRD twin of src/remix/m6/rmxSPPlayerPercent.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: 62a3f9b350e99da78d86ffd1e0e2b1059990a15a352b5a2f45351241c6f0515b
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class C1): SinglePlayerModes.player_percent (0x804EFAB0, 108 B), entered by j from
// ftManagerInitFighter with fp in $v1, the spawn info in $a1 and the vanilla $t6/$t7; exits j 0x800D7A14. It gives the
// starting percent in $t7: the spawn info's (+0x24), or, in the single-player mode whose id equals the entry $t7 and
// for a human player (fp +0x20 == 0) who is not the enemy-port player, SinglePlayerModes.allstar_percent. It stores the
// entry $t6 to fp +0x44 (the displaced original line). The shim checks the return value against the fragment's $t7.
// Retyped 12 Dec from raw offsets (spawn +0x24 damage, fp +0x20 pkind, +0xD player, +0x44 lr) to FTDesc/FTStruct:
// retype_check.py shows the IDO object identical to the gated one.
#include <ft/fighter.h>
#include "rmx.h"

extern s32 rmxSPModeFlag;         // SinglePlayerModes.singleplayer_mode_flag
extern s32 rmxSPEnemyPort;        // SinglePlayerEnemy.enemy_port
extern s32 rmxSPAllstarPercent;   // SinglePlayerModes.allstar_percent
extern u8 rmxSceneByte13;         // 0x800A4AE3 (gSCManagerSceneData + 0x13)

s32 rmxSPPlayerPercent(FTStruct *fp, FTDesc *spawn, s32 t6, s32 t7)
{
    s32 percent = spawn->damage;
    s32 port;

    if ((rmxSPModeFlag == t7) && (fp->pkind == 0))
    {
        if (rmxSPEnemyPort == 0)
        {
            percent = rmxSPAllstarPercent;
        }
        else
        {
            port = rmxSceneByte13;
            port = (port == 3) ? 0 : port + 1;
            if (fp->player != port)
            {
                percent = rmxSPAllstarPercent;
            }
        }
    }
    fp->lr = t6;
    return percent;
}
