/* SRD twin of src/remix/hook-parents/efManagerShieldMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: 01e376ff64660e178be6dc7725560b41ae2d02f1548d42d5b859e8442021c6a1
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerShieldMakeEffect -> BSR's efManagerShieldMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerShieldMakeEffect (vanilla 0x80101108, ovl2, ROM 0x07C908, 120 bytes).
// Spawns a fighter's shield effect GObj.
//
// Vanilla body from ssb-decomp-re src/ef/efmanager.c, with the Remix 2.0.1 patch folded in:
//   0x80101164  SinglePlayerEnemy.onep_control_shield (0x8050E6F4, 156 B, j):
//               in 1P Game (scene_curr == 1) when SinglePlayerEnemy.enemy_port != 0 and
//               fighter pkind byte (+0x23) == 0 (human-controlled enemy), computes controller
//               port index = (fp->input.pl.controller - &gSYControllerDevices[0]) / 10 and
//               uses it as ep->effect_vars.shield.player instead of fp->player.
#include <ft/fighter.h>
#include <ef/effect.h>
#include <sc/scene.h>
#include "rmx.h"

extern GObj *efManagerMakeEffectForce(EFDesc *effect_desc);
extern EFDesc dEFManagerShieldEffectDesc;
extern SYController gSYControllerDevices[];

extern u32 rmxSinglePlayerEnemyPort; // SinglePlayerEnemy.enemy_port

// 0x80101108
GObj* rmxHP_efManagerShieldMakeEffect(GObj *fighter_gobj)
{
    GObj *effect_gobj;
    EFStruct *ep;
    FTStruct *fp;
    u32 player;

    fp = ftGetStruct(fighter_gobj);

    effect_gobj = efManagerMakeEffectForce(&dEFManagerShieldEffectDesc);

    if (effect_gobj == NULL)
    {
        return NULL;
    }
    ep = efGetStruct(effect_gobj);

    ep->fighter_gobj = fighter_gobj;

    fp->is_effect_attach = TRUE;

    DObjGetStruct(effect_gobj)->user_data.p = fp->joints[nFTPartsJointYRotN];

    player = fp->player;
    if ((gSCManagerSceneData.scene_curr == 1) &&
        (rmxSinglePlayerEnemyPort != 0) &&
        (*(u8 *)(RMX_AS(fp, 0x23, pkind, 0)) == 0))
    {
        u32 diff = (u32)RMX_CONTROLLER_BYTES(fp);

        if (diff != 0)
        {
            diff /= 10;
        }
        if (diff != player)
        {
            player = diff;
        }
    }

    ep->effect_vars.shield.player = player;
    ep->effect_vars.shield.is_damage_shield = FALSE;

    return effect_gobj;
}
