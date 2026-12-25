/* SRD twin of src/remix/callee/rmxSSonicUSPMoveMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 5d265a47a4909fca7a3e0bca5c2a9d78a3e0164e8036ed5a378322d1c164541a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SSonicUSP.move_main_ (0x805617F8), rmxSSonicUSPMoveMain from src/remix/verified/bulk135_ssonicusp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxSSonicUSPAirEndInitial from src/remix/verified/bulk135_ssonicusp_p1.c, rmxSSonicUSPGroundEndInitial from src/remix/verified/b2_63_ssonicusp_ground_end_initial.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSSonicUSPAirEndInitial srd_pull_rmxSSonicUSPMoveMain_rmxSSonicUSPAirEndInitial
#define rmxSSonicUSPGroundEndInitial srd_pull_rmxSSonicUSPMoveMain_rmxSSonicUSPGroundEndInitial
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxSSonicUSPGroundEndInitial(GObj *gobj);
void rmxSSonicUSPAirEndInitial(GObj *gobj);
void rmxSSonicUSPMoveMain(GObj *fighter_gobj)
{
    FTStruct *fp;
    s32 timer;

    fp = ftGetStruct(fighter_gobj);
    timer = RMX_FWM(RMX_FP_S32, s32, fp, 0xB18) - 1;
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB18) = timer;
    if (timer == 0)
    {
        if (fp->ga == 0)
        {
            rmxSSonicUSPGroundEndInitial(fighter_gobj);
        }
        else
        {
            rmxSSonicUSPAirEndInitial(fighter_gobj);
        }
    }
}

// ---- pulled in: rmxSSonicUSPAirEndInitial from src/remix/verified/bulk135_ssonicusp_p1.c
#define RMX_S_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
void rmxSSonicUSPAirEndInitial(GObj *gobj)
{
    FTStruct *fp;

    ftMainSetStatus(gobj, 0x105, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    fp = ftGetStruct(gobj);
    RMX_AM(RMX_S_F32, fp, 0x0048, physics.vel_air.x) = RMX_AM(RMX_S_F32, fp, 0x0048, physics.vel_air.x) * 0.25F;
    RMX_AM(RMX_S_F32, fp, 0x004C, physics.vel_air.y) = RMX_AM(RMX_S_F32, fp, 0x004C, physics.vel_air.y) * 0.25F;
}

// ---- pulled in: rmxSSonicUSPGroundEndInitial from src/remix/verified/b2_63_ssonicusp_ground_end_initial.c
void rmxSSonicUSPGroundEndInitial(GObj *gobj)
{
    FTStruct *fp;

    ftMainSetStatus(gobj, 0x102, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    fp = *(FTStruct **)(RMX_AT(gobj, 0x84, user_data.p));
    *(f32 *)(RMX_AT(fp, 0x60, physics.vel_ground.x)) = *(f32 *)(RMX_AT(fp, 0x60, physics.vel_ground.x)) * 0.5F;
}
