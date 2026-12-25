/* SRD twin of src/remix/hook-parents/efManagerYoshiShieldProcDisplay.c (written by make_twin.py).
 * source-sha256-lf: 5d0920cc232ccf12e1ec15b5c14e71a2eb6d18df5165c1d405fb676089ea6f41
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerYoshiShieldProcDisplay -> BSR's efManagerYoshiShieldProcDisplay through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerYoshiShieldProcDisplay
#include <ef/effect.h>
#include <ft/fighter.h>
#include <it/item.h>
#include <wp/weapon.h>
#include <sc/scene.h>
#include <reloc_data.h>
#include "rmx.h"

void rmxHP_efManagerYoshiShieldProcDisplay(GObj *effect_gobj)
{
    EFStruct *ep = efGetStruct(effect_gobj);
    FTStruct *fp = ftGetStruct(ep->fighter_gobj);
    f32 blend = 1.0F - (fp->shield_health / 55.0F);
    u8 color[3];

    if (blend < 0.0F)
    {
        blend = 0.0F;
    }
    color[0] = 0xAE * blend;
    color[1] = 0xD6 * blend;
    color[2] = 0xD6 * blend;

    {
        f32 scale = 1.5F * ((f32 *)RMX_RA(0x80504F54))[fp->player];
        DObj *dobj = DObjGetStruct(effect_gobj);
        dobj->scale.vec.f.x = scale;
        dobj->scale.vec.f.y = scale;
        dobj->scale.vec.f.z = scale;
    }

    gDPPipeSync(gSYTaskmanDLHeads[1]++);
    gDPSetEnvColor(gSYTaskmanDLHeads[1]++, color[0], color[1], color[2], 0x00);

    gcDrawDObjDLHead1(effect_gobj);

    efDisplayCLDProcDisplay(effect_gobj);
}
