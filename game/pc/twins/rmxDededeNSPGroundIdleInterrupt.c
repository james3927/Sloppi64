/* SRD twin of src/remix/callee/rmxDededeNSPGroundIdleInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a097388d8eecfaf8590ceedb50c5149b561f4163368c151ae7a27e654264b4a2
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeNSP.ground_idle_interrupt_ (0x8056D420), rmxDededeNSPGroundIdleInterrupt from src/remix/verified/dedede_nsp_ground_idle_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDededeNSPGroundWalkTransitionInitial from src/remix/verified/bulk036_dededensp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeNSPGroundWalkTransitionInitial srd_pull_rmxDededeNSPGroundIdleInterrupt_rmxDededeNSPGroundWalkTransitionInitial
#define rmxDededeNSPGroundSpitTransition srd_pull_rmxDededeNSPGroundIdleInterrupt_rmxDededeNSPGroundSpitTransition
#define rmxDededeNSPGroundWalkTransitionCheck srd_pull_rmxDededeNSPGroundIdleInterrupt_rmxDededeNSPGroundWalkTransitionCheck
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH33_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include <PR/gu.h>
#define FTKIND_DEDEDE                           64  /* 0x40: King Dedede */
#define DEDEDE_ACTION_NSP_SPIT_GROUND           237 /* 0x00ED: Dedede Spit Ground */
#define KIRBY_ACTION_DEDEDE_NSP_SPIT_GROUND     369 /* 0x0171: Kirby Copied Dedede Spit Ground */
#define DEDEDE_SPIT_DAMAGE                      16  /* Inhale capture spit damage amount */
void rmxDededeNSPGroundWalkTransitionInitial(GObj *gobj);
void rmxDededeNSPGroundSpitTransition(GObj *fighter_gobj);
sb32 rmxDededeNSPCheckForSpit(GObj *fighter_gobj, void (*spit_transition)(GObj *));
sb32 rmxDededeNSPGroundWalkTransitionCheck(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH33_H_ */
void rmxDededeNSPGroundSpitTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    /* Select grounded spit action based on character identity */
    if (fp->fkind == FTKIND_DEDEDE)
    {
        status_id = DEDEDE_ACTION_NSP_SPIT_GROUND;
    }
    else
    {
        status_id = KIRBY_ACTION_DEDEDE_NSP_SPIT_GROUND;
    }

    /* Transition action: flags 0x00A4 = TEXTUREPART (0x80) | MODELPART (0x20) | EFFECT (0x04) */
    ftMainSetStatus(
        fighter_gobj,
        status_id,
        0.0F,
        1.0F,
        FTSTATUS_PRESERVE_TEXTUREPART | FTSTATUS_PRESERVE_MODELPART | FTSTATUS_PRESERVE_EFFECT);

    /* Set capture immunity mask (0x3F) */
    ftParamSetCaptureImmuneMask(fp, 0x3F);

    /* Advance animation events */
    ftMainPlayAnimEventsAll(fighter_gobj);
}
sb32 rmxDededeNSPCheckForSpit(GObj *fighter_gobj, void (*spit_transition)(GObj *))
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check for A button or B button tap */
    if ((fp->input.pl.button_tap & fp->input.button_mask_a) ||
        (fp->input.pl.button_tap & fp->input.button_mask_b))
    {
        /* If an opponent or object is caught in mouth, apply spit damage */
        if (fp->catch_gobj != NULL)
        {
            ftKirbySpecialNApplyCaptureDamage(fighter_gobj, fp->catch_gobj, DEDEDE_SPIT_DAMAGE);
        }

        /* Execute spit transition */
        spit_transition(fighter_gobj);
        return TRUE;
    }

    return FALSE;
}
sb32 rmxDededeNSPGroundWalkTransitionCheck(GObj *fighter_gobj)
{
    if (ftCommonWalkCheckInputSuccess(fighter_gobj) != FALSE)
    {
        rmxDededeNSPGroundWalkTransitionInitial(fighter_gobj);
        return TRUE;
    }

    return FALSE;
}
#ifdef PORT
/* The action table's interrupt callback returns void. The original returns a boolean. */
static sb32 srdDededeGroundIdleInterrupt(GObj *fighter_gobj)
#else
sb32 rmxDededeNSPGroundIdleInterrupt(GObj *fighter_gobj)
#endif
{
    /* 1. Check for Spit input (A or B button tap) */
    if (rmxDededeNSPCheckForSpit(fighter_gobj, rmxDededeNSPGroundSpitTransition))
    {
        return TRUE;
    }

    /* 2. Check for Turn input (stick in opposite direction) */
    if (ftKirbySpecialNTurnCheckGotoTurn(fighter_gobj, ftKirbySpecialNTurnSetStatus))
    {
        return TRUE;
    }

    /* 3. Check for Walk input */
    return rmxDededeNSPGroundWalkTransitionCheck(fighter_gobj);
}

#ifdef PORT
void rmxDededeNSPGroundIdleInterrupt(GObj *fighter_gobj)
{
    (void)srdDededeGroundIdleInterrupt(fighter_gobj);
}
#endif

// ---- pulled in: rmxDededeNSPGroundWalkTransitionInitial from src/remix/verified/bulk036_dededensp.c
#include <ft/ftcommon.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include "rmx.h"
#ifdef PORT
/* Use the native float interface for the starting frame. */
extern void DededeNSP_ground_walk_initial_2_(GObj *gobj, f32 start_frame); RMX_XL(DededeNSP_ground_walk_initial_2_, ftRemixDededeNSPGroundWalkInitial)
static void rmxDededeNSPGroundWalkInitial2(GObj *gobj, f32 start_frame)
{
    DededeNSP_ground_walk_initial_2_(gobj, start_frame);
}
#else
extern void rmxDededeNSPGroundWalkInitial2(GObj *gobj, s32 starting_frame_bits);
#endif
void rmxDededeNSPGroundWalkTransitionInitial(GObj *gobj)
{
    rmxDededeNSPGroundWalkInitial2(gobj, 0);
}
