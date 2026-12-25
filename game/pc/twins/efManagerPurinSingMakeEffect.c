/* SRD twin of src/remix/hook-parents/efManagerPurinSingMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: a24b3c9ee9361d54b359c3d8ac70b78d704dc82a478def6068f28318e6f3eebd
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerPurinSingMakeEffect -> BSR's efManagerPurinSingMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerPurinSingMakeEffect (0x801020F4). Folds PokemonAnnouncer.sing_announcement_ (site 0x80102100, fragment 0x805104EC).
#include <ef/effect.h>
#include <ft/fighter.h>
#include <it/item.h>
#include <wp/weapon.h>
#include <sc/scene.h>
#include <reloc_data.h>
#include "rmx.h"

extern EFDesc dEFManagerPurinSingEffectDesc;
extern GObj* efManagerMakeEffectForce(EFDesc *effect_desc);

extern s32 rmxAnnouncerToggle(void);                      // PokemonAnnouncer.toggle_announcer_
extern u64 rmxAnnouncerMain(s32, s32, u32 *);             // PokemonAnnouncer.announcer_main_
extern u32 rmxSingCall;                                   // PokemonAnnouncer.sing_call

// 0x801020F4
GObj* rmxHP_efManagerPurinSingMakeEffect(GObj *fighter_gobj)
{
    GObj *effect_gobj;
    DObj *dobj, *sibling_dobj;
    EFStruct *ep;
    union
    {
        u64 both;
        struct { u32 v0; u32 v1; } reg;
    } call;

    // PokemonAnnouncer.sing_announcement_: announcer_main_ returns v0 (nonzero: no sound) and the sound id in v1
    if (rmxAnnouncerToggle() == 0)
    {
        call.both = RMX_HEAL_CALL(rmxAnnouncerMain, 3, 1, &rmxSingCall);

        if (call.reg.v0 == 0)
        {
            func_800269C0_275C0(call.reg.v1);
        }
    }
    effect_gobj = efManagerMakeEffectForce(&dEFManagerPurinSingEffectDesc);

    if (effect_gobj == NULL)
    {
        return NULL;
    }
    ep = efGetStruct(effect_gobj);
    ep->fighter_gobj = fighter_gobj;

    dobj = DObjGetStruct(effect_gobj);
    dobj->user_data.p = ftGetStruct(fighter_gobj)->joints[nFTPartsJointTopN];

    sibling_dobj = dobj->child;

    gcAddXObjForDObjFixed(sibling_dobj, 0x46, 0);

    sibling_dobj = dobj->child->sib_next;

    gcAddXObjForDObjFixed(sibling_dobj, nGCMatrixKindRotRpyR, 0);

    sibling_dobj = sibling_dobj->child;

    gcAddXObjForDObjFixed(sibling_dobj, 0x2A, 0);

    sibling_dobj = sibling_dobj->sib_next;

    gcAddXObjForDObjFixed(sibling_dobj, 0x2A, 0);

    sibling_dobj = sibling_dobj->sib_next;

    gcAddXObjForDObjFixed(sibling_dobj, 0x2A, 0);

    return effect_gobj;
}
