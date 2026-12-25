/* SRD twin of src/remix/hook-parents/efManagerLinkEntryBeamMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: 019c8bafc3acb7538a4bdc327f9fdeacbc51709e4e806e75bd3ae4cdcb85fc76
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerLinkEntryBeamMakeEffect -> BSR's efManagerLinkEntryBeamMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerLinkEntryBeamMakeEffect (ef/efmanager.c, ovl2 vram 0x80102B40, rom 0x07E340, 92 bytes).
// Sole ROM caller (verified by full 64 MB ROM JAL/J scan): ftCommonAppearSetStatus (0x8013DCD4), which passes
// a0 = &fp->entry_pos (0x8013DC18: addiu a0, s0, 0x854) and holds s0 = fp.
// Folds both Remix 2.0.1 hooks:
//   0x80102B44 j   0x8053ACA0 LinkShared.get_entry_anim_struct_2 (selects character EFDesc)
//   0x80102B84 jal 0x80506580 Size.entry.gfx_._entry_shaft (scales entry beam by Size.multiplier_table or installs scaled render/update routine)
#include <stddef.h>
#include <ef/effect.h>
#include <ft/fighter.h>
#include "rmx.h"

extern EFDesc dEFManagerLinkEntryBeamEffectDesc;
extern GObj* efManagerMakeEffectNoForce(EFDesc *effect_desc);

extern EFDesc rmxLinkEntryAnim2YLink;
extern EFDesc rmxLinkEntryAnim2Marth;
extern EFDesc rmxLinkEntryAnim2Roy;
extern EFDesc rmxLinkEntryAnim2Marina;
extern EFDesc rmxLinkEntryAnim2Goemon;
extern EFDesc rmxLinkEntryAnim2Ebi;
extern EFDesc rmxLinkEntryAnim2Banjo;
extern f32 rmxSizeMultiplierTable[];
extern void rmxSizeEntryGfxUpdateRoutine(GObj *effect_gobj);
extern void rmxSizeEntryGfxScaledRenderRoutine(GObj *effect_gobj);

GObj* rmxHP_efManagerLinkEntryBeamMakeEffect(Vec3f *pos)
{
    FTStruct *fp = RMX_ENTRY_OWNER(pos);
    s32 fkind = fp->fkind;
    EFDesc *desc;
    GObj *effect_gobj;
    DObj *dobj;

    if (fkind == 0x3A) desc = &rmxLinkEntryAnim2Marth;
    else if (fkind == 0x4A) desc = &rmxLinkEntryAnim2Roy;
    else if (fkind == 0x1F) desc = &rmxLinkEntryAnim2YLink;
    else if (fkind == 0x3F) desc = &rmxLinkEntryAnim2Marina;
    else if (fkind == 0x44) desc = &rmxLinkEntryAnim2Banjo;
    else if (fkind == 0x41) desc = &rmxLinkEntryAnim2Goemon;
    else if (fkind == 0x46) desc = &rmxLinkEntryAnim2Ebi;
    else desc = &dEFManagerLinkEntryBeamEffectDesc;

    effect_gobj = efManagerMakeEffectNoForce(desc);

    if (effect_gobj == NULL)
    {
        return NULL;
    }
    dobj = DObjGetStruct(effect_gobj);

    dobj->translate.vec.f = *pos;

    fkind = fp->fkind;
    if ((fkind == 0x05) || (fkind == 0x27) || (fkind == 0x23) || (fkind == 0x1F))
    {
        f32 mult = rmxSizeMultiplierTable[fp->player];
        dobj->scale.vec.f.x = mult;
        dobj->scale.vec.f.z = mult;
    }
    else if (fkind == 0x3F)
    {
        RMX_LINK_MARINA_ROOT();
        RMX_LINK_MARINA_SLOT();
        RMX_LINK_MARINA_UPDATE();
        RMX_LINK_MARINA_OWNER();
    }
    else if ((fkind == 0x41) || (fkind == 0x46))
    {
        RMX_LINK_BEAM_OWNER();
        RMX_LINK_BEAM_UPDATE();
    }
    else
    {
        f32 mult;
        if (fkind == 0x44)
        {
            dobj = dobj->child;
        }
        mult = rmxSizeMultiplierTable[fp->player];
        dobj->scale.vec.f.x = mult;
        dobj->scale.vec.f.y = mult;
        dobj->scale.vec.f.z = mult;
    }

    return effect_gobj;
}
