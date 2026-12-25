/* SRD twin of src/remix/hook-parents/func_ovl0_800C9F70.c (written by make_twin.py).
 * source-sha256-lf: 158fd7fb0c4010edc1a64b304894a79e39ec52fc6dc497e18eb3a3ca761b2b91
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_func_ovl0_800C9F70 -> BSR's func_ovl0_800C9F70 through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: func_ovl0_800C9F70 (hand fold, burn item 12, 11 Dec 2026)
// Folds ChargeSmashAttacks.custom_shuffle_item (0x805157c4, j at 0x800c9fc0). The fragment only changes the x lookup:
// is_shuffle_electric >= 2 reads CUSTOM_SHUFFLE_TABLE (0x8051576C) at index - 2. The y lookup after it reloads
// is_shuffle_electric unchanged but keeps $v1, so y reads the custom table at the UNshifted index (Remix quirk, kept).
#include <lb/library.h>
#include <ft/fighter.h>
#include <gr/ground.h>
#include <sys/video.h>
#include "rmx.h"

sb32 rmxHP_func_ovl0_800C9F70(Mtx *mtx, DObj *dobj, Gfx **dls)
{
    DObj *attach_dobj = dobj->user_data.p;
    FTStruct *fp = ftGetStruct(attach_dobj->parent_gobj);
    Mtx44f f;
    u8 *table;
    s32 index;

    RMX_DRAW_ATTACHMENT(f, attach_dobj);

    if (fp->shuffle_tics != 0)
    {
        index = fp->is_shuffle_electric;

        if (index < 2)
        {
            table = RMX_SHUFFLE_BASE(dFTDisplayMainShufflePositions);
        }
        else
        {
            index -= 2;
            table = (u8 *)RMX_DH(0x8051576C, rmxCustomShuffleTable, 0);
        }
        f[3][0] += RMX_SHUFFLE_POS(table, index, fp->shuffle_frame_index)->x;
        f[3][1] += RMX_SHUFFLE_POS(table, fp->is_shuffle_electric, fp->shuffle_frame_index)->y;
    }
    syMatrixF2LFixedW(&f, mtx);

    return 0;
}

