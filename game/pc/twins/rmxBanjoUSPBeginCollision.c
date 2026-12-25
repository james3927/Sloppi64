/* SRD twin of src/remix/callee/rmxBanjoUSPBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b3cd854e0f8e7c792bbafe131e332ca100727247595cb574a4aae5434c9350fe
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoUSP.begin_collision_ (0x80578D28), rmxBanjoUSPBeginCollision from src/remix/verified/mvp_banjo_usp_begin_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
void rmxBanjoUSPBeginCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->ga == nMPKineticsAir)
    {
        if ((*(s32 *)(RMX_AT(fp, 0x180, motion_vars.flags.flag1)) != 0) && (*(f32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y)) < 0.0F))
        {
            if (mpCommonCheckFighterPassCliff(fighter_gobj, (sb32 (*)(GObj *))RMX_VS(0x80156320, ftMarioSpecialHiProcPass)) != FALSE)
            {
                if ((*(u16 *)(RMX_AT(fp, 0xD2, coll_data.mask_stat)) & 0x3000U) != 0)
                {
                    ftCommonCliffCatchSetStatus(fighter_gobj);
                }
                else
                {
                    ftCommonLandingFallSpecialSetStatus(fighter_gobj, FALSE, 2.005625009536743F);
                }
            }
        }
        else
        {
            mpCommonCheckFighterProject(fighter_gobj);
        }
    }
    else
    {
        mpCommonSetFighterFallOnEdgeBreak(fighter_gobj);
    }
}
