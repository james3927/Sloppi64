/* SRD twin of src/remix/hook-parents/ftMainUpdateAttackStatFighter.c (written by make_twin.py).
 * source-sha256-lf: e236bd9e3ee463d1b896b5992d05f9f02abbb89b6893a322351c80bc6322b467
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainUpdateAttackStatFighter -> BSR's ftMainUpdateAttackStatFighter through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftMainUpdateAttackStatFighter (vanilla 0x800E2910, ovl2, ROM 0x05E110, 384 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftmain.c, with both Remix 2.0.1 patches folded in:
//
//   0x800E294C  Wario.body_slam_clang_1_ (src/Wario/Wario.asm:579, fragment 0x805476C0, 76 bytes), `j`:
//               Calls Wario.check_body_slam_invincible_(this_fp); if nonzero, skips this_fp's rebound arm,
//               else performs vanilla `(this_hit->damage - 10) < other_hit->damage`.
//   0x800E29EC  Wario.body_slam_clang_2_ (src/Wario/Wario.asm:591, fragment 0x8054770C, 76 bytes), `j`:
//               Calls Wario.check_body_slam_invincible_(other_fp); if nonzero, skips other_fp's rebound arm,
//               else performs vanilla `(other_hit->damage - 10) < this_hit->damage`.
//
// Live-ins: none.
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

extern s32 rmxWarioCheckBodySlamInvincible(FTStruct *fp);  // Wario.check_body_slam_invincible_

// 0x800E2910
void rmxHP_ftMainUpdateAttackStatFighter(FTStruct *other_fp, FTAttackColl *other_hit, FTStruct *this_fp, FTAttackColl *this_hit, GObj *other_gobj, GObj *this_gobj)
{
    Vec3f impact_pos;

    gmCollisionGetFighterAttacksPosition(&impact_pos, this_hit, other_hit);

    if ((rmxWarioCheckBodySlamInvincible(this_fp) == 0) && ((this_hit->damage - 10) < other_hit->damage))
    {
        ftMainSetHitInteractStats(this_fp, this_hit->group_id, other_gobj, nGMHitTypeAttack, other_hit->group_id, 1);
        ftMainSetHitRebound(this_gobj, this_fp, this_hit, other_gobj);
        efManagerSetOffMakeEffect(&impact_pos, this_hit->damage);

        if ((gSCManagerBattleState->game_type == nSCBattleGameType1PGame) && (this_hit->damage >= 20) && (other_fp->player == gSCManagerSceneData.player))
        {
            gSC1PGameBonusGiantImpact = TRUE;
        }
    }
    if ((rmxWarioCheckBodySlamInvincible(other_fp) == 0) && ((other_hit->damage - 10) < this_hit->damage))
    {
        ftMainSetHitInteractStats(other_fp, other_hit->group_id, this_gobj, nGMHitTypeAttack, this_hit->group_id, 0);
        ftMainSetHitRebound(other_gobj, other_fp, other_hit, this_gobj);
        efManagerSetOffMakeEffect(&impact_pos, other_hit->damage);

        if ((gSCManagerBattleState->game_type == nSCBattleGameType1PGame) && (other_hit->damage >= 20) && (this_fp->player == gSCManagerSceneData.player))
        {
            gSC1PGameBonusGiantImpact = TRUE;
        }
    }
}
