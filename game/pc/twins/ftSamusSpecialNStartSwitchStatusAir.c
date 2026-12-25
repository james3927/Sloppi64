/* SRD twin of src/remix/hook-parents/ftSamusSpecialNStartSwitchStatusAir.c (written by make_twin.py).
 * source-sha256-lf: 17c46c68bc51955fc06e5104787a7c4f47abdd7a7f8b178539ad307d22867dd3
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftSamusSpecialNStartSwitchStatusAir -> BSR's ftSamusSpecialNStartSwitchStatusAir through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftSamusSpecialNStartSwitchStatusAir (vanilla 0x8015D540, ovl3, ROM 0x0D7F80, 108 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftchar/ftsamus/ftsamusspecialn.c, with the one Remix 2.0.1 patch inside it:
//
//   0x8015D590  DSamusNSP.remove_shoot_flag_aerial_transition  (src/DSamus/DSamusSpecial.asm:77, fragment 0x80547A18)
//               `j`, replaces `sw t0, 0xB18(s0)`; `sw t9, 0x9EC(s0)` (proc_damage) stays in the delay slot. The
//               is_release = TRUE store is skipped for Dark Samus (fkind 0x22). Returns to 0x8015D598.
//
// Rule 2 scan: the only Remix `j`s into the interior are the fragment's two `j 0x8015D598`.
// Live-in registers: none beyond a0. The fragment reads s0 = fp and t0 = 1, both set by the parent.
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_FKIND_DSAMUS 0x22

void rmxHP_ftSamusSpecialNStartSwitchStatusAir(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterAir(fp);
    ftMainSetStatus(fighter_gobj, nFTSamusStatusSpecialAirNStart, fighter_gobj->anim_frame, fp->joints[nFTPartsJointTopN]->anim_speed, FTSTATUS_PRESERVE_COLANIM);
    ftPhysicsClampAirVelXMax(fp);

    fp->proc_damage = ftSamusSpecialNProcDamage;

    // DSamusNSP.remove_shoot_flag_aerial_transition (DSamusSpecial.asm:77)
    if (fp->fkind != RMX_FKIND_DSAMUS)
    {
        fp->status_vars.samus.specialn.is_release = TRUE;
    }
}
