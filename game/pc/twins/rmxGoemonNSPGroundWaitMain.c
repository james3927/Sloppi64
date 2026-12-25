/* SRD twin of src/remix/callee/rmxGoemonNSPGroundWaitMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a304ea8ebdbeeb6f58bacfe91453831436f77d967a5c987e4031e8566ca21913
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.ground_wait_main_ (0x80570688), rmxGoemonNSPGroundWaitMain from src/remix/verified/goemon_nsp_ground_wait_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxGoemonNSPGroundEndInitial srd_pull_rmxGoemonNSPGroundWaitMain_rmxGoemonNSPGroundEndInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH3_H_
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32*)((u8*)(fp) + (off)))
#define RMX_FTKIND_JKIRBY  48
#define GOEMON_ACTION_NSP_GROUND_END        235 /* 0x00EB */
#define KIRBY_ACTION_GOEMON_NSP_GROUND_END  399 /* 0x018F */
#define GOEMON_NSP_CHARGE_TIME              18
#define SFX_RYO_SHOOT_1                     28
#define SFX_RYO_SHOOT_2                     65
#define GFX_GOEMON_CHARGE                   0x73 /* 115 */
#ifndef PORT  /* rmx_pc_decls.h declares it for the PC */
extern void *RMX_XN(func_800269C0_275C0)(u16 fgm_id);
#endif
void rmxGoemonNSPGroundEndInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH3_H_ */
void rmxGoemonNSPGroundEndInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    if (fp->fkind == nFTKindKirby || fp->fkind == RMX_FTKIND_JKIRBY)
    {
        status_id = KIRBY_ACTION_GOEMON_NSP_GROUND_END;
    }
    else
    {
        status_id = GOEMON_ACTION_NSP_GROUND_END;
    }

    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
void rmxGoemonNSPGroundWaitMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (RMX_AM(RMX_FP_S32, fp, 0xB18, status_vars.common.dead.wait) == GOEMON_NSP_CHARGE_TIME)
    {
        RMX_FWM(RMX_FP_S32, s32, fp, 0xB1C) = TRUE;

        func_800269C0_275C0(SFX_RYO_SHOOT_1);
        func_800269C0_275C0(SFX_RYO_SHOOT_2);
        ftParamCheckSetFighterColAnimID(fighter_gobj, GFX_GOEMON_CHARGE, 0);
    }

    RMX_AM(RMX_FP_S32, fp, 0xB18, status_vars.common.dead.wait)++;

    if (!(fp->input.pl.button_hold & B_BUTTON))
    {
        rmxGoemonNSPGroundEndInitial(fighter_gobj);
    }
}
