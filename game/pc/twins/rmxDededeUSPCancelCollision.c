/* SRD twin of src/remix/callee/rmxDededeUSPCancelCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 5560f7a8cc4d518155e833a682bb059f0613d2e4b631fd370f56bb572a18b8e9
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeUSP.cancel_collision_ (0x8056CA40), rmxDededeUSPCancelCollision from src/remix/verified/dedede_usp_cancel_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH38_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <PR/os.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define nFTCommonStatusLandingFallSpecial   59   /* 0x003B: Action.LandingSpecial */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH38_H_ */
void rmxDededeUSPCancelCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (mpCommonCheckFighterCeilHeavyCliff(fighter_gobj) != FALSE)
    {
        if (fp->coll_data.mask_stat & MAP_FLAG_FLOOR)
        {
            mpCommonSetFighterGround(fp);
            RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) = 0;
            ftMainSetStatus(fighter_gobj, nFTCommonStatusLandingFallSpecial, 0.0F, 1.0F, 0);
        }
        else if (fp->coll_data.mask_stat & MAP_FLAG_CLIFF_MASK)
        {
            ftCommonCliffCatchSetStatus(fighter_gobj);
        }
    }
}
