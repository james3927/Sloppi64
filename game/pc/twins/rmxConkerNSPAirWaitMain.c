/* SRD twin of src/remix/callee/rmxConkerNSPAirWaitMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f804878ed9ecfef0728066e9b314c181e49691a8f90644c48a088ce2827638bf
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerNSP.air_wait_main_ (0x80556ABC), rmxConkerNSPAirWaitMain from src/remix/verified/conker_nsp_wait_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxConkerNSPAirEndInitial from src/remix/verified/bulk019_conkernsp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxConkerNSPAirEndInitial srd_pull_rmxConkerNSPAirWaitMain_rmxConkerNSPAirEndInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH10_H_
#include <ft/fighter.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftparam.h>
#define IN_BUTTON_B     0x4000
void rmxConkerNSPAirEndInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH10_H_ */
void rmxConkerNSPAirWaitMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Continue holding while B button remains held */
    if ((fp->input.pl.button_hold & IN_BUTTON_B) != 0)
    {
        return;
    }

    /* B button was released: release slingshot shot in air */
    rmxConkerNSPAirEndInitial(fighter_gobj);
}

// ---- pulled in: rmxConkerNSPAirEndInitial from src/remix/verified/bulk019_conkernsp.c
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
void rmxConkerNSPAirEndInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 id = RMX_AM(RMX_FP_S32, fp, 8, fkind);
    s32 status = 0xFB;

    if ((id == 8) || (id == 0x30))
    {
        status = 0x149;
    }
    ftMainSetStatus(fighter_gobj, status, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
