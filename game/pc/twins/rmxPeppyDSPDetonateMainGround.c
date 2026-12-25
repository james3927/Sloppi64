/* SRD twin of src/remix/callee/rmxPeppyDSPDetonateMainGround.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c327cea2fa31e846de1636ee1bee1034fa1cb9fe2aadafd8ffc78b61052cbb39
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeppyDSP.detonate_main_ground (0x80574DA0), rmxPeppyDSPDetonateMainGround from src/remix/verified/dedede_peppy_nsp_dsp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxPeppyDSPDetonateCheck from src/remix/verified/bulk107_peppydsp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeppyDSPDetonateCheck srd_pull_rmxPeppyDSPDetonateMainGround_rmxPeppyDSPDetonateCheck
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH7_H_
#include <ft/fighter.h>
extern void ftAnimEndSetWait(GObj *fighter_gobj);
void rmxPeppyDSPDetonateCheck(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH7_H_ */
void rmxPeppyDSPDetonateMainGround(GObj *fighter_gobj)
{
    volatile s32 frame_pad[2];   /* the asm frame is 0x20 (IDO alone gives 0x18); callees run below it */

    frame_pad[0] = 0;
    rmxPeppyDSPDetonateCheck(fighter_gobj);
    ftAnimEndSetWait(fighter_gobj);
}

// ---- pulled in: rmxPeppyDSPDetonateCheck from src/remix/verified/bulk107_peppydsp.c
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#ifdef PORT
#include <it/itremix/itremixflashbang.h>
#endif
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#define RMX_IT_S32(ip, off) (*(s32 *)((u8 *)(ip) + (off)))
void rmxPeppyDSPDetonateCheck(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 temp = RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0);
    ITStruct *grenade;
    
    RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
    
    if (temp != 0)
    {
#ifdef PORT
        /* Host slot 0xADC is a flag. Resolve the native object to its item data. */
        GObj *active = itRemixFlashbangGetActive(fp);
        grenade = active ? itGetStruct(active) : NULL;
#else
        grenade = (ITStruct *)RMX_AM(RMX_FP_PTR, fp, 0x0ADC, passive_vars.link.boomerang_gobj);
#endif
        if (grenade != NULL)
        {
            if (RMX_AM(RMX_IT_S32, grenade, 0x02C0, lifetime) >= 3)
            {
                RMX_AM(RMX_IT_S32, grenade, 0x02C0, lifetime) = 3;
            }
        }
    }
}
