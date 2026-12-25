/* SRD twin of src/remix/callee/rmxGoemonUSPInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f647857ef123f4f39d65d8587dc291d465fd11eff001e9d25813a006302dfadd
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonUSP.interrupt_ (0x80571530), rmxGoemonUSPInterrupt from src/remix/verified/goemon_usp_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxGoemonUSPCheckTurn srd_pull_rmxGoemonUSPInterrupt_rmxGoemonUSPCheckTurn
#define rmxGoemonUSPSharedInitial srd_pull_rmxGoemonUSPInterrupt_rmxGoemonUSPSharedInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH39_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftdef.h>
#include <ft/ftmain.h>
#include <ft/ftanimend.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <gm/gmcollision.h>
#include <wp/weapon.h>
#include <wp/wpyoshi/wpyoshistar.h>
#include <PR/os.h>
#include "rmx.h"
#define GOEMON_ACTION_USP_ATTACK                224 /* 0x00E0: Goemon USP Attack */
#define GOEMON_ACTION_USP_JUMP                  225 /* 0x00E1: Goemon USP Jump */
#define GOEMON_ACTION_USP_ESCAPE                226 /* 0x00E2: Goemon USP Escape */
#define GOEMON_USP_ESCAPE_SPEED                 14.0F   /* 0x41600000: float 14.0 vertical impulse */
void rmxGoemonUSPCheckTurn(GObj *fighter_gobj);
void rmxGoemonUSPSharedInitial(GObj *fighter_gobj, s32 status_id);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH39_H_ */
void rmxGoemonUSPCheckTurn(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check if control stick X is deflected opposite to facing direction */
    if (((s32)fp->input.pl.stick_range.x * (s32)fp->lr) < -39)
    {
        fp->lr = -fp->lr;
    }
}
void rmxGoemonUSPSharedInitial(GObj *fighter_gobj, s32 status_id)
{
    FTStruct *fp;

    /* Transition action: status_id, frame_begin = 0.0F, anim_speed = 1.0F, flags = 0 */
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, 0);

    /* Play initial animation events */
    ftMainPlayAnimEventsAll(fighter_gobj);

    /* Set temp variable 2 (motion_vars.flags.flag1) to 1 */
    fp = ftGetStruct(fighter_gobj);
    fp->motion_vars.flags.flag1 = 1;
}
void rmxGoemonUSPInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u16 button_tap = fp->input.pl.button_tap;

    /* Check for Attack inputs: A or B button press */
    if (button_tap & (B_BUTTON | A_BUTTON))
    {
        rmxGoemonUSPCheckTurn(fighter_gobj);
        rmxGoemonUSPSharedInitial(fighter_gobj, GOEMON_ACTION_USP_ATTACK);
        return;
    }

    /* Check for Escape inputs: Shield button (Z-trigger) press */
    if (button_tap & fp->input.button_mask_z)
    {
        /* Set upward escape velocity impulse: 14.0F */
        fp->physics.vel_air.y = GOEMON_USP_ESCAPE_SPEED;
        rmxGoemonUSPSharedInitial(fighter_gobj, GOEMON_ACTION_USP_ESCAPE);
        return;
    }

    /* Check for Jump inputs: C button press (CU, CD, CL, CR) */
    if (button_tap & (U_CBUTTONS | D_CBUTTONS | L_CBUTTONS | R_CBUTTONS))
    {
        rmxGoemonUSPCheckTurn(fighter_gobj);
        rmxGoemonUSPSharedInitial(fighter_gobj, GOEMON_ACTION_USP_JUMP);
        return;
    }
}
