/* SRD twin of src/remix/callee/rmxEbiNSPAirWaitMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: aafa31161bc3133f30fac84370f0edced1bdef37f4f09b340c0435fb58c1bef9
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): EbiNSP.air_wait_main_ (0x8057B0E4), rmxEbiNSPAirWaitMain from src/remix/verified/ebi_nsp_wait_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxEbiNSPAirEndInitial srd_pull_rmxEbiNSPAirWaitMain_rmxEbiNSPAirEndInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH4_H_
#include <ft/fighter.h>
#include "rmx.h"
#define IN_CB_BUTTON_B B_BUTTON
#define FTKIND_KIRBY      nFTKindKirby
#define FTKIND_JKIRBY     48  /* 0x30 */
#define EBI_ACTION_NSP_AIR_END              238 /* 0x00EE */
#define KIRBY_ACTION_EBI_NSP_AIR_END        426 /* 0x01AA */
void rmxEbiNSPAirEndInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH4_H_ */
void rmxEbiNSPAirEndInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    if ((fp->fkind == FTKIND_KIRBY) || (fp->fkind == FTKIND_JKIRBY))
    {
        status_id = KIRBY_ACTION_EBI_NSP_AIR_END;
    }
    else
    {
        status_id = EBI_ACTION_NSP_AIR_END;
    }

    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
void rmxEbiNSPAirWaitMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (!(fp->input.pl.button_hold & IN_CB_BUTTON_B))
    {
        rmxEbiNSPAirEndInitial(fighter_gobj);
    }
}
