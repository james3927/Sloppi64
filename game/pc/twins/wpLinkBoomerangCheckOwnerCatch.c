/* SRD twin of src/remix/hook-parents/wpLinkBoomerangCheckOwnerCatch.c (written by make_twin.py).
 * source-sha256-lf: eb19d6a07065172373bea5a5b9bab3c7be457f1a1ceb9d08efa530d7c6a7e6fb
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpLinkBoomerangCheckOwnerCatch -> BSR's wpLinkBoomerangCheckOwnerCatch through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpLinkBoomerangCheckOwnerCatch
#include <wp/weapon.h>
#include <ft/fighter.h>
#include <reloc_data.h>
#include "rmx.h"

#define RMX_FTKIND_JKIRBY 0x30

s32 rmxHP_wpLinkBoomerangCheckOwnerCatch(GObj *weapon_gobj, f32 distance)
{
    WPStruct *wp = wpGetStruct(weapon_gobj);
    s32 caught = FALSE;

    if ((wp->weapon_vars.boomerang.flags & 1) && (distance < 180.0F))
    {
        if (wp->weapon_vars.boomerang.parent_gobj != NULL)
        {
            FTStruct *fp = ftGetStruct(wp->weapon_vars.boomerang.parent_gobj);

            if (fp->is_special_interrupt)
            {
                if ((fp->fkind == nFTKindKirby) || (fp->fkind == nFTKindNKirby) || (fp->fkind == RMX_FTKIND_JKIRBY))
                {
                    ftKirbyCopyLinkSpecialNGetSetStatus(wp->weapon_vars.boomerang.parent_gobj);
                }
                else ftLinkSpecialNGetSetStatus(wp->weapon_vars.boomerang.parent_gobj);
            }
        }
        wpLinkBoomerangClearGObjs(wp);
        caught = TRUE;
    }
    return caught;
}
