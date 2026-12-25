/* SRD twin of src/remix/callee/rmxGBowserNSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a2ff322bfdbec0ecefadb49c617c03e1eee909c2db404bff4f5606c953ed4e6e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxGBowserNSPAirToGroundFlameCancel srd_pull_rmxGBowserNSPAirCollision_rmxGBowserNSPAirToGroundFlameCancel
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): BowserNSP.gbowser_air_collision_ (0x8054E400), rmxGBowserNSPAirCollision from src/remix/verified/bowser_nsp_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#define GBOWSER_ACTION_NSP_GROUND           228 /* 0x00E4: Giga Bowser NSP Ground Flame Breath */
void rmxGBowserNSPAirToGroundFlameCancel(GObj *fighter_gobj);
extern void mpCommonSetFighterWaitOrLanding(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH16_H_ */
#define dobj (*(DObj **)RMX_AT(fighter_gobj, 0x74, obj))
void rmxGBowserNSPAirToGroundFlameCancel(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 anim_frame;

    /* Switch fighter kinetics to grounded state */
    mpCommonSetFighterGround(fp);

    /*
     * If current animation frame is lower than 16, set frame to 16 so that
     * Giga Bowser will always start shooting flames within 5 frames of landing.
     */
    if (fighter_gobj->anim_frame < 16.0f)
    {
        anim_frame = 16.0f;
    }
    else
    {
        anim_frame = fighter_gobj->anim_frame;
    }

    /* asm 0x8054e49c: rate is the DObj anim speed (lw t7,0x74(a0); lw a3,0x78(t7)), not 1.0 */
    ftMainSetStatus(fighter_gobj, GBOWSER_ACTION_NSP_GROUND, anim_frame, *(f32 *)RMX_AT(dobj, 0x78, anim_speed), FTSTATUS_PRESERVE_NONE);
}
#undef dobj
sb32 rmxGBowserNSPAirCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    void (*proc_landing)(GObj*);

    proc_landing = rmxGBowserNSPAirToGroundFlameCancel;

    /* Flame cancel: if anim_frame >= 20.0f and B button is not held, transition to normal landing */
    if ((fighter_gobj->anim_frame >= 20.0f) && !(fp->input.pl.button_hold & B_BUTTON))
    {
        proc_landing = mpCommonSetFighterWaitOrLanding;
    }

    return mpCommonProcFighterLanding(fighter_gobj, proc_landing);
}
