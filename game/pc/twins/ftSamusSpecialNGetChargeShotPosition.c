/* SRD twin of src/remix/hook-parents/ftSamusSpecialNGetChargeShotPosition.c (written by make_twin.py).
 * source-sha256-lf: 01c2c3bbd160ca841df4574f3700d58309ebe5dc7286e053f1207339eccee431
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftSamusSpecialNGetChargeShotPosition -> BSR's ftSamusSpecialNGetChargeShotPosition through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftSamusSpecialNGetChargeShotPosition (vanilla 0x8015D35C, ovl3, ROM 0x0D7D9C, 56 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftchar/ftsamus/ftsamusspecialn.c, with the one Remix 2.0.1 patch
// folded in. Remix replaces the entry itself (`mtc1 r0, f0` + `addiu sp, -0x18`) with `j` to
//
//   0x8015D35C  MewtwoNSP.ball_position_fix_  (src/Mewtwo/MewtwoSpecial.asm:1184, fragment 0x8055A140)
//
// which, for Mewtwo and for Kirby / J Kirby (copying Mewtwo's neutral special), takes the joint position with a zero
// offset instead of Samus's arm cannon (joint 16, +180 X). IDs and joint offsets read from the fragment's bytes in the
// Remix ROM: MTWO 0x39 (lw 0x978 = joints[36], the "grab" part), KIRBY 0x08 and JKIRBY 0x30 (lw 0x960 = joints[30]);
// joints[] starts at FTStruct + 0x8E8 (vanilla reads joints[16] at 0x928).
#include <ft/fighter.h>
#include <ft/ftchar/ftsamus/ftsamus.h>
#include "rmx.h"

#define RMX_FTKIND_MTWO   0x39
#define RMX_FTKIND_JKIRBY 0x30
#define RMX_MTWO_JOINT    36
#define RMX_KIRBY_JOINT   30

void rmxHP_ftSamusSpecialNGetChargeShotPosition(FTStruct *fp, Vec3f *pos)
{
    if (fp->fkind == RMX_FTKIND_MTWO)                    // MewtwoNSP.ball_position_fix_ _mewtwo
    {
        pos->x = pos->y = pos->z = 0.0F;
        gmCollisionGetFighterPartsWorldPosition(fp->joints[RMX_MTWO_JOINT], pos);
        return;
    }
    if ((fp->fkind == nFTKindKirby) || (fp->fkind == RMX_FTKIND_JKIRBY))   // _kirby
    {
        pos->x = pos->y = pos->z = 0.0F;
        gmCollisionGetFighterPartsWorldPosition(fp->joints[RMX_KIRBY_JOINT], pos);
        return;
    }
    pos->y = pos->z = 0.0F;                              // vanilla
    pos->x = FTSAMUS_CHARGE_OFF_X;

    gmCollisionGetFighterPartsWorldPosition(fp->joints[FTSAMUS_CHARGE_JOINT], pos);
}
