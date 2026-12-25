/* SRD twin of src/remix/callee/rmxLankyDSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 0d3cee7208d304b79bd48d0b67779d38cba1180e7cf98b6221898424989e4514
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyDSP.ground_collision_ (0x8058A6B0), rmxLankyDSPGroundCollision from src/remix/verified/lanky_dsp_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxLankyDSPGroundToAir srd_pull_rmxLankyDSPGroundCollision_rmxLankyDSPGroundToAir
#endif
#include <ft/fighter.h>
#include "rmx.h"
extern void dRmxLankyDSPWaitInitial(GObj *fighter_gobj); RMX_XL(dRmxLankyDSPWaitInitial, ftRemixLankyDSPWaitSetStatus)
void rmxLankyDSPGroundToAir(GObj *fighter_gobj) /* 0x8058a6d4 */
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterAir(fp);
    dRmxLankyDSPWaitInitial(fighter_gobj);
    ftPhysicsClampAirVelXMax(ftGetStruct(fighter_gobj));
}
void rmxLankyDSPGroundCollision(GObj *fighter_gobj) /* 0x8058a6b0 */
{
    mpCommonProcFighterOnFloor(fighter_gobj, rmxLankyDSPGroundToAir);
}
