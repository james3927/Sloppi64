/* SRD twin of src/remix/callee/rmxDSamusDSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 85fd24e2450258608909f3a79c501c5271c168719364ac86ce39fa9ac35a1cf8
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DSamusDSP.ground_collision_ (0x80548254), rmxDSamusDSPGroundCollision from src/remix/verified/dsamus_dsp_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDSamusDSPGroundToAir srd_pull_rmxDSamusDSPGroundCollision_rmxDSamusDSPGroundToAir
#define rmxDSamusDSPGroundToAirJump srd_pull_rmxDSamusDSPGroundCollision_rmxDSamusDSPGroundToAirJump
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH57_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftkirby/ftkirby.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ef/efmanager.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define DSAMUS_DSP_VEL_MUL                      0.625F  /* 0x3F200000: Horizontal air speed multiplier */
#define DSAMUS_DSP_JUMP_SPEED                   32.0F   /* 0x42000000: Jump transition vertical speed */
void rmxDSamusDSPGroundToAir(GObj *fighter_gobj);
void rmxDSamusDSPGroundToAirJump(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH57_H_ */
void rmxDSamusDSPGroundToAir(GObj *fighter_gobj)
{
    FTStruct *fp;

    /* Transition to aerial down special status */
    ftSamusSpecialLwSwitchStatusAir(fighter_gobj);

    fp = ftGetStruct(fighter_gobj);

    /* Reset steering lock flag */
    fp->motion_vars.flags.flag1 = 0;

    /* Dampen horizontal air velocity by 0.625F (0x3F200000) */
    fp->physics.vel_air.x *= DSAMUS_DSP_VEL_MUL;
}
void rmxDSamusDSPGroundToAirJump(GObj *fighter_gobj)
{
    FTStruct *fp;

    /* Transition to aerial down special status */
    ftSamusSpecialLwSwitchStatusAir(fighter_gobj);

    fp = ftGetStruct(fighter_gobj);

    /* Reset steering lock flag */
    fp->motion_vars.flags.flag1 = 0;

    /* Dampen horizontal air velocity by 0.625F (0x3F200000) */
    fp->physics.vel_air.x *= DSAMUS_DSP_VEL_MUL;

    /* Apply jump launch velocity: 32.0F (0x42000000) */
    fp->physics.vel_air.y = DSAMUS_DSP_JUMP_SPEED;

    /* Spawn jump smoke cloud effect at fighter translation point */
    efManagerDustHeavyDoubleMakeEffect(fp->coll_data.p_translate, 1, 1.0F);
}
void rmxDSamusDSPGroundCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check if jump input is permitted (temp variable 3 != 0) */
    if (fp->motion_vars.flags.flag2 != 0)
    {
        /* Check for active jump input */
        if (ftCommonKneeBendGetInputTypeCommon(fp) != 0)
        {
            rmxDSamusDSPGroundToAirJump(fighter_gobj);
            return;
        }
    }

    /* Standard ground collision allowing ledge slide-off */
    mpCommonProcFighterOnFloor(fighter_gobj, rmxDSamusDSPGroundToAir);
}
