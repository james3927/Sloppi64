/* SRD twin of src/remix/callee/rmxMarinaNSPAirPullMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f5d97ab40cb3589064bd5efa0f4b87c4da522846c774d65d2bed42e3c2ae238a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarinaNSP.air_pull_main_ (0x80568C4C), rmxMarinaNSPAirPullMain from src/remix/verified/marina_lanky_anim_end_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMarinaNSPAirThrowInitial from src/remix/verified/bulk086_marinansp_p0.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarinaNSPAirThrowInitial srd_pull_rmxMarinaNSPAirPullMain_rmxMarinaNSPAirThrowInitial
#endif
#include <ft/fighter.h>
void rmxMarinaNSPAirThrowInitial(GObj *gobj);
void rmxMarinaNSPAirPullMain(GObj *fighter_gobj)
{
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        rmxMarinaNSPAirThrowInitial(fighter_gobj);
    }
}

// ---- pulled in: rmxMarinaNSPAirThrowInitial from src/remix/verified/bulk086_marinansp_p0.c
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
#define RMX_M_S8(p, off) (*(s8 *)((u8 *)(p) + (off)))
#define RMX_M_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
static s32 rmx_marina_throw_action(FTStruct *fp, s32 kirby_action, s32 marina_action, s32 turn_frames)
{
    s32 kind = RMX_AM(RMX_M_S32, fp, 0x0008, fkind);
    s32 stick_x = RMX_AM(RMX_M_S8, fp, 0x01C2, input.pl.stick_range.x);
    s32 lr = RMX_AM(RMX_M_S32, fp, 0x0044, lr);
    s32 prod = stick_x * lr;
    s32 stick_y = RMX_AM(RMX_M_S8, fp, 0x01C3, input.pl.stick_range.y);
    s32 action;

    if (kind == 8) {
        action = kirby_action;
    } else if (kind == 0x30) {
        action = kirby_action;
    } else {
        action = marina_action;
    }
    if (stick_y >= 40) {
        action += 1;
    } else if (stick_y < -39) {
        action += 2;
    } else if (prod < -39) {
        RMX_AM(RMX_M_S32, fp, 0x0B18, status_vars.common.dead.wait) = turn_frames;
        RMX_AM(RMX_M_S32, fp, 0x0044, lr) = -RMX_AM(RMX_M_S32, fp, 0x0044, lr);
    }
    return action;
}
void rmxMarinaNSPAirThrowInitial(GObj *gobj)
{
    FTStruct *fp;
    s32 action = rmx_marina_throw_action(ftGetStruct(gobj), 0x186, 0xE8, 6);

    ftMainSetStatus(gobj, action, 0.0F, 1.0F, 2);
    ftMainPlayAnimEventsAll(gobj);
    fp = ftGetStruct(gobj);
    RMX_AM(RMX_M_S32, fp, 0x0048, physics.vel_air.x) = 0;
    RMX_AM(RMX_M_S32, fp, 0x004C, physics.vel_air.y) = 0;
}
