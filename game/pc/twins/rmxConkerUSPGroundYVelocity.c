/* SRD twin of src/remix/callee/rmxConkerUSPGroundYVelocity.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e97f247e575752936a20fa2dae4bea8f82147ee282688b9743cae881df920a34
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerUSP.ground_y_velocity_ (0x8055657C), rmxConkerUSPGroundYVelocity from src/remix/verified/conker_usp_ground_y_velocity.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH37_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <it/itmain.h>
#include <it/item.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define CONKER_USP_VEL_Y_LIFTOFF                80.0F   /* 0x42A00000: Initial grounded Up Special vertical velocity */
#define CONKER_USP_DECEL                        0.9375F /* 0x3F700000: Up Special in-flight Y deceleration (15/16) */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH37_H_ */
void rmxConkerUSPGroundYVelocity(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Skip if temp variable 2 (moveset flag1 at 0x0180) is 0 */
    if (fp->motion_vars.flags.flag1 == 0)
    {
        return;
    }

    /* If temp variable 2 is 1, initiate lift-off to airborne kinetics */
    if (fp->motion_vars.flags.flag1 == 1)
    {
        mpCommonSetFighterAir(fp);
        fp->physics.vel_air.y = CONKER_USP_VEL_Y_LIFTOFF; /* 80.0F / 0x42A00000 */
    }
    else
    {
        /* In-flight ascent deceleration: multiply vertical speed by 0.9375F (0x3F700000) */
        fp->physics.vel_air.y *= CONKER_USP_DECEL;
    }
}
