/* SRD twin of src/remix/hook-parents/ftMainUpdateDamageStatGround.c (written by make_twin.py).
 * source-sha256-lf: 0b9f3884aad739879ecbe9f74576a6defe849f7295c22435fb39cd57c1d2235a
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainUpdateDamageStatGround -> BSR's ftMainUpdateDamageStatGround through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftMainUpdateDamageStatGround (vanilla 0x800E3CAC, ovl2, ROM 0x05F4AC, 292 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftmain.c, with the one Remix 2.0.1 patch folded in (the only
// OS.patch_start site in [0x800E3CAC, 0x800E3DD0) in analysis/hooks.csv):
//
//   0x800E3D38  Surface.fgm_override_ (src/Surface.asm:347, j 0x804EA654)
//       Bytes: v1 = lw 0x34(sp) (gr_attack_coll), at = lw 0x1C(v1) (a word Remix adds after GRAttackColl: FGM id).
//       at >= 0: fp->damagefloor_wait (0x170, fp in a3) = 0x10, func_800269C0_275C0(at), then the parent's own
//       return: the switch on kind is skipped. at < 0: the two displaced words and j 0x800E3D40 (vanilla switch).
//       The fragment reads only a3 and the parent's stack, all set by the parent.
#include <ft/fighter.h>
#include <it/item.h>
#include <gr/ground.h>
#include <sc/scene.h>
#include "rmx.h"

#define RMX_GR_ATTACK_COLL_FGM(coll)    (((s32*)(coll))[7])     // 0x1C, negative: no override

RMX_GROUND_LOG_DECL()  // FTHitLog[10]; as an address so the
                                                                 // stores pair with vanilla in static_parent
extern s32 sFTMainHitLogID;
extern sb32 ftMainCheckGetUpdateDamage(FTStruct *fp, s32 *damage);

void rmxHP_ftMainUpdateDamageStatGround(GObj *special_gobj, GObj *fighter_gobj, FTStruct *fp, GRAttackColl *gr_attack_coll, s32 kind)
{
    s32 damage = ftParamGetCapturedDamage(fp, gr_attack_coll->damage);
    sb32 is_take_damage = ftMainCheckGetUpdateDamage(fp, &damage);

    if ((is_take_damage != FALSE) && (sFTMainHitLogID < 10))
    {
        FTHitLog *hitlog = &RMX_GROUND_LOG(sFTMainHitLogID);

        hitlog->attacker_object_class = nFTHitLogObjectGround;
        hitlog->attack_coll = gr_attack_coll;
        hitlog->attacker_gobj = special_gobj;

        sFTMainHitLogID++;
    }
    // Surface.fgm_override_
    if (RMX_GROUND_FGM(gr_attack_coll) < 0)
    {
        switch (kind)
        {
        case nGMHitEnvironmentAcid:
            fp->acid_wait = 30;

            func_800269C0_275C0(nSYAudioFGMFloorDamageFire);
            break;

        case nGMHitEnvironmentPowerBlock:
            if (is_take_damage != FALSE)
            {
                ftParamUpdatePlayerBattleStats(itGetStruct(special_gobj)->damage_port, fp->player, damage);
            }
            break;

        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            fp->damagefloor_wait = 16;

            if (kind == 7)
            {
                func_800269C0_275C0(nSYAudioFGMShockML);
            }
            else func_800269C0_275C0(nSYAudioFGMFloorDamageFire);
            break;

        default:
            break;
        }
    }
    else
    {
        fp->damagefloor_wait = 16;
        func_800269C0_275C0(RMX_GROUND_FGM(gr_attack_coll));
    }
}
