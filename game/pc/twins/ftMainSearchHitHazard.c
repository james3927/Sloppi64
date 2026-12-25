/* SRD twin of src/remix/hook-parents/ftMainSearchHitHazard.c (written by make_twin.py).
 * source-sha256-lf: f8f9b32ba89f9253aa065fd0198d83b6b225c2950597f93c4237a58154904ee3
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainSearchHitHazard -> BSR's ftMainSearchHitHazard through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftMainSearchHitHazard (ft/ftmain.c, ovl2 vram 0x800E1EE8, rom 0x05D6E8, 248 bytes).
// Folded Remix 2.0.1 patch (the ROM diff against the base ROM is exactly these 2 words):
//   0x800E1F1C  jal 0x8048BC74 Hazards.many_barrels_fix_ (src/Hazards.asm:842, 60 B) over `addiu s1, s1, 0x1180`
//   0x800E1F28  nop over `addiu s4, s4, 0x1198` (both displaced addius are the fragment's first two words)
// The fragment finishes the parent's two table pointers (s1 = &sFTMainGroundObstacles[0], s4 =
// &sFTMainGroundObstaclesNum) and, when gSCManagerBattleState->gkind == 0xC5 (Banjo's Board the Platforms), points
// them at Hazards.barrel_array / Hazards.barrel_array_size instead (as the folded siblings ftMainCheckAddGroundObstacle
// and ftMainClearGroundElementsAll do). The loop re-reads the count every pass, as the asm does (`lw t3, 0(s4)`).
//
// Register contract (0x800E1F0C..0x800E1F28 and 0x8048BC74..0x8048BCAC): the fragment reads s1/s4 (upper halves set by
// the parent's two `lui`s) and writes s1, s4, t2, t9; t2/t9 are dead (the parent sets t8/t9 next), s1/s4 are the
// parent's own callee-saved table pointers. It returns by `jr ra` (0x800E1F24). No caller live-in or live-out.
#include <ssb_types.h>
#include <ft/fighter.h>
#include <gr/ground.h>
#include <sc/scene.h>
#include "rmx.h"

extern GRObstacle sFTMainGroundObstacles[2];
extern s32 sFTMainGroundObstaclesNum;
extern GRObstacle rmxBarrelArray[];
extern s32 rmxBarrelArraySize;
extern void ftMainSetHitHazard(GObj *ground_gobj, GObj *fighter_gobj, FTStruct *fp, s32 kind);

void rmxHP_ftMainSearchHitHazard(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    GRObstacle *gh;
    s32 *gh_num;

    // Hazards.many_barrels_fix_ (0x8048BC74)
    if (gSCManagerBattleState->gkind == 0xC5)
    {
        gh = rmxBarrelArray;
        gh_num = &rmxBarrelArraySize;
    }
    else
    {
        gh = sFTMainGroundObstacles;
        gh_num = &sFTMainGroundObstaclesNum;
    }
    if (!(fp->is_ghost))
    {
        s32 i;

        if (!(fp->hitlag_tics))
        {
            if (fp->twister_wait)
            {
                fp->twister_wait--;
            }
            if (fp->tarucann_wait)
            {
                fp->tarucann_wait--;
            }
        }
        for (i = 0; i < *gh_num; i++, gh++)
        {
            if (gh->gobj != NULL)
            {
                s32 kind;

                if (gh->proc_update(gh->gobj, fighter_gobj, &kind) != FALSE)
                {
                    ftMainSetHitHazard(gh->gobj, fighter_gobj, fp, kind);
                }
            }
        }
    }
}
