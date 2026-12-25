/* SRD twin of src/remix/callee/rmxDededeUSPLandingMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 1ba172a32051cc93d03aaf67f6a25d2c9240daf97fe57e8445314f0c6f7c1830
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeUSP.landing_main_ (0x8056C970), rmxDededeUSPLandingMain from src/remix/verified/dedede_usp_landing_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH39_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftdef.h>
#include <ft/ftmain.h>
#include <ft/ftanimend.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <gm/gmcollision.h>
#include <wp/weapon.h>
#include <wp/wpyoshi/wpyoshistar.h>
#include <PR/os.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH39_H_ */
void rmxDededeUSPLandingMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check if moveset script signaled projectile star spawn frame */
    if (fp->motion_vars.flags.flag0 != 0)
    {
        Vec3f pos;

        /* Clear moveset trigger flag */
        fp->motion_vars.flags.flag0 = 0;

        /* Initialize coordinate vector */
        pos.x = 0.0F;
        pos.y = 0.0F;
        pos.z = 0.0F;

        /* Retrieve world coordinates of fighter TopN root joint */
        gmCollisionGetFighterPartsWorldPosition(fp->joints[nFTPartsJointTopN], &pos);

        /* Spawn impact star projectiles at ground level */
        wpYoshiStarMakeStars(fighter_gobj, &pos);
    }

    /* Transition to standing idle upon landing recovery animation completion */
    ftAnimEndCheckSetStatus(fighter_gobj, ftCommonWaitSetStatus);
}
