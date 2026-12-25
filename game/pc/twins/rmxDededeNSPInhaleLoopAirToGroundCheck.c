/* SRD twin of src/remix/callee/rmxDededeNSPInhaleLoopAirToGroundCheck.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 687810e22c3bfc13e776c003f98da46b35688de2fd7dad20e49772a4fa713b29
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeNSP.inhale_loop_air_to_ground_check_ (0x8056CF24), rmxDededeNSPInhaleLoopAirToGroundCheck from src/remix/verified/dedede_nsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeNSPInhaleLoopAirToGroundInitial srd_pull_rmxDededeNSPInhaleLoopAirToGroundCheck_rmxDededeNSPInhaleLoopAirToGroundInitial
#endif
#include <ft/fighter.h>
#include "rmx.h"
extern void ftKirbySpecialNSetCatchParams(FTStruct *fp);
extern void dRmxDededeNSPAbsorbSetup(GObj *fighter_gobj); RMX_XL(dRmxDededeNSPAbsorbSetup, srdBsrDededeNSPAbsorbSetup)
#define RMX_FKIND_DEDEDE 0x40
#define RMX_DEDEDE_INHALE_FLAGS 0x4825
void rmxDededeNSPInhaleLoopAirToGroundInitial(GObj *fighter_gobj) /* 0x8056cffc */
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    mpCommonSetFighterGround(fp);
    if (ftGetStruct(fighter_gobj)->fkind == RMX_FKIND_DEDEDE)
    {
        status_id = 232;
    }
    else status_id = 0x16D;
    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, RMX_DEDEDE_INHALE_FLAGS);
    ftKirbySpecialNSetCatchParams(fp);
    dRmxDededeNSPAbsorbSetup(fighter_gobj);
}
void rmxDededeNSPInhaleLoopAirToGroundCheck(GObj *fighter_gobj) /* 0x8056cf24 */
{
    mpCommonProcFighterLanding(fighter_gobj, rmxDededeNSPInhaleLoopAirToGroundInitial);
}
