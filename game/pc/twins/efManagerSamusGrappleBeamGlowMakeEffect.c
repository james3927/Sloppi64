/* SRD twin of src/remix/hook-parents/efManagerSamusGrappleBeamGlowMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: e218a822d09d7edcdbfa70ae1c1d53c083aac8b08d4c66a701124360d89a150d
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerSamusGrappleBeamGlowMakeEffect -> BSR's efManagerSamusGrappleBeamGlowMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerSamusGrappleBeamGlowMakeEffect (ef/efmanager.c, ovl2 vram 0x80101E80, rom 0x07D680, 88 bytes).
// Folds Remix 2.0.1 hook:
//   0x80101E88 j 0x8053EB00 SamusShared.get_grapple_anim_gfx_struct (uses Dark Samus EFDesc when fp->fkind == 0x22)
#include <ef/effect.h>
#include <ft/fighter.h>
#include "rmx.h"

extern EFDesc dEFManagerSamusGrappleBeamEffectDesc;
extern GObj* efManagerMakeEffectNoForce(EFDesc *effect_desc);
extern EFDesc rmxDSamusGrappleDesc;

GObj* rmxHP_efManagerSamusGrappleBeamGlowMakeEffect(GObj *fighter_gobj)
{
    EFDesc *desc = (ftGetStruct(fighter_gobj)->fkind == 0x22) ? &rmxDSamusGrappleDesc : &dEFManagerSamusGrappleBeamEffectDesc;
    GObj *effect_gobj = efManagerMakeEffectNoForce(desc);
    EFStruct *ep;
    DObj *dobj;

    if (effect_gobj == NULL)
    {
        return NULL;
    }
    ep = efGetStruct(effect_gobj);

    ep->fighter_gobj = fighter_gobj;

    dobj = DObjGetStruct(effect_gobj);

    dobj->user_data.p = ftGetStruct(fighter_gobj)->joints[23];

    return effect_gobj;
}
