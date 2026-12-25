/* SRD twin of src/remix/callee/rmxDededeDSPGroundBeginInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: bdbfc81cda06233e5582c38f113a0cc27be596a11c2e7fbaccb89d91aae667a0
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeDSPDededeOnHitSubroutineEstablishment srd_pull_rmxDededeDSPGroundBeginInitial_rmxDededeDSPDededeOnHitSubroutineEstablishment
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeDSPBeginInitial srd_pull_rmxDededeDSPGroundBeginInitial_rmxDededeDSPBeginInitial
#endif
// SRD callee unit (make_callee.py): DededeDSP.ground_begin_initial_ (0x8056DBC0), rmxDededeDSPGroundBeginInitial from src/remix/verified/bulk033_dedededsp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDededeDSPBeginInitial from src/remix/verified/bulk033_dedededsp_p1.c.
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxDededeDSPBeginInitial(GObj *fighter_gobj, s32 status_id);
void rmxDededeDSPGroundBeginInitial(GObj *arg0)
{
    rmxDededeDSPBeginInitial(arg0, 0xF8);
}

// ---- pulled in: rmxDededeDSPBeginInitial from src/remix/verified/bulk033_dedededsp_p1.c
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
extern void rmxDededeDSPDededeOnHitSubroutineEstablishment(FTStruct *fp);
extern void dedede_on_hit_subroutine_(void); RMX_XL(dedede_on_hit_subroutine_, ftRemixDededeDSPOnHit)
void rmxDededeDSPBeginInitial(GObj *fighter_gobj, s32 status_id)
{
    FTStruct *fp;

    fp = ftGetStruct(fighter_gobj);
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
    rmxDededeDSPDededeOnHitSubroutineEstablishment(fp);

    if (RMX_FWM(RMX_FP_S32, s32, fp, 0x0AE4) != 2)
    {
        RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) = 0;
    }
    else
    {
        RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) = 1;
    }
}
void rmxDededeDSPDededeOnHitSubroutineEstablishment(FTStruct *fp)
{
    *(void **)RMX_AT(fp, 0x09EC, proc_damage) = (void *)dedede_on_hit_subroutine_;
    *(GObj **)RMX_FWA(GObj *, fp, 0x0B20, srdBsrDededeDSPMinion, 8) = NULL;
    RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
}
