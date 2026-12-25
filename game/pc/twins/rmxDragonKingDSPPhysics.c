/* SRD twin of src/remix/callee/rmxDragonKingDSPPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ca0322f0b6f54a28c60e3a3b89144cb259814f434006c7941cf70f786939ad12
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DragonKingDSP.physics_ (0x8057DE44), rmxDragonKingDSPPhysics from src/remix/verified/dragonking_dsp_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH51_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define DRAGONKING_ACTION_DSP_LOOP              231 /* 0x00E7: Dragon King Down Special Aerial Loop (Action.DSPA_Loop) */
#define DRAGONKING_DSP_MOVE                     2           /* Flag state: Rapid descent plunge phase */
#define DRAGONKING_DSP_AERIAL_INITIAL_Y_SPEED   8.0F        /* Upward velocity clamp during rising/begin phase: 0x41000000 */
#define DRAGONKING_DSP_X_SPEED                  60.0F       /* Horizontal dive velocity multiplier: 0x42700000 */
#define DRAGONKING_DSP_Y_SPEED                  (-140.0F)   /* Rapid downward plunge velocity: 0xC30C0000 */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH51_H_ */
void rmxDragonKingDSPPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 vel_x = 0.0F;

#ifdef PORT
    /* 0x8057DECC stores the f2 that the physics call left, not 0. ftPhysicsCheckClampAirVelXDec (0x800D8EDC) leaves
     * |vel_x - sign| when vel_x is over the air maximum; otherwise 0x800D9074 (air friction) clears f2. The dive speed
     * below overwrites it. Same value as pc/patches/decomp/0010, which this twin replaces. */
    if (ABSF(fp->physics.vel_air.x) > fp->attr->air_speed_max_x)
    {
        vel_x = fp->physics.vel_air.x + ((fp->physics.vel_air.x >= 0.0F) ? -1.0F : 1.0F);
        vel_x = ABSF(vel_x);
    }
#endif
    if (fp->motion_vars.flags.flag1 != 0)
    {
        ftPhysicsApplyAirVelFriction(fighter_gobj);
    }
    else
    {
        ftPhysicsApplyAirVelDrift(fighter_gobj);
    }
    fp = ftGetStruct(fighter_gobj);

    if ((fp->status_id == DRAGONKING_ACTION_DSP_LOOP) || (fp->motion_vars.flags.flag2 == DRAGONKING_DSP_MOVE))
    {
        vel_x = (f32)fp->lr * DRAGONKING_DSP_X_SPEED;
        fp->physics.vel_air.y = DRAGONKING_DSP_Y_SPEED;
    }
    else
    {
        fp->physics.vel_air.y = DRAGONKING_DSP_AERIAL_INITIAL_Y_SPEED;
    }
    fp->physics.vel_air.x = vel_x;
}
