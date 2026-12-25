/* SRD twin of src/remix/callee/rmxDededeNSPGroundWalkInitial2.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6361a7335a1cd3567c8a7835d0d961be0502ee86326ce2293d9c957ad8f27762
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeNSP.ground_walk_initial_2_ (0x8056D53C), rmxDededeNSPGroundWalkInitial2 from src/remix/verified/turbo_dedede_nsp_ground_walk_init_2.c.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#ifdef PORT
extern void *srd_home_rmxDededeNSPWalkSpeed(void);
#endif
extern s32 ftCommonWalkGetWalkStatus(s8 stick_x);
void rmxDededeNSPGroundWalkInitial2(GObj *fighter_gobj, f32 frame)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 walk = ftCommonWalkGetWalkStatus(*(s8 *)(RMX_AT(fp, 0x1C2, input.pl.stick_range.x)));
    s32 status;
    u32 *entry;
    f32 speed;

    fp = ftGetStruct(fighter_gobj);
    if (RMX_AM(RMX_FP_S32, fp, 0x08, fkind) == 0x40)
    {
        status = walk + 0xF4;
    }
    else
    {
        status = walk + 0x171;
    }

    entry = (u32 *)RMX_DH(0x8056D530, rmxDededeNSPWalkSpeed, 0) + (walk - 11);
    speed = *(f32 *)entry;

#ifdef PORT
    /* The comparison always succeeds on console. */
#else
    if (entry[9] != (u32)status)
#endif
    {
        ftMainSetStatus(fighter_gobj, status, frame, speed, 0);
        ftMainPlayAnimEventsAll(fighter_gobj);
    }
}
