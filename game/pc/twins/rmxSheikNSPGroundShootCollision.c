/* SRD twin of src/remix/callee/rmxSheikNSPGroundShootCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 358f1f75653912a8727eae6187ddde7d4ed3e2c74433b71ae3b495fb4e469510
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikNSP.ground_shoot_collision_ (0x805664C0), rmxSheikNSPGroundShootCollision from src/remix/verified/mewtwo_sheik_nsp_ground_shoot_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSheikNSPAirShootTransition srd_pull_rmxSheikNSPGroundShootCollision_rmxSheikNSPAirShootTransition
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH16_H_
#include <ft/fighter.h>
#include <ft/ftcommon.h>
#include <mp/mpcommon.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftanimend.h>
#include <ft/ftdef.h>
#include <gm/gmdef.h>
#include "rmx.h"
#define FTKIND_KIRBY       8   /* 0x08: Kirby (vanilla nFTKindKirby) */
#define FTKIND_JKIRBY      48  /* 0x30: Japan Kirby */
#define SHEIK_ACTION_NSP_AIR_SHOOT          239 /* 0x00EF: Sheik NSP Air Shoot (Action.NSPA_SHOOT) */
void rmxSheikNSPAirShootTransition(GObj *fighter_gobj);
extern void ftKirbyCopySamusSpecialNProcDamage(GObj *fighter_gobj);
extern void ftSamusSpecialNProcDamage(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH16_H_ */
void rmxSheikNSPAirShootTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 action_id;

    /* Switch fighter to aerial physics state */
    mpCommonSetFighterAir(fp);

    /* Determine aerial action ID by character identity */
    if (fp->fkind == FTKIND_KIRBY || fp->fkind == FTKIND_JKIRBY)
    {
        action_id = 0x16B; /* asm 0x805665e8: 0x16B (363) */
    }
    else
    {
        action_id = SHEIK_ACTION_NSP_AIR_SHOOT;
    }

    /* Transition action: carry over animation frame, preserve color animation / hitboxes */
    ftMainSetStatus(fighter_gobj, action_id, fighter_gobj->anim_frame, 1.0f, FTSTATUS_PRESERVE_COLANIM);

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
sb32 rmxSheikNSPGroundShootCollision(GObj *fighter_gobj)
{
    return mpCommonProcFighterOnEdge(fighter_gobj, rmxSheikNSPAirShootTransition);
}
