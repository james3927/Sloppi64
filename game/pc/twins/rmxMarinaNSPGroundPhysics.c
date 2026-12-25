/* SRD twin of src/remix/callee/rmxMarinaNSPGroundPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3e51fd43e6f9f2811006e433a063d987a6adb83bd4d5f431a2da871bf3300e46
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarinaNSP.ground_physics_ (0x80568D00), rmxMarinaNSPGroundPhysics from src/remix/verified/marina_nsp_ground_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarinaNSPGroundEndMovePhysics srd_pull_rmxMarinaNSPGroundPhysics_rmxMarinaNSPGroundEndMovePhysics
#endif
#ifdef PORT  /* BSR's name for the same table (dMPCollisionMaterialFrictions at the same N64 address) */
#define dSurfaceFrictionTable dMPCollisionMaterialFrictions
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH26_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftcommon.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include "rmx.h"
#define MARINA_NSP_PHASE_BEGIN_MOVE         1    /* BEGIN_MOVE */
#define MARINA_NSP_PHASE_MOVE               2    /* MOVE */
#define MARINA_NSP_PHASE_END_MOVE           3    /* END_MOVE */
#define MARINA_NSP_GROUND_SPEED             60.0F/* lui 0x4270 */
#define MARINA_NSP_GROUND_TRACTION          1.0F /* lui 0x3F80 */
extern f32 dSurfaceFrictionTable[];
void rmxMarinaNSPGroundEndMovePhysics(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH26_H_ */
void rmxMarinaNSPGroundEndMovePhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u32 material;
    f32 base_friction;
    f32 effective_friction;

    /* Extract 8-bit surface material index from collision floor flags */
    material = fp->coll_data.floor_flags & MAP_VERTEX_MAT_MASK;

    /* Look up base surface friction from global friction table */
    base_friction = dSurfaceFrictionTable[material];

    /* Multiply surface friction by the custom moveset traction override (1.0F) */
    effective_friction = base_friction * MARINA_NSP_GROUND_TRACTION;

    /* Apply deceleration to horizontal ground velocity */
    ftPhysicsSetGroundVelFriction(fp, effective_friction);

    /* Transfer ground velocity to air if edge walk-off occurred */
    ftPhysicsSetGroundVelTransferAir(fighter_gobj);
}
void rmxMarinaNSPGroundPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag2 == MARINA_NSP_PHASE_BEGIN_MOVE)
    {
        /* Set initial forward ground dash speed (60.0F) */
        fp->physics.vel_ground.x = MARINA_NSP_GROUND_SPEED;
        fp->motion_vars.flags.flag2 = MARINA_NSP_PHASE_MOVE;

        /* Apply grounded movement */
        ftPhysicsSetGroundVelTransferAir(fighter_gobj);
    }
    else if (fp->motion_vars.flags.flag2 == MARINA_NSP_PHASE_MOVE)
    {
        /* Maintain ground velocity without friction */
        ftPhysicsSetGroundVelTransferAir(fighter_gobj);
    }
    else if (fp->motion_vars.flags.flag2 == MARINA_NSP_PHASE_END_MOVE)
    {
        /* Apply custom ending friction override (traction = 1.0F) */
        rmxMarinaNSPGroundEndMovePhysics(fighter_gobj);
    }
    else
    {
        /* Normal grounded friction during startup */
        ftPhysicsApplyGroundVelFriction(fighter_gobj);
    }
}
