/* SRD twin of src/remix/hook-parents/efManagerYoshiEggEscapeMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: 47fd0d74e446ccb2401f45e9683c82e399e9569228be29166a003aa3d268fc30
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerYoshiEggEscapeMakeEffect -> BSR's efManagerYoshiEggEscapeMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerYoshiEggEscapeMakeEffect (ef/efmanager.c, ovl2 vram 0x80103150, rom 0x07E950, 144 bytes).
// Patch: site 0x8010318C -> jal 0x804E08E4 (Shield.alter_yoshi_egg_color_._shield_roll),
//        delay slot 0x80103190 inline lw a2, 0x24(sp) (= fp).
#include <ef/effect.h>
#include <ft/fighter.h>
#include "rmx.h"

extern EFDesc dEFManagerYoshiEggEscapeEffectDesc;
extern MObjSub RMX_XN(rmxShieldEggMObjDesc);
extern u32 RMX_XN(rmxShieldStateTable)[];
extern u8 *RMX_XN(rmxCostumeShieldColor)[];
extern u16 rmxShieldEggDefaultTable[];

static void efManagerYoshiEggAlterColor(GObj *effect_gobj, FTStruct *fp)
{
    DObj *dobj = DObjGetStruct(effect_gobj);
    RMX_EGG_DL(dobj);
    MObj *mobj;
    u32 state;
    s32 color_idx;

    RMX_EGG_LOAD_CMD();
    RMX_EGG_LOAD_ADDR();

    RMX_EGG_ATTACH(dobj, mobj);
    state = RMX_EGG_STATE(fp);

    if (state == 0x10)
    {
        color_idx = 0;
    }
    else if (state == 0x11)
    {
        color_idx = RMX_EGG_COSTUME(fp);
    }
    else
    {
        color_idx = rmxShieldEggDefaultTable[fp->fkind];
    }
    mobj->palette_id = (f32)color_idx;
}

GObj* rmxHP_efManagerYoshiEggEscapeMakeEffect(GObj *fighter_gobj)
{
    FTStruct *fp;
    EFStruct *ep;
    GObj *effect_gobj;
    DObj *dobj;

    fp = ftGetStruct(fighter_gobj);

    effect_gobj = efManagerMakeEffectForce(&dEFManagerYoshiEggEscapeEffectDesc);

    if (effect_gobj == NULL)
    {
        return NULL;
    }
    ftParamHideModelPartAll(fighter_gobj);

    efManagerYoshiEggAlterColor(effect_gobj, fp);

    fp->is_effect_attach = TRUE;

    ep = efGetStruct(effect_gobj);

    ep->fighter_gobj = fighter_gobj;

    dobj = DObjGetStruct(effect_gobj);

    dobj->scale.vec.f.x = dobj->scale.vec.f.y = 1.5F;

    dobj->user_data.p = ftGetStruct(fighter_gobj)->joints[5];

    return effect_gobj;
}
