/* SRD twin of src/remix/hook-parents/efManagerFoxReflectorMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: c7be9c8c7dc4f07e1c508ce8389405346a863c57915806a8bf9e7b29e3cfdd32
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerFoxReflectorMakeEffect -> BSR's efManagerFoxReflectorMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerFoxReflectorMakeEffect (vanilla 0x80100FA4, ovl2, 100 bytes; one Remix patch at 0x80100FB4, a live-in v1 = fp from the caller; the vanilla `lui a0, 0x8013` before the `j` is dead)
#include <ef/effect.h>
#include <ft/fighter.h>
#include <it/item.h>
#include <wp/weapon.h>
#include <sc/scene.h>
#include <reloc_data.h>
#include "rmx.h"

GObj* rmxHP_efManagerFoxReflectorMakeEffect(GObj *fighter_gobj)
{
    GObj *effect_gobj;
    EFStruct *ep;
    EFDesc *desc;

    if (ftGetStruct(fighter_gobj)->fkind == 0x37)
    {
        desc = (EFDesc *)RMX_RA(0x80555F20);
    }
    else if (ftGetStruct(fighter_gobj)->fkind == 0x43)
    {
        desc = (EFDesc *)RMX_RA(0x80556090);
    }
    else
    {
        desc = (EFDesc *)RMX_VS(0x8012E0EC, dEFManagerFoxReflectorEffectDesc);
    }

    effect_gobj = efManagerMakeEffectForce(desc);

    if (effect_gobj == NULL)
    {
        return NULL;
    }
    ep = efGetStruct(effect_gobj);

    ep->fighter_gobj = fighter_gobj;

    DObjGetStruct(effect_gobj)->user_data.p = ftGetStruct(fighter_gobj)->joints[nFTPartsJointTopN];

    ep->effect_vars.reflector.index = 0;
    ep->effect_vars.reflector.status = 4;

    return effect_gobj;
}
