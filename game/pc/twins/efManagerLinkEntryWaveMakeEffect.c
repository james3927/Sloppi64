/* SRD twin of src/remix/hook-parents/efManagerLinkEntryWaveMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: b7c8341aa895bc61276158762aa73fe50c50dfac7a9ad1a629f0c71fe62d066a
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerLinkEntryWaveMakeEffect -> BSR's efManagerLinkEntryWaveMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerLinkEntryWaveMakeEffect (ef/efmanager.c, ovl2 vram 0x80102AE4, rom 0x07E2E4, 92 bytes).
// Sole ROM caller (verified by full 64 MB ROM JAL/J scan): ftCommonAppearSetStatus (0x8013DCCC), which passes
// a0 = &fp->entry_pos (0x8013DC18: addiu a0, s0, 0x854) and holds s0 = fp.
// Folds both Remix 2.0.1 hooks:
//   0x80102AE8 j   0x8053ABF0 LinkShared.get_entry_anim_struct_1 (selects character EFDesc or skips for Goemon/Ebi)
//   0x80102B28 jal 0x805066CC Size.entry.gfx_._link_ground_gfx (skips z-store for Banjo, sets user_data & size routine)
#include <stddef.h>
#include <ef/effect.h>
#include <ft/fighter.h>
#include "rmx.h"

extern EFDesc dEFManagerLinkEntryWaveEffectDesc;
extern GObj* efManagerMakeEffectNoForce(EFDesc *effect_desc);

extern EFDesc rmxLinkEntryAnim1YLink;
extern EFDesc rmxLinkEntryAnim1Marth;
extern EFDesc rmxLinkEntryAnim1Roy;
extern EFDesc rmxLinkEntryAnim1Marina;
extern EFDesc rmxLinkEntryAnim1Banjo;
extern void rmxSizeEntryGfxUpdateRoutine(GObj *effect_gobj);

GObj* rmxHP_efManagerLinkEntryWaveMakeEffect(Vec3f *pos)
{
    FTStruct *fp = RMX_ENTRY_OWNER(pos);
    s32 fkind = fp->fkind;
    EFDesc *desc;
    GObj *effect_gobj;
    DObj *dobj;

    if (fkind == 0x3A) desc = &rmxLinkEntryAnim1Marth;
    else if (fkind == 0x4A) desc = &rmxLinkEntryAnim1Roy;
    else if (fkind == 0x1F) desc = &rmxLinkEntryAnim1YLink;
    else if (fkind == 0x3F) desc = &rmxLinkEntryAnim1Marina;
    else if (fkind == 0x44) desc = &rmxLinkEntryAnim1Banjo;
    else if ((fkind == 0x41) || (fkind == 0x46)) return NULL;
    else desc = &dEFManagerLinkEntryWaveEffectDesc;

    effect_gobj = efManagerMakeEffectNoForce(desc);

    if (effect_gobj == NULL)
    {
        return NULL;
    }

    dobj = DObjGetStruct(effect_gobj);
    dobj->translate.vec.f.x = pos->x;
    dobj->translate.vec.f.y = pos->y;

    // Size.entry.gfx_._link_ground_gfx
    if (fp->fkind != 0x44)
    {
        dobj->translate.vec.f.z = pos->z;
    }
    RMX_LINK_WAVE_ROOT();
    RMX_LINK_WAVE_UPDATE();
    RMX_LINK_WAVE_OWNER();

    return effect_gobj;
}
