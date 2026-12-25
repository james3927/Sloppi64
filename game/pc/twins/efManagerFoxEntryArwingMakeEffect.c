/* SRD twin of src/remix/hook-parents/efManagerFoxEntryArwingMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: 4a41e3e8f0b9a6775d0ca436deac5d03b2a209e6519cbad5b751fa8ce1cf5eb0
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerFoxEntryArwingMakeEffect -> BSR's efManagerFoxEntryArwingMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerFoxEntryArwingMakeEffect (ef/efmanager.c, ovl2 vram 0x801037EC, rom 0x07EFEC, 300 bytes).
// Sole ROM caller (verified by full 64 MB ROM JAL/J scan): ftCommonAppearSetStatus (0x8013DC8C), which passes
// a0 = &fp->entry_pos (s0 + 0x854) and holds s0 = fp.
// Folds all 4 Remix 2.0.1 hooks:
//   0x80103804 j   0x805561F4 Wolf.wolfen_entry (Wolf 0x37 EFDesc)
//   0x8010385C j   0x8055622C Wolf.wolfen_entry_2 (Wolf Special3 file & AnimJoint 0x284C)
//   0x80103888 j   0x80556270 Wolf.wolfen_entry_3 (Wolf/Slippy Special2 file & R/L AnimJoints)
//   0x801038F0 jal 0x80506464 Size.arwing.update_routine_._initialize (stores fp at effect_gobj+0x40)
#include <stddef.h>
#include <ef/effect.h>
#include <ft/fighter.h>
#include <reloc_data.h>
#include "rmx.h"

extern EFDesc dEFManagerFoxEntryArwingEffectDesc;
extern GObj* efManagerMakeEffectNoForce(EFDesc *effect_desc);
extern void efManagerSortZNeg(DObj *dobj);
extern void *gFTDataFoxSpecial2;
extern void *gFTDataFoxSpecial3;

extern EFDesc rmxWolfEntryAnimStruct;
extern void *rmxWolfFileTable[];
extern void *rmxSlippyFileTable[];

#define RMX_FP(pos) ((FTStruct *)((u8 *)(pos) - offsetof(FTStruct, entry_pos)))

static EFDesc* rmx_fox_entry_desc(Vec3f **posp)
{
    if (RMX_FP(*posp)->fkind == 0x37)
    {
        return &rmxWolfEntryAnimStruct;
    }
    return &dEFManagerFoxEntryArwingEffectDesc;
}

static AObjEvent32* rmx_fox_entry_sp3_anim(Vec3f **posp)
{
    if (RMX_FP(*posp)->fkind == 0x37)
    {
        return lbRelocGetFileData(AObjEvent32*, RMX_ARWING_WING(), 0x284C);
    }
    return lbRelocGetFileData(AObjEvent32*, gFTDataFoxSpecial3, RMX_LL(llFoxSpecial3_2E74_AnimJoint));
}

static AObjEvent32** rmx_fox_entry_sp2_anim(Vec3f **posp, s32 lr)
{
    s32 fkind = RMX_FP(*posp)->fkind;
    void *file;
    intptr_t off;

    if (fkind == 0x37)
    {
        file = RMX_ARWING_BODY(rmxWolfFileTable);
        off = (lr == +1) ? 0x0F74 : 0x0B24;
    }
    else if (fkind == 0x43)
    {
        file = RMX_ARWING_BODY(rmxSlippyFileTable);
        off = (lr == +1) ? (intptr_t)RMX_LL(llFoxSpecial2EntryArwingRAnimJoint) : (intptr_t)RMX_LL(llFoxSpecial2EntryArwingLAnimJoint);
    }
    else
    {
        file = gFTDataFoxSpecial2;
        off = (lr == +1) ? (intptr_t)RMX_LL(llFoxSpecial2EntryArwingRAnimJoint) : (intptr_t)RMX_LL(llFoxSpecial2EntryArwingLAnimJoint);
    }
    return lbRelocGetFileData(AObjEvent32**, file, off);
}

GObj* rmxHP_efManagerFoxEntryArwingMakeEffect(Vec3f *pos, s32 lr)
{
    GObj *effect_gobj;
    DObj *dobj;
    DObj *what;

    effect_gobj = efManagerMakeEffectNoForce(rmx_fox_entry_desc(&pos));

    if (effect_gobj == NULL)
    {
        return NULL;
    }

    dobj = DObjGetStruct(effect_gobj);
    what = dobj->child->child->child->sib_next->sib_next->sib_next->sib_next->sib_next->sib_next->child;

    gcAddXObjForDObjFixed(what, 0x2C, 0);
    gcAddDObjAnimJoint(what, rmx_fox_entry_sp3_anim(&pos), 0.0F);
    lbCommonAddDObjAnimJointAll(dobj->child, rmx_fox_entry_sp2_anim(&pos, lr), 0.0F);

    gcPlayAnimAll(effect_gobj);

    dobj->translate.vec.f = *pos;

    // Size.arwing.update_routine_._initialize: store fp into effect_gobj + 0x40
    RMX_ARWING_BIND();

    efManagerSortZNeg(dobj->child);

    return effect_gobj;
}
