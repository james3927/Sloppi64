/* SRD twin of src/remix/callee/rmxDragonKingNSPMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d3bad56cbf8d652fc92bf1e0e4f0532538ee769a51580e2e5f1ddd6eac48b9fc
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DragonKingNSP.main_ (0x8057D894), rmxDragonKingNSPMain from src/remix/verified/dragonking_nsp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH16_H_
#include <ft/fighter.h>
#include <ft/ftcommon.h>
#include <mp/mpcommon.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftanimend.h>
#include <ft/ftdef.h>
#include <gm/gmdef.h>
#include "rmx.h"
extern void ftCommonWaitSetStatus(GObj *fighter_gobj);
extern void ftCommonFallSetStatus(GObj *fighter_gobj);
extern void rmxDragonKingNSPDragonBall(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH16_H_ */
void rmxDragonKingNSPMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    void (*proc_status)(GObj*);

    /* Spawn lightning ball effect and update moveset flags */
    rmxDragonKingNSPDragonBall(fighter_gobj);

    /* Select transition subroutine according to kinetic ground/air state */
    if (fp->ga == nMPKineticsGround)
    {
        proc_status = ftCommonWaitSetStatus;
    }
    else
    {
        proc_status = ftCommonFallSetStatus;
    }

    /* Check animation completion and set target status */
    ftAnimEndCheckSetStatus(fighter_gobj, proc_status);
}
