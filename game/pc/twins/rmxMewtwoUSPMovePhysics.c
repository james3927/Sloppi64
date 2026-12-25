/* SRD twin of src/remix/callee/rmxMewtwoUSPMovePhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 29273b102f7866214ee035cb381d3adfc39d199f0096bc08b6e16122a9c9d89d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MewtwoUSP.move_physics_ (0x8055A7E4), rmxMewtwoUSPMovePhysics from src/remix/verified/bulk097_mewtwousp_p1.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMewtwoUSPApplyMovement from src/remix/verified/bulk099_mewtwousp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMewtwoUSPApplyMovement srd_pull_rmxMewtwoUSPMovePhysics_rmxMewtwoUSPApplyMovement
#endif
#ifdef PORT  /* common.h declares fcos and friends; IDO took them undeclared */
#include <common.h>
#endif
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
void rmxMewtwoUSPApplyMovement(FTStruct *fp);
void rmxMewtwoUSPMovePhysics(GObj *gobj)
{
    rmxMewtwoUSPApplyMovement(ftGetStruct(gobj));
}

// ---- pulled in: rmxMewtwoUSPApplyMovement from src/remix/verified/bulk099_mewtwousp.c
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
extern f32 fcos(f32 x);
void rmxMewtwoUSPApplyMovement(FTStruct *fp)
{
    f32 speed = 128.0f;
    f32 angle = *(f32 *)(RMX_FWA(f32, fp, 0xB20, srdBsrMewtwoUSPMoveAngle, 4));
    f32 vx = speed * fcos(angle);
    f32 vy = speed * sinf(angle);

    if (RMX_AM(RMX_FP_S32, fp, 0x14C, ga) == 0)
    {
        *(f32 *)(RMX_AT(fp, 0x60, physics.vel_ground.x)) = vx;
        *(f32 *)(RMX_AT(fp, 0x48, physics.vel_air.x)) = vx * (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr);
    }
    else
    {
        *(f32 *)(RMX_AT(fp, 0x48, physics.vel_air.x)) = vx * (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr);
        *(f32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y)) = vy;
    }
}
