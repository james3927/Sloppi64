/* SRD twin of src/remix/callee/rmxBanjoUSPCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 501d31de76596e3425bfb5d4a5ee7c7ddaa177689827d38c7c3076a75b9f0955
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoUSP.collision_ (0x80578EC8), rmxBanjoUSPCollision from src/remix/verified/banjo_usp_attack_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH44_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftmario/ftmariofunctions.h>
#include <ft/ftchar/ftdonkey/ftdonkeyfunctions.h>
#include <it/itmanager.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH44_H_ */
void rmxBanjoUSPCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->ga == nMPKineticsAir)
    {
        if ((fp->motion_vars.flags.flag1 == 0) || (fp->physics.vel_air.y >= 0.0F))
        {
            mpCommonCheckFighterProject(fighter_gobj);
        }
        else if (mpCommonCheckFighterPassCliff(fighter_gobj, ftMarioSpecialHiProcPass) != FALSE)
        {
            if (fp->coll_data.mask_stat & MAP_FLAG_CLIFF_MASK)
            {
                ftCommonCliffCatchSetStatus(fighter_gobj);
            }
            else
            {
                ftCommonLandingFallSpecialSetStatus(fighter_gobj, FALSE, 1.0028125047683716F); /* asm lui 0x3f80 + ori 0x5c29 */
            }
        }
    }
    else
    {
        mpCommonSetFighterFallOnEdgeBreak(fighter_gobj);
    }
}
