/* SRD twin of src/remix/hook-parents/efManagerNessPsychicMagnetMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: 03fae5e4505f1aa5ee35535db3bd4560365f24229888836ea2684c27b92724c1
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerNessPsychicMagnetMakeEffect -> BSR's efManagerNessPsychicMagnetMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerNessPsychicMagnetMakeEffect
// Folds Lucas.dsp_graphic_position_fix_ (Lucas: x translation 240 * lr) and Size.ness.dsp.update_routine_._initialize
// (scale and x/y offsets times Size.multiplier_table[port]). The _initialize entry does not call gcPlayAnimAll; only
// the per-frame _update entry does, so the draft's call here was the divergence on hp-lucas-v0 (frame 558).
#include <ef/effect.h>
#include <ft/fighter.h>
#include <it/item.h>
#include <wp/weapon.h>
#include <sc/scene.h>
#include <reloc_data.h>
#include "rmx.h"

extern EFDesc dEFManagerNessPsychicMagnetEffectDesc;
extern GObj* efManagerMakeEffectForce(EFDesc *effect_desc);

GObj* rmxHP_efManagerNessPsychicMagnetMakeEffect(GObj *fighter_gobj)
{
    GObj *effect_gobj;
    EFStruct *ep;
    DObj *dobj;
    FTStruct *fp;

    effect_gobj = efManagerMakeEffectForce(RMX_MAGNET_DESC(dEFManagerNessPsychicMagnetEffectDesc));

    if (effect_gobj == NULL)
    {
        return NULL;
    }
    ep = efGetStruct(effect_gobj);

    ep->fighter_gobj = fighter_gobj;

    dobj = DObjGetStruct(effect_gobj);

    fp = ftGetStruct(fighter_gobj);

    if (fp->fkind == 0x26)
    {
        dobj->child->translate.vec.f.x = 240.0F * (f32)fp->lr;
    }

    dobj->user_data.p = fp->joints[nFTPartsJointTopN];

    {
        DObj *dobj2 = dobj->child;
        f32 mult = RMX_MAGNET_SIZE(RMX_RA(0x80504F54), fp->player);

        dobj2->scale.vec.f.x *= mult;
        dobj2->scale.vec.f.y *= mult;
        dobj2->scale.vec.f.z *= mult;

        dobj2->translate.vec.f.x *= mult;
        dobj2->translate.vec.f.y *= mult;
    }

    return effect_gobj;
}

