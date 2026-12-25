/* SRD twin of src/remix/callee/rmxBanjoDSPPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 9edf52c1b7a68fdeb034960a6c7e0dfb6fc2a91bb5aa2ccd85ccbfebf2941704
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoDSP.physics_ (0x80579170), rmxBanjoDSPPhysics from src/remix/verified/banjo_dsp_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define BANJO_ACTION_DSPA_LOOP                  235
#define BANJO_DSP_MOVE                          2
#define BANJO_DSP_AERIAL_INITIAL_Y_SPEED        12.0F
#define BANJO_DSP_Y_SPEED                       -110.0F
void rmxBanjoDSPPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Horizontal steering / air physics update */
    /* fp->motion_vars.flags.flag1 (offset 0x0180): non-zero locks stick steering */
    if (fp->motion_vars.flags.flag1 != 0)
    {
        ftPhysicsApplyAirVelFriction(fighter_gobj);
    }
    else
    {
        ftPhysicsApplyAirVelDrift(fighter_gobj);
    }

    /* 2. Vertical velocity enforcement */
    if (fp->status_id == BANJO_ACTION_DSPA_LOOP)
    {
        /* Downward dive speed during loop action */
        fp->physics.vel_air.y = BANJO_DSP_Y_SPEED; /* -110.0F / 0xC2DC0000 */
    }
    else if (fp->motion_vars.flags.flag2 == BANJO_DSP_MOVE)
    {
        /* Downward dive speed once dive phase initiates */
        fp->physics.vel_air.y = BANJO_DSP_Y_SPEED; /* -110.0F / 0xC2DC0000 */
    }
    else
    {
        /* Initial upward rise / stall velocity */
        fp->physics.vel_air.y = BANJO_DSP_AERIAL_INITIAL_Y_SPEED; /* 12.0F / 0x41400000 */
    }
}
