/* SRD twin of src/remix/callee/rmxDededeNSPInhaleLoopGroundToAirCheck.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 615b99ad0b57458be2249bdf564127ccafa9a4a1d509503c9e7f8332525debb0
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeNSP.inhale_loop_ground_to_air_check_ (0x8056CF04), rmxDededeNSPInhaleLoopGroundToAirCheck from src/remix/verified/dedede_nsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeNSPInhaleLoopGroundToAirInitial srd_pull_rmxDededeNSPInhaleLoopGroundToAirCheck_rmxDededeNSPInhaleLoopGroundToAirInitial
#endif
#include <ft/fighter.h>
#include "rmx.h"
extern void ftKirbySpecialNSetCatchParams(FTStruct *fp);
extern void dRmxDededeNSPAbsorbSetup(GObj *fighter_gobj); RMX_XL(dRmxDededeNSPAbsorbSetup, srdBsrDededeNSPAbsorbSetup)
#define RMX_FKIND_DEDEDE 0x40
#define RMX_DEDEDE_INHALE_FLAGS 0x4825
void rmxDededeNSPInhaleLoopGroundToAirInitial(GObj *fighter_gobj) /* 0x8056d064 */
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    mpCommonSetFighterAir(fp);
    if (ftGetStruct(fighter_gobj)->fkind == RMX_FKIND_DEDEDE)
    {
        status_id = 241;
    }
    else status_id = 0x175;
    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, RMX_DEDEDE_INHALE_FLAGS);
    ftKirbySpecialNSetCatchParams(fp);
    dRmxDededeNSPAbsorbSetup(fighter_gobj);
}
void rmxDededeNSPInhaleLoopGroundToAirCheck(GObj *fighter_gobj) /* 0x8056cf04 */
{
    mpCommonProcFighterOnFloor(fighter_gobj, rmxDededeNSPInhaleLoopGroundToAirInitial);
}
