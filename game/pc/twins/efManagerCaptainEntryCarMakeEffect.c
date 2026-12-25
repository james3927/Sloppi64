/* SRD twin of src/remix/hook-parents/efManagerCaptainEntryCarMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: 49a33b080e8d37dbe2189302f96e5fc968165e1bb549fcba210800089356b3c7
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerCaptainEntryCarMakeEffect -> BSR's efManagerCaptainEntryCarMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerCaptainEntryCarMakeEffect (ef/efmanager.c, ovl2 vram 0x8010356C, rom 0x07ED6C, 384 bytes).
// Sole ROM caller (verified by full 64 MB ROM JAL/J scan): ftCommonAppearSetStatus (0x8013DD14), which passes
// a0 = &fp->entry_pos (s0 + 0x854) and holds s0 = fp.
// Folds all 5 Remix 2.0.1 hooks:
//   0x801035A0 j   0x8053B658 CaptainShared.get_entry_anim_struct_ (Ganondorf spawns & returns NULL; JFalcon/DragonKing/Bowser/Conker EFDesc)
//   0x801035BC j   0x8053B70C CaptainShared.get_entry_file_ptr_ (per-fighter Special2/entry file pointer)
//   0x801035C8 j   0x8053B7E4 CaptainShared.clown_car_animation1 (Bowser/Conker AnimJoint offset)
//   0x801035F4 j   0x8053B814 CaptainShared.clown_car_animation2 (Bowser/Conker child AnimJoint offsets)
//   0x80103670 jal 0x80506640 Size.entry.gfx_._blue_falcon (per-fighter scale & Bowser Y-offset adjustment)
#include <stddef.h>
#include <ef/effect.h>
#include <ft/fighter.h>
#include <reloc_data.h>
#include "rmx.h"

extern EFDesc dEFManagerCaptainEntryCarEffectDesc;
extern GObj* efManagerMakeEffectNoForce(EFDesc *effect_desc);
extern void efManagerSortZNeg(DObj *dobj);
extern void efManagerSortZPos(DObj *dobj);
extern void *gFTDataCaptainSpecial2;

extern EFDesc rmxCapEntryAnimGnd;
extern EFDesc rmxCapEntryAnimJFalcon;
extern EFDesc rmxCapEntryAnimDragonKing;
extern EFDesc rmxCapEntryAnimBowser;
extern EFDesc rmxCapEntryAnimConker;
extern void *rmxGndFileTable[];
extern void *rmxJFalconFileTable[];
extern void *rmxBowserFileTable[];
extern void *rmxConkerFileTable[];
extern f32 rmxSizeMultiplierTable[];

#define RMX_FP(pos) ((FTStruct *)((u8 *)(pos) - offsetof(FTStruct, entry_pos)))

static GObj* rmx_cap_make_effect(Vec3f **posp)
{
    s32 fkind = RMX_FP(*posp)->fkind;
    EFDesc *desc = &dEFManagerCaptainEntryCarEffectDesc;
    GObj *gobj;

    if (fkind == 0x1E) desc = &rmxCapEntryAnimGnd;
    else if (fkind == 0x28) desc = &rmxCapEntryAnimJFalcon;
    else if (fkind == 0x47) desc = &rmxCapEntryAnimDragonKing;
    else if (fkind == 0x34) desc = &rmxCapEntryAnimBowser;
    else if (fkind == 0x38) desc = &rmxCapEntryAnimConker;

    gobj = efManagerMakeEffectNoForce(desc);

    // CaptainShared.get_entry_anim_struct_._gnd: Ganondorf (0x1E) spawns effect then returns NULL.
    if (fkind == 0x1E)
    {
        return NULL;
    }
    return gobj;
}

static void** rmx_cap_entry_file_ptr(Vec3f **posp)
{
    s32 fkind = RMX_FP(*posp)->fkind;
    if (fkind == 0x1E) return RMX_CAR_FILE2(rmxGndFileTable);
    if (fkind == 0x28) return RMX_CAR_FILE2(rmxJFalconFileTable);
    if (fkind == 0x34) return RMX_CAR_FILE2(rmxBowserFileTable);
    if (fkind == 0x38) return RMX_CAR_FILE3(rmxConkerFileTable);
    return &gFTDataCaptainSpecial2;
}

static void rmx_cap_add_anim_all(Vec3f **posp, GObj *effect_gobj, void **file_ptr)
{
    s32 fkind = RMX_FP(*posp)->fkind;
    intptr_t off = (fkind == 0x34) ? 0x248C
                 : ((fkind == 0x38) ? 0x188C : (intptr_t)RMX_LL(llCaptainSpecial2_6200_AnimJoint));
    gcAddAnimJointAll(effect_gobj, lbRelocGetFileData(AObjEvent32**, *file_ptr, off), 0.0F);
}

static intptr_t rmx_cap_anim_node1_off(Vec3f **posp)
{
    s32 fkind = RMX_FP(*posp)->fkind;
    if (fkind == 0x34) return 0x24C0;
    if (fkind == 0x38) return 0x18C0;
    return (intptr_t)RMX_LL(llCaptainSpecial2_6518_AnimJoint);
}

static intptr_t rmx_cap_anim_node2_off(Vec3f **posp)
{
    s32 fkind = RMX_FP(*posp)->fkind;
    if (fkind == 0x34) return 0x2530;
    if (fkind == 0x38) return 0x1930;
    return (intptr_t)RMX_LL(llCaptainSpecial2_6598_AnimJoint);
}

static void rmx_cap_entry_scale(Vec3f **posp, DObj *dobj)
{
    FTStruct *fp = RMX_FP(*posp);
    f32 mult = rmxSizeMultiplierTable[fp->player];
    s32 fkind = fp->fkind;

    if ((fkind == nFTKindCaptain) || (fkind == 0x28))
    {
        dobj->child->scale.vec.f.x = mult;
        dobj->child->scale.vec.f.y = mult;
        dobj->child->scale.vec.f.z = mult;
    }
    else if (fkind == 0x38)
    {
        dobj->scale.vec.f.x = mult;
        dobj->scale.vec.f.y = mult;
        dobj->scale.vec.f.z = mult;
    }
    else if (fkind == 0x34)
    {
        dobj->translate.vec.f.y += (576.0F - (576.0F * mult));
        dobj->child->scale.vec.f.x = mult;
        dobj->child->scale.vec.f.y = mult;
        dobj->child->scale.vec.f.z = mult;
    }
}

GObj* rmxHP_efManagerCaptainEntryCarMakeEffect(Vec3f *pos, s32 lr)
{
    DObj *node_dobj;
    GObj *effect_gobj;
    DObj *dobj;
    void **file_ptr;
    intptr_t anim1_off;
    intptr_t anim2_off;
    s32 i;

    effect_gobj = rmx_cap_make_effect(&pos);

    if (effect_gobj == NULL)
    {
        return NULL;
    }
    dobj = DObjGetStruct(effect_gobj);
    file_ptr = rmx_cap_entry_file_ptr(&pos);

    rmx_cap_add_anim_all(&pos, effect_gobj, file_ptr);

    node_dobj = dobj->child->child->child;
    anim1_off = rmx_cap_anim_node1_off(&pos);
    anim2_off = rmx_cap_anim_node2_off(&pos);

    for (i = nFTPartsJointCommonStart; i > 0; i--)
    {
        gcAddXObjForDObjFixed(node_dobj, nGCMatrixKindRecalcRotRpyRSca, 0);
        gcAddDObjAnimJoint(node_dobj, lbRelocGetFileData(AObjEvent32*, *file_ptr, anim1_off), 0.0F);

        node_dobj = node_dobj->sib_next;

        gcAddDObjAnimJoint(node_dobj, lbRelocGetFileData(AObjEvent32*, *file_ptr, anim2_off), 0.0F);

        node_dobj = node_dobj->sib_next;
    }
    gcPlayAnimAll(effect_gobj);

    dobj->translate.vec.f = *pos;

    rmx_cap_entry_scale(&pos, dobj);

    if (lr == -1)
    {
        dobj->rotate.vec.f.y = F_CLC_DTOR32(180.0F);
    }
    if (DObjGetStruct(effect_gobj)->rotate.vec.f.y == F_CLC_DTOR32(0.0F))
    {
        efManagerSortZNeg(dobj->child);
    }
    else efManagerSortZPos(dobj->child);

    return effect_gobj;
}
