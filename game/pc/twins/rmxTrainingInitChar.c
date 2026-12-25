/* SRD twin of src/remix/m6/rmxTrainingInitChar.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: c4b82b9d65d10e63cb62cf90432680a803c7757d862ef9ba3bd2e3b1ddf93ef0
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class C1): Training.init_character_ (0x804E15F4, 184 B), entered by j from the fighter init
// (0x800D7A1C) with the fighter struct in $v1. In Training mode (scene 0x36), when the caller's saved return word
// (entry sp +0x24) is 0x800D86B4, it applies the port's training entry (table 0x804E11D4 by fp +0x0D): from entry
// word 4 >= 4 it sets fp +0x44 = word 7 and, if word 8 >= 0, fp +0x140 = word 8; when the port's record (table
// 0x804E4884) has word 1 set, $t7 becomes entry word 3. It always stores $t7 to fp +0x2C. The shim replays its words
// (registers and both exits) with the stores nopped; this makes the stores.
// Retyped 12 Dec from raw offsets (+0x0D player, +0x44 lr, +0x140 coll_data.cliff_id, +0x2C percent_damage) to
// FTStruct: retype_check.py shows the IDO object identical to the gated one.
#include <PR/ultratypes.h>
#include <ft/fighter.h>
#include "rmx.h"

extern u8 rmxSceneCurrByte;           // 0x800A4AD0
extern u32 *rmxTrainingEntryTable[];  // 0x804E11D4
extern u32 *rmxTrainingPortTable[];   // 0x804E4884

void rmxTrainingInitChar(FTStruct *fp, u32 t7, u32 caller_ra)
{
    if ((rmxSceneCurrByte == 0x36) && (caller_ra == 0x800D86B4))
    {
        u32 *ent = rmxTrainingEntryTable[fp->player];

        if (!((s32)ent[4] < 4))
        {
            fp->lr = ent[7];
            if ((s32)ent[8] >= 0)
            {
                fp->coll_data.cliff_id = ent[8];
            }
        }
        if (rmxTrainingPortTable[fp->player][1] != 0)
        {
            t7 = ent[3];
        }
    }
    fp->percent_damage = t7;
}
