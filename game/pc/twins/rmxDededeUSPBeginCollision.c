/* SRD twin of src/remix/callee/rmxDededeUSPBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 57762a3a2cb94495a2efab722f79fae99b06da9ac0d1e8889e017797922d690e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeUSP.begin_collision_ (0x8056C708), rmxDededeUSPBeginCollision from src/remix/verified/dedede_usp_begin_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeUSPBeginSetAerial srd_pull_rmxDededeUSPBeginCollision_rmxDededeUSPBeginSetAerial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH48_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
void rmxDededeUSPBeginSetAerial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH48_H_ */
void rmxDededeUSPBeginSetAerial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Switch kinetics to aerial */
    fp->ga = nMPKineticsAir;
}
void rmxDededeUSPBeginCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->ga == nMPKineticsGround)
    {
        /* Check if fighter walked or fell off the edge while grounded */
        mpCommonProcFighterOnFloor(fighter_gobj, rmxDededeUSPBeginSetAerial);
    }
    else
    {
        /* Aerial state: check environmental geometry collision */
        if (mpCommonCheckFighterCeilHeavyCliff(fighter_gobj) /* 0x800DE87C; the draft wrongly called mpCommonCheckFighterPassCliff (0x800DE798, 2 args) */ != FALSE)
        {
            /* 1. Floor contact: restore grounded state */
            if (fp->coll_data.mask_stat & MAP_FLAG_FLOOR)
            {
                mpCommonSetFighterGround(fp);
            }
            /* 2. Ledge contact: catch cliff */
            else if (fp->coll_data.mask_stat & MAP_FLAG_CLIFF_MASK)
            {
                ftCommonCliffCatchSetStatus(fighter_gobj);
            }
        }
    }
}
