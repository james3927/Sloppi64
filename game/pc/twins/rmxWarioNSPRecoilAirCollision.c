/* SRD twin of src/remix/callee/rmxWarioNSPRecoilAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 8a33557800e85f918e9b6300ce3a5258f54fe7a46ad77402104341c19c7137f6
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WarioNSP.recoil_air_collision_ (0x80545308), rmxWarioNSPRecoilAirCollision from src/remix/verified/wario_nsp_recoil_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxWarioNSPRecoilGroundTransition srd_pull_rmxWarioNSPRecoilAirCollision_rmxWarioNSPRecoilGroundTransition
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH29_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftanimend.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <mp/mpcommon.h>
#include <gm/gmdef.h>
#include <PR/os.h>
#include "rmx.h"
#define FTKIND_JKIRBY                       48   /* 0x30: Japan Kirby */
#define WARIO_ACTION_NSP_RECOIL_GROUND      229  /* 0x00E5: Wario NSP Recoil Ground */
#define JKIRBY_ACTION_WARIO_NSP_RECOIL_GROUND 314 /* 0x013A: Kirby copied Wario NSP Recoil Ground */
void rmxWarioNSPRecoilGroundTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH29_H_ */
void rmxWarioNSPRecoilGroundTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    /* Set grounded physics state */
    mpCommonSetFighterGround(fp);

    /* Branch on Kirby / JKirby copy status vs Wario */
    if ((fp->fkind == nFTKindKirby) || (fp->fkind == FTKIND_JKIRBY))
    {
        status_id = JKIRBY_ACTION_WARIO_NSP_RECOIL_GROUND;
    }
    else
    {
        status_id = WARIO_ACTION_NSP_RECOIL_GROUND;
    }

    /* Transition action: clean state (0 = FTSTATUS_PRESERVE_NONE) */
    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, FTSTATUS_PRESERVE_NONE);
}
void rmxWarioNSPRecoilAirCollision(GObj *fighter_gobj)
{
    /* Common aerial collision with ledge grab enabled */
    mpCommonProcFighterCliff(fighter_gobj, rmxWarioNSPRecoilGroundTransition);
}
