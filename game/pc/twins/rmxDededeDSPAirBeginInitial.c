/* SRD twin of src/remix/callee/rmxDededeDSPAirBeginInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 1043239c73d6b3683040fe005e3abc9f7a00d3e78d1c0bcc782719e4665e47ff
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeDSPDededeOnHitSubroutineEstablishment srd_pull_rmxDededeDSPAirBeginInitial_rmxDededeDSPDededeOnHitSubroutineEstablishment
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeDSPBeginInitial srd_pull_rmxDededeDSPAirBeginInitial_rmxDededeDSPBeginInitial
#endif
// SRD callee unit (make_callee.py): DededeDSP.air_begin_initial_ (0x8056DBE4), rmxDededeDSPAirBeginInitial from src/remix/verified/bulk033_dedededsp_p0.c.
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
void rmxDededeDSPAirBeginInitial(GObj *arg0)
{
    rmxDededeDSPBeginInitial(arg0, 0xFB);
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
