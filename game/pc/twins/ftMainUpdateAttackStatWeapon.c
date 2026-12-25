/* SRD twin of src/remix/hook-parents/ftMainUpdateAttackStatWeapon.c (written by make_twin.py).
 * source-sha256-lf: aa9e10b2f55964208c1c1fe08a2cd4ecfc898e4d37460185494503f967180bc2
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainUpdateAttackStatWeapon -> BSR's ftMainUpdateAttackStatWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
/* Hook parent: ftMainUpdateAttackStatWeapon (ovl2, ftmain.c). */
#include <ft/fighter.h>
#include <wp/weapon.h>
#include <sc/scene.h>
#include "rmx.h"

extern s32 rmxWarioCheckBodySlamInvincible(FTStruct *fp);

void rmxHP_ftMainUpdateAttackStatWeapon(WPStruct *ip, WPAttackColl *wp_attack_coll, s32 index, FTStruct *fp,
                                        FTAttackColl *ft_attack_coll, GObj *weapon_gobj, GObj *fighter_gobj)
{
    s32 damage = wpMainGetStaledDamage(ip);
    Vec3f impact_pos;

    gmCollisionGetWeaponAttackFighterAttackPosition(&impact_pos, wp_attack_coll, index, ft_attack_coll);

    /* Wario.body_slam_clang_3_ skips only the fighter's side of the clash. */
    if ((rmxWarioCheckBodySlamInvincible(fp) == 0) && ((ft_attack_coll->damage - 10) < damage))
    {
        ftMainSetHitInteractStats(fp, ft_attack_coll->group_id, weapon_gobj, nGMHitTypeAttack, 0, TRUE);
        ftMainSetHitRebound(fighter_gobj, fp, ft_attack_coll, weapon_gobj);
        efManagerSetOffMakeEffect(&impact_pos, ft_attack_coll->damage);
    }

    if ((damage - 10) < ft_attack_coll->damage)
    {
        wpProcessUpdateHitInteractStats(ip, wp_attack_coll, fighter_gobj, nGMHitTypeAttack, ft_attack_coll->group_id);

        if (ip->hit_attack_damage < damage)
        {
            ip->hit_attack_damage = damage;
        }
        efManagerSetOffMakeEffect(&impact_pos, damage);

        if ((gSCManagerBattleState->game_type == nSCBattleGameType1PGame) &&
            ((damage - 10) >= 10) && (fp->player == gSCManagerSceneData.player))
        {
            gSC1PGameBonusGiantImpact = TRUE;
        }
    }
}
