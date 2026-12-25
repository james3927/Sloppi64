/* SRD twin of src/remix/callee/rmxSonicDSPAirChargeCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e9ff5e524722de563259fe2b019a07ef5a3b3ba9df4ffce9eca3565ced699fdd
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicDSP.air_charge_collision_ (0x80560DC0), rmxSonicDSPAirChargeCollision from src/remix/verified/sonic_dsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSonicDSPGroundChargeTransition srd_pull_rmxSonicDSPAirChargeCollision_rmxSonicDSPGroundChargeTransition
#endif
#include <ft/fighter.h>
#include "rmx.h"
extern void dRmxSonicDSPGroundMoveInitial(GObj *fighter_gobj); RMX_XL(dRmxSonicDSPGroundMoveInitial, ftRemixSonicDSPGroundMoveSetStatus)
#define RMX_FP_U32(fp, off) (*(u32*)((u8*)(fp) + (off)))
void rmxSonicDSPGroundChargeTransition(GObj *fighter_gobj) /* 0x80560de8 */
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterGround(fp);

    if (RMX_FWM(RMX_FP_U32, u32, fp, 0xB18) < 6)
    {
        ftMainSetStatus(fighter_gobj, 0xF6, fighter_gobj->anim_frame, 1.0F, 0);
    }
    else dRmxSonicDSPGroundMoveInitial(fighter_gobj);
}
void rmxSonicDSPAirChargeCollision(GObj *fighter_gobj) /* 0x80560dc0 */
{
    mpCommonProcFighterLanding(fighter_gobj, rmxSonicDSPGroundChargeTransition);
}
