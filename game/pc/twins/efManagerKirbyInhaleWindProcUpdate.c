/* SRD twin of src/remix/hook-parents/efManagerKirbyInhaleWindProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: da4b130fbbaabb6dd9a89f7a694a4322085f226dbf59855e73ec688fe06177be
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerKirbyInhaleWindProcUpdate -> BSR's efManagerKirbyInhaleWindProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerKirbyInhaleWindProcUpdate
#include <ef/effect.h>
#include <ft/fighter.h>
#include <it/item.h>
#include <wp/weapon.h>
#include <sc/scene.h>
#include <reloc_data.h>
#include "rmx.h"

void rmxHP_efManagerKirbyInhaleWindProcUpdate(GObj *effect_gobj)
{
    EFStruct *ep = efGetStruct(effect_gobj);
    LBTransform *xf = ep->xf;
    FTStruct *fp = ftGetStruct(ep->fighter_gobj);
    RMX_LH(f32, rmxSizeMultiplierTable, 0x80504F54);
    f32 multiplier = rmxSizeMultiplierTable[fp->player];
    f32 x_offset = fp->lr * 800.0F * multiplier;
    f32 y_offset = 230.0F * multiplier;

    xf->translate = DObjGetStruct(ep->fighter_gobj)->translate.vec.f;

    xf->scale.x = multiplier;
    xf->scale.y = multiplier;
    xf->scale.z = multiplier;

    xf->translate.x += x_offset;
    xf->translate.y += y_offset;
}
