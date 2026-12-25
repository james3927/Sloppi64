/* SRD twin of src/remix/callee/rmxMewtwoUSPMoveMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 0dc2503a3b1cb6db69cfc3ba591455fe8fe8d3ac2c24ac1177cbf5181ac0f2db
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MewtwoUSP.move_main_ (0x8055A794), rmxMewtwoUSPMoveMain from src/remix/verified/bulk097_mewtwousp_p1.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMewtwoUSPAirEndInitial from src/remix/verified/bulk098_mewtwousp.c, rmxMewtwoUSPGroundEndInitial from src/remix/verified/bulk098_mewtwousp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMewtwoUSPAirEndInitial srd_pull_rmxMewtwoUSPMoveMain_rmxMewtwoUSPAirEndInitial
#define rmxMewtwoUSPGroundEndInitial srd_pull_rmxMewtwoUSPMoveMain_rmxMewtwoUSPGroundEndInitial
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
void rmxMewtwoUSPAirEndInitial(GObj *fighter_gobj);
void rmxMewtwoUSPGroundEndInitial(GObj *fighter_gobj);
#define RMX_M_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
void rmxMewtwoUSPMoveMain(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 timer = RMX_FWMA(RMX_M_S32, s32, fp, 0x0B18, srdBsrMewtwoUSPMoveTics, 4) - 1;

    RMX_FWMA(RMX_M_S32, s32, fp, 0x0B18, srdBsrMewtwoUSPMoveTics, 4) = timer;
    if (timer == 0)
    {
        if (RMX_AM(RMX_M_S32, fp, 0x014C, ga) == 0)
        {
            rmxMewtwoUSPGroundEndInitial(gobj);
        }
        else
        {
            rmxMewtwoUSPAirEndInitial(gobj);
        }
    }
}

// ---- pulled in: rmxMewtwoUSPAirEndInitial from src/remix/verified/bulk098_mewtwousp.c
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#define RMX_FP_F32(fp, off) (*(f32 *)((u8 *)(fp) + (off)))
void rmxMewtwoUSPAirEndInitial(GObj *fighter_gobj)
{
    volatile uintptr_t pad[4];
    FTStruct *fp;

    pad[0] = (uintptr_t)fighter_gobj;

    ftMainSetStatus((GObj *)pad[0], 0xEF, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll((GObj *)pad[0]);

    fp = ftGetStruct((GObj *)pad[0]);
    RMX_AM(RMX_FP_F32, fp, 0x48, physics.vel_air.x) *= 0.25F;
    RMX_AM(RMX_FP_F32, fp, 0x4C, physics.vel_air.y) *= 0.25F;
}

// ---- pulled in: rmxMewtwoUSPGroundEndInitial from src/remix/verified/bulk098_mewtwousp.c
void rmxMewtwoUSPGroundEndInitial(GObj *fighter_gobj)
{
    volatile uintptr_t pad[4];
    pad[0] = (uintptr_t)fighter_gobj;

    ftMainSetStatus((GObj *)pad[0], 0xEC, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll((GObj *)pad[0]);

    ftGetStruct((GObj *)pad[0])->physics.vel_ground.x *= 0.5F;
}
