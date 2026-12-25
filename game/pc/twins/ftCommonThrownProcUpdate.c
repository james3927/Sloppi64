/* SRD twin of src/remix/hook-parents/ftCommonThrownProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: 5fbdaf1139420f67f73f5b896b183d30737d3425bbe1e28650defd47956f5faf
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonThrownProcUpdate -> BSR's ftCommonThrownProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonThrownProcUpdate (ft/ftcommon/ftcommonthrown1.c, ovl3 vram 0x8014AAF0, rom 0x0C5530, 116 bytes).
// Folds both Remix 2.0.1 hooks:
//   0x8014AB24 j 0x8053BB64 DKShared.cargo_hold_fix_1 (adds JDK 0x2C, Marina 0x3F, NMarina 0x54 to cargo-hold check)
//   0x8014AB4C j 0x80550058 Bowser.thrown_mario_bros_fix_ (skips ftCommonThrownSetStatusImmediate for Bowser/GBowser/NBowser)
#include <ft/fighter.h>
#include "rmx.h"

extern void ftCommonThrownSetStatusImmediate(GObj *fighter_gobj, s32 status_id);

void rmxHP_ftCommonThrownProcUpdate(GObj *fighter_gobj)
{
    FTStruct *this_fp = ftGetStruct(fighter_gobj);

    if (fighter_gobj->anim_frame <= 0.0F)
    {
        FTStruct *capture_fp = ftGetStruct(this_fp->capture_gobj);

        if
        (
            (
                (capture_fp->fkind != nFTKindDonkey)  &&
                (capture_fp->fkind != 0x2C)           &&
                (capture_fp->fkind != 0x3F)           &&
                (capture_fp->fkind != 0x54)           &&
                (capture_fp->fkind != nFTKindNDonkey) &&
                (capture_fp->fkind != nFTKindGDonkey)
            ) ||
            (capture_fp->status_id != nFTCommonStatusThrowF)
        )
        {
            if ((this_fp->fkind != 0x34) && (this_fp->fkind != 0x35) && (this_fp->fkind != 0x4F))
            {
                ftCommonThrownSetStatusImmediate(fighter_gobj, this_fp->status_vars.common.thrown.status_id);
            }
        }
    }
}
