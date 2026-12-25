/* SRD twin of src/remix/callee/rmxBowserUSPGroundPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4023c079ca376d940f35bec2a9f618722037f0a7b3784a90a206d6ef7d14afd0
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BowserUSP.ground_physics_ (0x8054E5FC), rmxBowserUSPGroundPhysics from src/remix/verified/bowser_usp_ground_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH27_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftcommon.h>
#include <PR/os.h>
#include "rmx.h"
#define BOWSER_USP_GROUND_ACCEL            0.05415039137005806F /* 0x3D5DCCCD */
#define BOWSER_USP_GROUND_MAX_VEL_INITIAL  44.0F          /* 0x42300000 */
#define BOWSER_USP_GROUND_MAX_VEL_LOOP     10.0F          /* 0x41200000 */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH27_H_ */
void rmxBowserUSPGroundPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 max_vel_x;

    /*
     * Temp variable 2 at offset 0x0180 (motion_vars.flags.flag1):
     * Branch on whether startup speed boost is active.
     */
    if (fp->motion_vars.flags.flag1 == 0)
    {
        max_vel_x = BOWSER_USP_GROUND_MAX_VEL_INITIAL; /* 44.0F (0x42300000) */
    }
    else
    {
        max_vel_x = BOWSER_USP_GROUND_MAX_VEL_LOOP;    /* 10.0F (0x41200000) */
    }

    ftPhysicsApplyClampGroundVelStickRange(fp, 0, BOWSER_USP_GROUND_ACCEL, max_vel_x);
    ftPhysicsSetGroundVelTransferAir(fighter_gobj);
}
