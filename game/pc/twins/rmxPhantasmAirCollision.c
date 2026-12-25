/* SRD twin of src/remix/callee/rmxPhantasmAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4de0c0250a129f299a0b02a677bf0cb9d4efca951402f0f966c7193101b46f69
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): Phantasm.air_collision_ (0x8053F5C0), rmxPhantasmAirCollision from src/remix/verified/bs_010_phantasm_air_collision.c.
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
void rmxPhantasmAirCollision(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);

    if (*(s32 *)RMX_AT(fp, 0x14C, ga) == 1)
    {
        if ((*(s32 *)RMX_AT(fp, 0x180, motion_vars.flags.flag1) == 0) || (0.0F <= *(f32 *)RMX_AT(fp, 0x4C, physics.vel_air.y)))
        {
            mpCommonCheckFighterProject(gobj);
        }
        else if (mpCommonCheckFighterPassCliff(gobj, ftMarioSpecialHiProcPass) != FALSE)
        {
            if (*(u16 *)RMX_AT(fp, 0xD2, coll_data.mask_stat) & 0x3000)
            {
                ftCommonCliffCatchSetStatus(gobj);
            }
            else
            {
                union { u32 u; f32 f; } lag;
                lag.u = 0x3EB35C29;
                ftCommonLandingFallSpecialSetStatus(gobj, FALSE, lag.f);
            }
        }
    }
    else
    {
        mpCommonSetFighterFallOnEdgeBreak(gobj);
    }
}
