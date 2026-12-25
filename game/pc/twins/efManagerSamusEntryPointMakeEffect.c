/* SRD twin of src/remix/hook-parents/efManagerSamusEntryPointMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: 3b1dbd5382d08a31e936d891ef1990a82cbb501d3f0e389ec0979325ad849a52
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerSamusEntryPointMakeEffect -> BSR's efManagerSamusEntryPointMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerSamusEntryPointMakeEffect (ef/efmanager.c, ovl2 vram 0x80103474, rom 0x07EC74, 92 bytes).
// Sole ROM caller (verified by full 64 MB ROM JAL/J/u32 scan): ftCommonAppearSetStatus (rom 0x0B86FC),
// which passes a0 = &fp->entry_pos (s0 + 0x854) and holds s0 = fp.
// Folds both Remix 2.0.1 hooks:
//   0x8010347C j   0x8053EABC SamusShared.get_entry_anim_gfx_struct (Crash 0x48 & DSamus 0x22 EFDesc)
//   0x801034B8 jal 0x80506614 Size.entry.gfx_._top_joint (scales dobj by Size.multiplier_table[fp->player])
#include <stddef.h>
#include <ef/effect.h>
#include <ft/fighter.h>
#include "rmx.h"

extern EFDesc dEFManagerSamusEntryPointEffectDesc;
extern GObj* efManagerMakeEffectNoForce(EFDesc *effect_desc);

extern EFDesc rmxSamusEntryCrashDesc;
extern EFDesc rmxSamusEntryDSamusDesc;
extern f32 rmxSizeMultiplierTable[];

GObj* rmxHP_efManagerSamusEntryPointMakeEffect(Vec3f *pos)
{
    FTStruct *fp = RMX_ENTRY_OWNER(pos);
    s32 fkind = fp->fkind;
    EFDesc *desc;
    GObj *effect_gobj;
    DObj *dobj;

    if (fkind == 0x48) desc = &rmxSamusEntryCrashDesc;
    else if (fkind == 0x22) desc = &rmxSamusEntryDSamusDesc;
    else desc = &dEFManagerSamusEntryPointEffectDesc;

    effect_gobj = efManagerMakeEffectNoForce(desc);

    if (effect_gobj == NULL)
    {
        return NULL;
    }
    dobj = DObjGetStruct(effect_gobj);
    dobj->translate.vec.f = *pos;

    {
        f32 mult = rmxSizeMultiplierTable[fp->player];
        dobj->scale.vec.f.x = mult;
        dobj->scale.vec.f.y = mult;
        dobj->scale.vec.f.z = mult;
    }

    return effect_gobj;
}
