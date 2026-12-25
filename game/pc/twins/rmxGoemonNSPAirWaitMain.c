/* SRD twin of src/remix/callee/rmxGoemonNSPAirWaitMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4ffb8687766caf07c3bf242c5c8d76477f6ea651f654b759dcf726b5247287e3
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.air_wait_main_ (0x80570704), rmxGoemonNSPAirWaitMain from src/remix/verified/goemon_nsp_air_wait_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH31_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <ef/efmanager.h>
#include <PR/os.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define FTKIND_JKIRBY                           48  /* 0x30: Japanese Kirby */
#define GOEMON_ACTION_NSP_AIR_END               238 /* 0x00EE: Pipe Charge Air End */
#define KIRBY_ACTION_GOEMON_NSP_AIR_END         402 /* 0x0192: Kirby Pipe Charge Air End */
#define GOEMON_NSP_CHARGE_TIME                  18  /* Frames required to reach fully-charged state */
#define GFX_GOEMON_CHARGE                       0x73 /* Color animation routine ID for full charge */
#define SFX_RYO_SHOOT_1                         28  /* Sound effect ID 1 on full charge */
#define SFX_RYO_SHOOT_2                         65  /* Sound effect ID 2 on full charge */
#ifndef PORT  /* rmx_pc_decls.h declares it for the PC */
extern void RMX_XN(func_800269C0_275C0)(u16 fgm_id);
#endif
void rmxGoemonNSPAirEndInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH31_H_ */
void rmxGoemonNSPAirEndInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    if (fp->fkind == nFTKindKirby || fp->fkind == FTKIND_JKIRBY)
    {
        status_id = KIRBY_ACTION_GOEMON_NSP_AIR_END;
    }
    else
    {
        status_id = GOEMON_ACTION_NSP_AIR_END;
    }

    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
void rmxGoemonNSPAirWaitMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* If charge duration reached threshold, play sound effects and trigger charge GFX */
    if (RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) == GOEMON_NSP_CHARGE_TIME)
    {
        RMX_FWM(RMX_FP_S32, s32, fp, 0x0B1C) = TRUE;

        func_800269C0_275C0(SFX_RYO_SHOOT_1);
        func_800269C0_275C0(SFX_RYO_SHOOT_2);
        ftParamCheckSetFighterColAnimID(fighter_gobj, GFX_GOEMON_CHARGE, 0);
    }

    /* Increment charge timer */
    RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait)++;

    /* If B button released, fire projectile and transition to ending action */
    if (!(fp->input.pl.button_hold & B_BUTTON))
    {
        rmxGoemonNSPAirEndInitial(fighter_gobj);
    }
}
