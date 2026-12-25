/* SRD twin of src/remix/callee/rmxWarioNSPRecoilGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e63018654e461602be66a1a72fb0162900eb4bfc99cc28a605bb12e0ec1d4d73
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WarioNSP.recoil_ground_collision_ (0x805452E0), rmxWarioNSPRecoilGroundCollision from src/remix/verified/wario_nsp_recoil_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxWarioNSPRecoilAirTransition srd_pull_rmxWarioNSPRecoilGroundCollision_rmxWarioNSPRecoilAirTransition
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH5_H_
#include <ft/fighter.h>
#include "rmx.h"
#define FTKIND_JKIRBY 48   /* 0x30 */
#define WARIO_ACTION_NSP_RECOIL_AIR           0x00E6 /* 230: WarioNSP recoil air    */
#define JKIRBY_ACTION_WARIO_NSP_RECOIL_AIR    0x013B /* 315 */
void rmxWarioNSPRecoilAirTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH5_H_ */
void rmxWarioNSPRecoilAirTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    /* Switch from grounded to aerial physics state */
    mpCommonSetFighterAir(fp);

    /* Branch on Kirby / JKirby copy status vs Wario */
    if ((fp->fkind == nFTKindKirby) || (fp->fkind == FTKIND_JKIRBY))
    {
        status_id = JKIRBY_ACTION_WARIO_NSP_RECOIL_AIR;
    }
    else
    {
        status_id = WARIO_ACTION_NSP_RECOIL_AIR;
    }

    /* Transition to aerial recoil action with clean state */
    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, FTSTATUS_PRESERVE_NONE);

    /* Clamp aerial horizontal velocity */
    ftPhysicsClampAirVelXMax(fp);
}
void rmxWarioNSPRecoilGroundCollision(GObj *fighter_gobj)
{
    /* Monitor floor contact and trigger air transition on edge slip */
    mpCommonProcFighterOnEdge(fighter_gobj, rmxWarioNSPRecoilAirTransition);
}
