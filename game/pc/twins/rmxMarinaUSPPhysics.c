/* SRD twin of src/remix/callee/rmxMarinaUSPPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d2b59e3b5ad24e6a99096b48f193e164bd050de04336a218f656c47c789112f5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarinaUSP.physics_ (0x805692C4), rmxMarinaUSPPhysics from src/remix/verified/marina_usp_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarinaUSPAirControl srd_pull_rmxMarinaUSPPhysics_rmxMarinaUSPAirControl
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH21_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ef/efmanager.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include "rmx.h"
#define MARINA_ACTION_USPG                 252  /* 0x00FC: Marina Up Special Ground (Air Jet) */
#define MARINA_USP_PHASE_BEGIN             1    /* Movement phase: initial rise slowdown */
#define MARINA_USP_PHASE_BEGIN_MOVE        2    /* Movement phase: velocity initialization */
#define MARINA_USP_PHASE_MOVE              3    /* Movement phase: active upward steering */
#define MARINA_USP_AIR_Y_SPEED             92.0F/* lui 0x42B8 (MarinaSpecial.asm:1196) */
#define MARINA_USP_GROUND_Y_SPEED          98.0F/* lui 0x42C4 (MarinaSpecial.asm:1197) */
#define MARINA_USP_X_SPEED                 10.0F/* lui 0x4120 (MarinaSpecial.asm:1198) */
#define MARINA_USP_AIR_ACCELERATION        0.0166015625F /* lui 0x3C88 (MarinaSpecial.asm:1199) */
#define MARINA_USP_AIR_SPEED               22.0F/* lui 0x41B0 (MarinaSpecial.asm:1200) */
#define MARINA_USP_DECEL_FACTOR            0.875F/* lui 0x3F60 (MarinaSpecial.asm:1268) */
void rmxMarinaUSPAirControl(FTStruct *fp, FTAttributes *attr);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH21_H_ */
void rmxMarinaUSPAirControl(FTStruct *fp, FTAttributes *attr)
{
    ftPhysicsClampAirVelXStickRange(fp, 8, MARINA_USP_AIR_ACCELERATION, MARINA_USP_AIR_SPEED);
}
void rmxMarinaUSPPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;

    if (fp->ga == nMPKineticsGround)
    {
        ftPhysicsApplyGroundVelFriction(fighter_gobj);
        return;
    }

    /* Aerial kinetics */
    if (fp->is_fastfall)
    {
        ftPhysicsApplyFastFall(fp, attr);
    }
    else
    {
        ftPhysicsApplyGravityDefault(fp, attr);
    }

    if (ftPhysicsCheckClampAirVelXDecMax(fp, attr) == FALSE)
    {
        if (fp->motion_vars.flags.flag2 == MARINA_USP_PHASE_MOVE)
        {
            rmxMarinaUSPAirControl(fp, attr);
        }
        else
        {
            ftPhysicsCheckClampAirVelXDecMax(fp, attr);
        }
        ftPhysicsApplyAirVelXFriction(fp, attr);
    }

    /* Phase 1: Initial rise slowdown */
    if (fp->motion_vars.flags.flag2 == MARINA_USP_PHASE_BEGIN)
    {
        if (fp->status_id != MARINA_ACTION_USPG)
        {
            fp->physics.vel_air.x *= MARINA_USP_DECEL_FACTOR;
            fp->physics.vel_air.y = 0.0F;
        }
    }

    /* Phase 2: Launch jump thrust */
    if (fp->motion_vars.flags.flag2 == MARINA_USP_PHASE_BEGIN_MOVE)
    {
        f32 y_speed;

        if (fp->status_id == MARINA_ACTION_USPG)
        {
            y_speed = MARINA_USP_GROUND_Y_SPEED;
        }
        else
        {
            y_speed = MARINA_USP_AIR_Y_SPEED;
        }

        fp->motion_vars.flags.flag2 = MARINA_USP_PHASE_MOVE;
        fp->jumps_used = fp->attr->jumps_max;
        fp->physics.vel_air.x = MARINA_USP_X_SPEED * (f32)fp->lr;
        fp->physics.vel_air.y = y_speed;
    }
}
