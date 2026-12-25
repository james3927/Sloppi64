/* SRD twin of src/remix/hook-parents/efManagerRebirthHaloMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: d0b8bad7d40007a645f6d38ae9256fb851e5bab4fdc9b62d7ba1bc1f74a76b76
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerRebirthHaloMakeEffect -> BSR's efManagerRebirthHaloMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerRebirthHaloMakeEffect (ef/efmanager.c, ovl2 vram 0x80104068, rom 0x07F868, 120 bytes).
// Folds Remix 2.0.1 hook:
//   0x80104078 j 0x80504FB8 Size.adjust_respawn_platform (scales respawn platform by Size.multiplier_table[fp->player])
#include <ef/effect.h>
#include <ft/fighter.h>
#include "rmx.h"

extern EFDesc dEFManagerRebirthHaloEffectDesc;
extern GObj* efManagerMakeEffectForce(EFDesc *effect_desc);
extern f32 rmxSizeMultiplierTable[];

GObj* rmxHP_efManagerRebirthHaloMakeEffect(GObj *fighter_gobj, f32 scale)
{
    GObj *effect_gobj;
    EFStruct *ep;
    DObj *dobj, *child;

    scale *= rmxSizeMultiplierTable[ftGetStruct(fighter_gobj)->player];

    effect_gobj = efManagerMakeEffectForce(&dEFManagerRebirthHaloEffectDesc);

    if (effect_gobj == NULL)
    {
        return NULL;
    }
    ep = efGetStruct(effect_gobj);

    ep->fighter_gobj = fighter_gobj;

    dobj = DObjGetStruct(effect_gobj);
    dobj->user_data.p = ftGetStruct(fighter_gobj)->joints[nFTPartsJointTopN];

    child = DObjGetStruct(effect_gobj)->child;
    child->scale.vec.f.x = child->scale.vec.f.y = child->scale.vec.f.z = scale;

    return effect_gobj;
}
