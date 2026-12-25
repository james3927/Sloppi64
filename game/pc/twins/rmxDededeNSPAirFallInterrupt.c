/* SRD twin of src/remix/callee/rmxDededeNSPAirFallInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 37f7f892823253540cdcf60aa3979d9d066ebf77db32cdae0efddc6d3c8dfed5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeNSP.air_fall_interrupt_ (0x8056D658), rmxDededeNSPAirFallInterrupt from src/remix/verified/dedede_nsp_air_fall_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeNSPAirSpitTransition srd_pull_rmxDededeNSPAirFallInterrupt_rmxDededeNSPAirSpitTransition
#define rmxDededeNSPCheckForSpit srd_pull_rmxDededeNSPAirFallInterrupt_rmxDededeNSPCheckForSpit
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
#define FTKIND_DEDEDE                       64   /* 0x40: King Dedede */
#define DEDEDE_ACTION_NSP_SPIT_AIR          245  /* 0x00F5: Dedede NSP Air Spit */
#define KIRBY_ACTION_DEDEDE_NSP_SPIT_AIR    377  /* 0x0179: Kirby copied Dedede NSP Air Spit */
#define DEDEDE_SPIT_DAMAGE                  16   /* Inhale capture damage when spitting */
void rmxDededeNSPAirSpitTransition(GObj *fighter_gobj);
sb32 rmxDededeNSPCheckForSpit(GObj *fighter_gobj, void (*spit_transition)(GObj *));
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH29_H_ */
void rmxDededeNSPAirSpitTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    /* Select aerial spit action based on character */
    if (fp->fkind == FTKIND_DEDEDE)
    {
        status_id = DEDEDE_ACTION_NSP_SPIT_AIR;
    }
    else
    {
        status_id = KIRBY_ACTION_DEDEDE_NSP_SPIT_AIR;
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
sb32 rmxDededeNSPAirFallInterrupt(GObj *fighter_gobj)
{
    return rmxDededeNSPCheckForSpit(fighter_gobj, rmxDededeNSPAirSpitTransition);
}
