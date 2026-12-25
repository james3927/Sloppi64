/* SRD twin of src/remix/callee/rmxPeppyNSPKirbyGroundShootCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 590c258a7ba5af514c245b6d03fcf19cd9c292a75fe92f2aa203c6803b707b9a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeppyNSP.kirby_ground_shoot_collision_ (0x805747B4), rmxPeppyNSPKirbyGroundShootCollision from src/remix/verified/peppy_nsp_kirby_ground_shoot_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeppyNSPAirShootTransition srd_pull_rmxPeppyNSPKirbyGroundShootCollision_rmxPeppyNSPAirShootTransition
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH61_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftchar/ftyoshi/ftyoshifunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define FTKIND_KIRBY                            8   /* 0x08: Kirby (stock) */
#define FTKIND_JKIRBY                           48  /* 0x30: J Kirby */
#define PEPPY_ACTION_NSP_AIR_SHOOT              243 /* 0x00F3: Neutral Special Air Shoot */
#define KIRBY_ACTION_PEPPY_NSP_AIR_SHOOT        410 /* 0x019A: Copied Neutral Special Air Shoot */
void rmxPeppyNSPAirShootTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH61_H_ */
void rmxPeppyNSPAirShootTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    /* Switch fighter kinetics to airborne state */
    mpCommonSetFighterAir(fp);

    /* Determine aerial action ID based on fighter kind */
    if (fp->fkind == FTKIND_KIRBY || fp->fkind == FTKIND_JKIRBY)
    {
        status_id = KIRBY_ACTION_PEPPY_NSP_AIR_SHOOT;
    }
    else
    {
        status_id = PEPPY_ACTION_NSP_AIR_SHOOT;
    }

    /* Transition action: carry over animation frame, preserve color animation */
    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0f, FTSTATUS_PRESERVE_COLANIM);

    /* Install character-appropriate on-damage callback */
    if (fp->fkind == FTKIND_KIRBY || fp->fkind == FTKIND_JKIRBY)
    {
        fp->proc_damage = ftKirbyCopySamusSpecialNProcDamage;
    }
    else
    {
        fp->proc_damage = ftSamusSpecialNProcDamage;
    }
}
sb32 rmxPeppyNSPKirbyGroundShootCollision(GObj *fighter_gobj)
{
    return mpCommonProcFighterOnFloor(fighter_gobj, rmxPeppyNSPAirShootTransition);
}
