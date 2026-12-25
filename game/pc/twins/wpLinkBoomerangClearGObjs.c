/* SRD twin of src/remix/hook-parents/wpLinkBoomerangClearGObjs.c (written by make_twin.py).
 * source-sha256-lf: 925a01c6093ad64fb681e539a53685db4c51f5a01fc71da15645eed8173f50f7
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpLinkBoomerangClearGObjs -> BSR's wpLinkBoomerangClearGObjs through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpLinkBoomerangClearGObjs
#include <wp/weapon.h>
#include <ft/fighter.h>
#include <reloc_data.h>
#include "rmx.h"

#define RMX_FTKIND_JKIRBY 0x30

void rmxHP_wpLinkBoomerangClearGObjs(WPStruct *wp)
{
    if (wp->weapon_vars.boomerang.parent_gobj != NULL)
    {
        FTStruct *fp = ftGetStruct(wp->weapon_vars.boomerang.parent_gobj);

        if ((fp->fkind == nFTKindKirby) || (fp->fkind == nFTKindNKirby) || (fp->fkind == RMX_FTKIND_JKIRBY))
        {
            fp->passive_vars.kirby.copylink_boomerang_gobj = NULL;
        }
        else fp->passive_vars.link.boomerang_gobj = NULL;
        
        wp->weapon_vars.boomerang.parent_gobj = NULL;
    }
}
