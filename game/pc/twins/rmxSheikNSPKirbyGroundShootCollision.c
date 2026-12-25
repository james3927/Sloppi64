/* SRD twin of src/remix/callee/rmxSheikNSPKirbyGroundShootCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: fdb7bb0fc7177fc7e036a01676fa7043bb4198bf0e70cd114796ddab27ffdd8d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikNSP.kirby_ground_shoot_collision_ (0x805664E8), rmxSheikNSPKirbyGroundShootCollision from src/remix/verified/kirby_nsp_ground_shoot_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSheikNSPAirShootTransition srd_pull_rmxSheikNSPKirbyGroundShootCollision_rmxSheikNSPAirShootTransition
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH53_H_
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
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define FTKIND_KIRBY                            nFTKindKirby /* Stock Kirby (8) */
#define FTKIND_JKIRBY                           48  /* 0x30: Japan Kirby */
#define SHEIK_ACTION_NSP_AIR_SHOOT              238 /* 0x00EE: Sheik Neutral Special Air Shoot */
#define KIRBY_ACTION_SHEIK_NSP_AIR_SHOOT        361 /* 0x0169: Kirby Copied Sheik NSP Air Shoot */
void rmxSheikNSPAirShootTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH53_H_ */
#undef KIRBY_ACTION_MTWO_NSP_AIR_SHOOT
#undef SHEIK_ACTION_NSP_AIR_SHOOT
#define SHEIK_ACTION_NSP_AIR_SHOOT              239 /* 0x00EF: Sheik.Action.NSPA_SHOOT */
#undef KIRBY_ACTION_SHEIK_NSP_AIR_SHOOT
#define KIRBY_ACTION_SHEIK_NSP_AIR_SHOOT        363 /* 0x016B: Kirby.Action.SHEIK_NSP_Air_Shoot */
void rmxSheikNSPAirShootTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 action_id;

    mpCommonSetFighterAir(fp);

    if (fp->fkind == FTKIND_KIRBY || fp->fkind == FTKIND_JKIRBY)
    {
        action_id = KIRBY_ACTION_SHEIK_NSP_AIR_SHOOT;
    }
    else
    {
        action_id = SHEIK_ACTION_NSP_AIR_SHOOT;
    }

    ftMainSetStatus(fighter_gobj, action_id, fighter_gobj->anim_frame, 1.0F, FTSTATUS_PRESERVE_COLANIM);

    if (fp->fkind == FTKIND_KIRBY || fp->fkind == FTKIND_JKIRBY)
    {
        fp->proc_damage = ftKirbyCopySamusSpecialNProcDamage;
    }
    else
    {
        fp->proc_damage = ftSamusSpecialNProcDamage;
    }
}
void rmxSheikNSPKirbyGroundShootCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnFloor(fighter_gobj, rmxSheikNSPAirShootTransition);
}
