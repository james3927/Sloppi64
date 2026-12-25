/* SRD twin of src/remix/hook-parents/efGroundMakeAppearActor.c (written by make_twin.py).
 * source-sha256-lf: 25c9d9d455e94bb2cd5ad150dadb58375b14b2b71147398b8efecb64768eb53a
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efGroundMakeAppearActor -> BSR's efGroundMakeAppearActor through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efGroundMakeAppearActor (ef/efground.c, ovl2 vram 0x80116AD0, rom 0x0922D0, 256 bytes).
// Folds Remix 2.0.1 Stages.bg_animation_ (src/Stages.asm:2713; 14 ROM words differ):
//   0x80116AE4 jal 0x8045587C Stages.bg_animation_._id_check (24 B)
//     Replaces `slti at, v0, 9` (gkind <= nGRKindBattleEnd): at = Stages.bg_animation_.table[gkind], one pointer to a
//     background-animation info struct per stage id, NULL for none. No range check on gkind is left.
//   0x80116B04 jal 0x80455894 Stages.bg_animation_._pointer_check (24 B)
//     Replaces `lw t9, dEFGroundDatas[gkind].effect_params`: t9 = table[gkind]->effect_params.
//   0x80116B7C..0x80116BA4 (inline): effect_data = table[gkind] instead of &dEFGroundDatas[gkind] (index * 4, one more
//     load), and o_data is read off that same pointer (move t9, t4) without loading gkind again.
//
// Register contract (read from the ROM, 0x80116AD0..0x80116BCC and 0x8045587C..0x804558A8):
//   Both fragments are leaves entered by jal; ra was saved by the parent at 0x14(sp) and is reloaded at 0x80116BC0/C4.
//   _id_check reads v0 (= gkind, loaded at 0x80116AE0) and writes at, t8. _pointer_check reads t8 (= gkind * 4, set
//   again by the parent at 0x80116B00) and writes t9. Everything they read is set by the parent: no caller live-in.
#include <ef/effect.h>
#include <gr/ground.h>
#include <sc/scene.h>
#include <reloc_data.h>
#include "rmx.h"

extern EFGroundActor sEFGroundActor;
extern void EFGroundActorProcUpdate(GObj *gobj);
extern void efGroundSetupRandomWeights(void);

extern EFGroundData *rmxStagesBgAnimationTable[];                  // Stages.bg_animation_.table

void rmxHP_efGroundMakeAppearActor(void)
{
    GObj *effect_gobj;
    EFGroundData *effect_data;

    // _id_check (0x8045587C), the vanilla training-mode test, then _pointer_check (0x80455894)
    if ((rmxStagesBgAnimationTable[gSCManagerBattleState->gkind] != NULL) && (gSCManagerSceneData.scene_curr != nSCKind1PTrainingMode) && (rmxStagesBgAnimationTable[gSCManagerBattleState->gkind]->effect_params != NULL))
    {
        effect_gobj = gcMakeGObjSPAfter(nGCCommonKindEffect, NULL, 7, GOBJ_PRIORITY_DEFAULT);

        if (effect_gobj != NULL)
        {
            gcAddGObjProcess(effect_gobj, EFGroundActorProcUpdate, nGCProcessKindFunc, 1);

            effect_gobj->user_data.p = &sEFGroundActor;

            sEFGroundActor.make_wait = syUtilsRandIntRange(10000) + 6000;
            sEFGroundActor.effect_id = 0;

            // 0x80116B7C: li a0, table; lw t4, (a0 + gkind * 4); sw t4, 0x18(a1); move t9, t4
            effect_data = rmxStagesBgAnimationTable[gSCManagerBattleState->gkind];

            sEFGroundActor.effect_data = effect_data;

            sEFGroundActor.file_head = (void*) ((uintptr_t)RMX_RT(DObjDesc *, gMPCollisionGroundData->gr_desc[1].dobjdesc) - (intptr_t)effect_data->o_data);
            sEFGroundActor.make_queue = 0;

            efGroundSetupRandomWeights();
        }
    }
}
