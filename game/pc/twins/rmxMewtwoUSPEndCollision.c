/* SRD twin of src/remix/callee/rmxMewtwoUSPEndCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f592db98f9e5d7053242288e9dfaa57062db04c9957cc152836fc1fc58f10cb3
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MewtwoUSP.end_collision_ (0x8055AAB0), rmxMewtwoUSPEndCollision from src/remix/verified/bulk098_mewtwousp.c.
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
union RmxLfsm { u32 u; f32 f; };
static f32 rmxLandingFsm(void)
{
    union RmxLfsm c;

    c.u = 0x3F9C89D9;
    return c.f;
}
void rmxMewtwoUSPEndCollision(GObj *gobj)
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
                ftCommonLandingFallSpecialSetStatus(gobj, FALSE, rmxLandingFsm());
            }
        }
    }
    else
    {
        RMX_CF(0x800DDEE8, void (*)(GObj *), mpCommonProcFighterOnCliffEdge)(gobj);
    }
}
