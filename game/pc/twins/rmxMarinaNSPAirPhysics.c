/* SRD twin of src/remix/callee/rmxMarinaNSPAirPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3b71872d990652799b34497ce44dff5eacfde7932a0afa2b2877a4e077c374bd
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarinaNSP.air_physics_ (0x80568D7C), rmxMarinaNSPAirPhysics from src/remix/verified/marina_nsp_air_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarinaNSPAirEndMovePhysics srd_pull_rmxMarinaNSPAirPhysics_rmxMarinaNSPAirEndMovePhysics
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH30_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include "rmx.h"
#define MARINA_NSP_PHASE_BEGIN_MOVE         1    /* BEGIN_MOVE (0x1) */
#define MARINA_NSP_PHASE_MOVE               2    /* MOVE (0x2) */
#define MARINA_NSP_PHASE_END_MOVE           3    /* END_MOVE (0x3) */
#define MARINA_NSP_PHASE_END                4    /* END (0x4) */
#define MARINA_NSP_AIR_SPEED                48.0F/* 0x4240: float 48.0 */
#define MARINA_NSP_AIR_FRICTION             3.0F /* 0x4040: float 3.0 */
void rmxMarinaNSPAirEndMovePhysics(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH30_H_ */
void rmxMarinaNSPAirEndMovePhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes temp_attr;

    /* Apply character gravity and terminal velocity */
    ftPhysicsApplyGravityClampTVel(fp, fp->attr->gravity, fp->attr->tvel_base);

    /* Apply custom air friction override (3.0F) */
    temp_attr.air_friction = MARINA_NSP_AIR_FRICTION;
    ftPhysicsApplyAirVelXFriction(fp, &temp_attr);
}
void rmxMarinaNSPAirPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag2 == MARINA_NSP_PHASE_BEGIN_MOVE)
    {
        fp->physics.vel_air.x = MARINA_NSP_AIR_SPEED * (f32)fp->lr;
        fp->physics.vel_air.y = 0.0F;
        fp->motion_vars.flags.flag2 = MARINA_NSP_PHASE_MOVE;
    }
    else if (fp->motion_vars.flags.flag2 == MARINA_NSP_PHASE_MOVE)
    {
    }
    else if (fp->motion_vars.flags.flag2 == MARINA_NSP_PHASE_END_MOVE)
    {
        rmxMarinaNSPAirEndMovePhysics(fighter_gobj);
    }
    else if (fp->motion_vars.flags.flag2 == MARINA_NSP_PHASE_END)
    {
        ftPhysicsApplyAirVelDriftFastFall(fighter_gobj);
    }
    else
    {
        ftPhysicsApplyAirVelFriction(fighter_gobj);
    }
}
