/* SRD twin of src/remix/callee/rmxMarinaNSPGroundPullMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4ac155d5e94d2c1f681e7633185c5bbe2dec0e724eb2d1ee7e6522a2fb67e844
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarinaNSP.ground_pull_main_ (0x80568C18), rmxMarinaNSPGroundPullMain from src/remix/verified/marina_lanky_anim_end_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMarinaNSPGroundThrowInitial from src/remix/verified/bulk086_marinansp_p0.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarinaNSPGroundThrowInitial srd_pull_rmxMarinaNSPGroundPullMain_rmxMarinaNSPGroundThrowInitial
#endif
#include <ft/fighter.h>
void rmxMarinaNSPGroundThrowInitial(GObj *gobj);
void rmxMarinaNSPGroundPullMain(GObj *fighter_gobj)
{
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        rmxMarinaNSPGroundThrowInitial(fighter_gobj);
    }
}

// ---- pulled in: rmxMarinaNSPGroundThrowInitial from src/remix/verified/bulk086_marinansp_p0.c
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
void rmxMarinaNSPGroundThrowInitial(GObj *gobj)
{
    s32 action = rmx_marina_throw_action(ftGetStruct(gobj), 0x181, 0xE3, 8);

    ftMainSetStatus(gobj, action, 0.0F, 1.0F, 2);
    ftMainPlayAnimEventsAll(gobj);
}
