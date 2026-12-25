/* SRD twin of src/remix/callee/rmxSSonicUSPEndCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a804aefbe7a8c7f254cd018eba1e4296926e9542d298094f738038f3157460b0
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SSonicUSP.end_collision_ (0x80561B60), rmxSSonicUSPEndCollision from src/remix/verified/bulk135_ssonicusp_p2.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxSSonicUSPEndCollision(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);

    if (fp->ga == nMPKineticsAir)
    {
        if (fp->physics.vel_air.y >= 0.0F)
        {
            mpCommonCheckFighterProject(gobj);
        }
        else if (mpCommonCheckFighterPassCliff(gobj, (sb32 (*)(GObj *))RMX_VS(0x8015DD20, ftSamusSpecialHiProcPass)) != FALSE)
        {
            if (fp->coll_data.mask_stat & MAP_FLAG_CLIFF_MASK)
            {
                ftCommonCliffCatchSetStatus(gobj);
            }
            else
            {
                ftCommonLandingFallSpecialSetStatus(gobj, FALSE, 1.5F);
            }
        }
    }
    else
    {
        RMX_CF(0x800DDEE8, void (*)(GObj *), mpCommonProcFighterOnCliffEdge)(gobj);
    }
}
