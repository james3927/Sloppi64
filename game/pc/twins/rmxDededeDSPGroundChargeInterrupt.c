/* SRD twin of src/remix/callee/rmxDededeDSPGroundChargeInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c17fff71144418e864fc4c24e1e3b5a70efa27ffd89258e3b58f9cecc5057401
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeDSP.ground_charge_interrupt_ (0x8056DFE8), rmxDededeDSPGroundChargeInterrupt from src/remix/verified/dedede_dsp_ground_charge_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDededeDSPGroundShootInitial from src/remix/verified/bulk034_dedededsp_p0.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeDSPGroundShootInitial srd_pull_rmxDededeDSPGroundChargeInterrupt_rmxDededeDSPGroundShootInitial
#define rmxDededeDSPDestroyAttachedMinion srd_pull_rmxDededeDSPGroundChargeInterrupt_rmxDededeDSPDestroyAttachedMinion
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH42_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#define DEDEDE_DSP_MINION_RUMMAGE_TIME          12      /* Minimum rummage ticks before Dedede can toss minion */
#define DEDEDE_DSP_FAKE_ITEM_ID                 0x001C  /* Item kind override (28) to suppress smoke puff GFX */
void rmxDededeDSPGroundShootInitial(GObj *gobj);
void rmxDededeDSPDestroyAttachedMinion(FTStruct *fp);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH42_H_ */
void rmxDededeDSPDestroyAttachedMinion(FTStruct *fp)
{
    GObj *item_gobj = (GObj *)RMX_FWMA(RMX_FP_PTR, GObj *, fp, 0x0B20, srdBsrDededeDSPMinion, sizeof(GObj *));

    if (item_gobj != NULL)
    {
        ITStruct *ip = itGetStruct(item_gobj);

        /* Clear attached item reference */
        RMX_FWMA(RMX_FP_PTR, GObj *, fp, 0x0B20, srdBsrDededeDSPMinion, sizeof(GObj *)) = NULL;

        /* Override item kind to 0x001C to suppress puff smoke graphics */
        ip->kind = DEDEDE_DSP_FAKE_ITEM_ID;

        /* Destroy minion item object */
        itMainDestroyItem(item_gobj);
    }
}
void rmxDededeDSPGroundChargeInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 timer = RMX_FWM(RMX_FP_S32, s32, fp, 0x0B1C);

    /* Check if Dedede has rummaged long enough (>= 12 frames) and released B */
    if (timer >= DEDEDE_DSP_MINION_RUMMAGE_TIME)
    {
        if (!(fp->input.pl.button_hold & B_BUTTON))
        {
            /* B was released: transition to grounded minion toss */
            rmxDededeDSPGroundShootInitial(fighter_gobj);
            return;
        }
    }

    /* Check if shield (Z-trigger) was tapped to cancel into idle */
    if (fp->input.pl.button_tap & fp->input.button_mask_z)
    {
        /* Clean up attached minion before canceling */
        rmxDededeDSPDestroyAttachedMinion(fp);

        /* Transition to standard grounded wait / idle state */
        ftCommonWaitSetStatus(fighter_gobj);
    }
}

// ---- pulled in: rmxDededeDSPGroundShootInitial from src/remix/verified/bulk034_dedededsp_p0.c
extern void rmxDededeDSPAttachMinion(GObj *arg0);
void rmxDededeDSPGroundShootInitial(GObj *gobj)
{
    FTStruct *fp;

    fp = ftGetStruct(gobj);
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB28) = 0;
    ftMainSetStatus(gobj, 0xFA, 0.0F, 1.0F, 0);
    RMX_BS(u8, fp, 0x192, 0x80, ((fp)->is_special_interrupt = 1));
    if (RMX_FWMA(RMX_FP_PTR, GObj *, fp, 0xB20, srdBsrDededeDSPMinion, sizeof(GObj *)) == NULL)
    {
        rmxDededeDSPAttachMinion(gobj);
    }
    ftMainPlayAnimEventsAll(gobj);
    RMX_AM(RMX_FP_PTR, fp, 0x9EC, proc_damage) = (void *)RMX_VS(0x8056DDA8, ftRemixDededeDSPOnHit);
}
