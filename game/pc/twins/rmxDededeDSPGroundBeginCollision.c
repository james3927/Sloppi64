/* SRD twin of src/remix/callee/rmxDededeDSPGroundBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: dec819599994dbb4852f717fa591ff68e640705823cbc164dd58e4aa94a2fc05
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): DededeDSP.ground_begin_collision_ (0x8056DCEC), rmxDededeDSPGroundBeginCollision from src/remix/verified/dedede_dsp_ground_begin_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeDSPDestroyAttachedMinion srd_pull_rmxDededeDSPGroundBeginCollision_rmxDededeDSPDestroyAttachedMinion
#define rmxDededeDSPOnHitSubroutine srd_pull_rmxDededeDSPGroundBeginCollision_rmxDededeDSPOnHitSubroutine
#define rmxDededeDSPAirBeginTransition srd_pull_rmxDededeDSPGroundBeginCollision_rmxDededeDSPAirBeginTransition
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH45_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <mp/mpcommon.h>
#include <it/itmain.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define DEDEDE_ACTION_DSP_AIR_BEGIN             251 /* 0x00FB: Dedede Down Special Air Begin (Rummage Startup) */
#define DEDEDE_DSP_FAKE_ITEM_ID                 0x001C /* Item kind override (28) to suppress smoke GFX */
void rmxDededeDSPDestroyAttachedMinion(FTStruct *fp);
void rmxDededeDSPOnHitSubroutine(GObj *fighter_gobj);
void rmxDededeDSPAirBeginTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH45_H_ */
void rmxDededeDSPDestroyAttachedMinion(FTStruct *fp)
{
    GObj *item_gobj = (GObj *)*(GObj **)RMX_FWA(GObj *, fp, 0x0B20, srdBsrDededeDSPMinion, 8);

    if (item_gobj != NULL)
    {
        ITStruct *ip = *(ITStruct **)RMX_AT(item_gobj, 0x0084, user_data.p);

        *(GObj **)RMX_FWA(GObj *, fp, 0x0B20, srdBsrDededeDSPMinion, 8) = NULL;

        /* Override item kind (offset 0x0C) to suppress smoke gfx */
        ip->kind = DEDEDE_DSP_FAKE_ITEM_ID;
        itMainDestroyItem(item_gobj);
    }
}
void rmxDededeDSPOnHitSubroutine(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    *(s32 *)RMX_SX(fp, 0x0AE4, passive_vars, 8) = 0;
    rmxDededeDSPDestroyAttachedMinion(fp);
}
void rmxDededeDSPAirBeginTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterAir(fp);
    ftPhysicsClampAirVelXMax(fp);
    ftMainSetStatus(fighter_gobj, DEDEDE_ACTION_DSP_AIR_BEGIN, fighter_gobj->anim_frame, 1.0F, FTSTATUS_PRESERVE_COLANIM);

    fp->proc_damage = rmxDededeDSPOnHitSubroutine;
}
void rmxDededeDSPGroundBeginCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxDededeDSPAirBeginTransition);
}
