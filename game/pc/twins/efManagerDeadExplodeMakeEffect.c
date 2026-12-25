/* SRD twin of src/remix/hook-parents/efManagerDeadExplodeMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: 6456064e963212cd529acb19e0469cf8305b78b3273f22b40fdee97c6882a97b
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerDeadExplodeMakeEffect -> BSR's efManagerDeadExplodeMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerDeadExplodeMakeEffect (vanilla 0x801021C0, ovl2, ROM 0x07D9C0, 532 bytes).
// Folded Remix 2.0.1 patches:
//   0x801021C4  Accessibility.blastzone_explode_gfx (0x80517104, 40 B): skips explosion if toggle == 1.
//   0x80102218  Accessibility.blastzone_explode_gfx.check_toggle_scale_prts (0x80517160, 68 B): scales particle x/y to 0.75F if toggle == 2.
//   0x801022CC  Accessibility.blastzone_explode_gfx.check_toggle_scale_env (0x8051712C, 52 B): scales dobj x/y to 0.64F if toggle == 2.
#include <ef/effect.h>
#include <ft/fighter.h>
#include <it/item.h>
#include <wp/weapon.h>
#include <sc/scene.h>
#include <reloc_data.h>
#include "rmx.h"

extern u8 dEFManagerDeadExplodeEnvColorSiblingR[];
extern u8 dEFManagerDeadExplodeEnvColorSiblingG[];
extern u8 dEFManagerDeadExplodeEnvColorSiblingB[];
extern u8 dEFManagerDeadExplodeEnvColorChildR[];
extern u8 dEFManagerDeadExplodeEnvColorChildG[];
extern u8 dEFManagerDeadExplodeEnvColorChildB[];
extern f32 dEFManagerDeadExplodeRotateD[];
extern u8 dEFManagerDeadExplodeGenID[];
extern intptr_t dEFManagerDeadExplodeMatAnimJoints[];
extern EFDesc dEFManagerDeadExplodeEffectDesc;
extern s32 gEFManagerParticleBankID;
extern GObj* efManagerMakeEffectForce(EFDesc *effect_desc);
extern u32 rmxToggleBlastzoneGfx[];

GObj* rmxHP_efManagerDeadExplodeMakeEffect(Vec3f *pos, s32 player, u32 type)
{
    s32 unused[4];
    GObj *effect_gobj;
    LBParticle *pc;
    LBTransform *xf;
    DObj *dobj;
    DObj *child_dobj;
    DObj *sibling_dobj;
    u8 index;
    volatile u32 *tbase = rmxToggleBlastzoneGfx;

    {
        volatile s32 d0 = (s32)tbase[1] + (-1);
        if (d0 == 0)
        {
            return NULL;
        }
    }

    index = ((type % 2) * GMCOMMON_PLAYERS_MAX) + player;

    pc = lbParticleMakeScriptID(gEFManagerParticleBankID | LBPARTICLE_MASK_GENLINK(1), dEFManagerDeadExplodeGenID[index]);

    if (pc != NULL)
    {
        xf = lbParticleAddTransformForStruct(pc, nLBTransformStatusReady);

        if (xf != NULL)
        {
            {
                volatile s32 neg2 = -2;
                if (((s32)tbase[1] + neg2) == 0)
                {
                    xf->scale.x = 0.75F;
                    xf->scale.y = 0.75F;
                }
            }
            LBParticleProcessStruct(pc);

            if (xf->users_num == 0)
            {
                return NULL;
            }
            xf->translate = *pos;

            xf->rotate.z = F_CLC_DTOR32(dEFManagerDeadExplodeRotateD[type]);
        }
        else lbParticleEjectStruct(pc);
    }
    dEFManagerDeadExplodeEffectDesc.o_matanim_joint = dEFManagerDeadExplodeMatAnimJoints[player];

    effect_gobj = efManagerMakeEffectForce(&dEFManagerDeadExplodeEffectDesc);

    if (effect_gobj == NULL)
    {
        return NULL;
    }
    dobj = DObjGetStruct(effect_gobj);
    {
        volatile s32 neg2 = -2;
        if (((s32)tbase[1] + neg2) == 0)
        {
            dobj->scale.vec.f.x = 0.64F;
            dobj->scale.vec.f.y = 0.64F;
        }
    }
    dobj->translate.vec.f = *pos;

    child_dobj = dobj->child;

    dobj->rotate.vec.f.z = F_CLC_DTOR32(dEFManagerDeadExplodeRotateD[type]);

    sibling_dobj = dobj->child->sib_next->sib_next;

    sibling_dobj->mobj->sub.envcolor.s.r = dEFManagerDeadExplodeEnvColorSiblingR[player];
    sibling_dobj->mobj->sub.envcolor.s.g = dEFManagerDeadExplodeEnvColorSiblingG[player];
    sibling_dobj->mobj->sub.envcolor.s.b = dEFManagerDeadExplodeEnvColorSiblingB[player];

    sibling_dobj->mobj->sub.flags |= MOBJ_FLAG_ENVCOLOR;

    child_dobj->mobj->sub.envcolor.s.r = dEFManagerDeadExplodeEnvColorChildR[player];
    child_dobj->mobj->sub.envcolor.s.g = dEFManagerDeadExplodeEnvColorChildG[player];
    child_dobj->mobj->sub.envcolor.s.b = dEFManagerDeadExplodeEnvColorChildB[player];

    child_dobj->mobj->sub.flags |= MOBJ_FLAG_ENVCOLOR;

    return effect_gobj;
}
