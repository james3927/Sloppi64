/* SRD twin of src/remix/hook-parents/efManagerNessPKThunderTrailMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: 9718a8ce882beb8cbc54d0e4c0e9a50976a1dab454462d774eadef64b5d2f839
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerNessPKThunderTrailMakeEffect -> BSR's efManagerNessPKThunderTrailMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerNessPKThunderTrailMakeEffect (vanilla 0x80102848, ovl2). One Remix patch: NessShared.get_pkthunder_anim_struct3_ at 0x80102858 picks the effect desc by fighter kind (0x25 -> 0x8053CAC0, 0x26 -> 0x8053CAF0, else the vanilla desc). Live-in t7 = fp, loaded by the vanilla `lw t7, 0x84(a0)` just before the `j`.
#include <ef/effect.h>
#include <ft/fighter.h>
#include <it/item.h>
#include <wp/weapon.h>
#include <sc/scene.h>
#include <reloc_data.h>
#include "rmx.h"

extern EFDesc dEFManagerNessPKThunderTrailEffectDesc;
extern EFDesc rmxNessTrailDescJNess;
extern EFDesc rmxNessTrailDescLucas;

GObj* rmxHP_efManagerNessPKThunderTrailMakeEffect(GObj *fighter_gobj)
{
    GObj *effect_gobj;
    FTStruct *fp;
    EFStruct *ep;
    WPStruct *wp;
    EFDesc *effect_desc;

    fp = ftGetStruct(fighter_gobj);

    if (fp->fkind == 0x25)
    {
        effect_desc = &rmxNessTrailDescJNess;
    }
    else if (fp->fkind == 0x26)
    {
        effect_desc = &rmxNessTrailDescLucas;
    }
    else
    {
        effect_desc = &dEFManagerNessPKThunderTrailEffectDesc;
    }

    effect_gobj = efManagerMakeEffectNoForce(effect_desc);

    if (effect_gobj == NULL)
    {
        return NULL;
    }
    ep = efGetStruct(effect_gobj);

    ep->effect_vars.pkthunder.owner_gobj = fighter_gobj;
    ep->effect_vars.pkthunder.status = nWPNessPKThunderStatusActive;

    DObjGetStruct(effect_gobj)->translate.vec.f.z = 0.0F;

    wp = wpGetStruct(fp->status_vars.ness.specialhi.pkthunder_gobj);

    wp->weapon_vars.pkthunder.trail_gobj[ARRAY_COUNT(wp->weapon_vars.pkthunder.trail_gobj) - 1] = effect_gobj;

    efManagerNessPKThunderTrailProcUpdate(effect_gobj);

    return effect_gobj;
}
