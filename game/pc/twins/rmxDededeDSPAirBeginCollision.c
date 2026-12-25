/* SRD twin of src/remix/callee/rmxDededeDSPAirBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b2d1ff1599c0bbf30ae3edb79469f6d0ba575e7fb6fd1a52efb3cb73f742a482
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeDSP.air_begin_collision_ (0x8056DD10), rmxDededeDSPAirBeginCollision from src/remix/verified/dedede_dsp_air_begin_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeDSPGroundBeginTransition srd_pull_rmxDededeDSPAirBeginCollision_rmxDededeDSPGroundBeginTransition
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH46_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define DEDEDE_ACTION_DSPG_BEGIN                248 /* 0x00F8: King Dedede Down Special Ground Begin */
void rmxDededeDSPGroundBeginTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH46_H_ */
void rmxDededeDSPGroundBeginTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterGround(fp);

    ftMainSetStatus(
        fighter_gobj,
        DEDEDE_ACTION_DSPG_BEGIN,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_COLANIM);

    fp->proc_damage = (void (*)(GObj *))RMX_VS(0x8056DDA8, ftRemixDededeDSPOnHit);
}
void rmxDededeDSPAirBeginCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterLanding(fighter_gobj, rmxDededeDSPGroundBeginTransition);
}
