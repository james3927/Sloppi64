/* SRD twin of src/remix/callee/rmxGoemonNSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e8ac933784bb0f697198afc5714d9e38d4467ec3c70882887ecf740a32934634
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.air_collision_ (0x80570B18), rmxGoemonNSPAirCollision from src/remix/verified/goemon_nsp_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxGoemonNSPAirToGround srd_pull_rmxGoemonNSPAirCollision_rmxGoemonNSPAirToGround
#endif
#include <ft/fighter.h>
#include "rmx.h"
extern const u16 dRmxGoemonNSPAirToGroundTable[];
#define RMX_AIR_TO_GROUND(gobj, table, base, flags)                                                           \
    do                                                                                                        \
    {                                                                                                         \
        FTStruct *fp = ftGetStruct(gobj);                                                                     \
        mpCommonSetFighterGround(fp);                                                                         \
        ftMainSetStatus((gobj), (table)[ftGetStruct(gobj)->status_id - (base)], (gobj)->anim_frame, 1.0F, (flags)); \
    } while (0)
void rmxGoemonNSPAirToGround(GObj *fighter_gobj) /* 0x80570be8 */
{
    RMX_AIR_TO_GROUND(fighter_gobj, dRmxGoemonNSPAirToGroundTable, 236, 0x802);
}
void rmxGoemonNSPAirCollision(GObj *fighter_gobj) /* 0x80570b18 */
{
    mpCommonProcFighterLanding(fighter_gobj, rmxGoemonNSPAirToGround);
}
