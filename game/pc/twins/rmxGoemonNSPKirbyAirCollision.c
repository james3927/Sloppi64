/* SRD twin of src/remix/callee/rmxGoemonNSPKirbyAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 9f4adc4a41b46482ae8b79e7b0da54880837cce6a8093157ccb2cbc7a54ab341
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.kirby_air_collision_ (0x80570B60), rmxGoemonNSPKirbyAirCollision from src/remix/verified/goemon_nsp_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxGoemonNSPKirbyAirToGround srd_pull_rmxGoemonNSPKirbyAirCollision_rmxGoemonNSPKirbyAirToGround
#endif
#include <ft/fighter.h>
#include "rmx.h"
extern const u16 dRmxGoemonNSPKirbyAirToGroundTable[];
#define RMX_AIR_TO_GROUND(gobj, table, base, flags)                                                           \
    do                                                                                                        \
    {                                                                                                         \
        FTStruct *fp = ftGetStruct(gobj);                                                                     \
        mpCommonSetFighterGround(fp);                                                                         \
        ftMainSetStatus((gobj), (table)[ftGetStruct(gobj)->status_id - (base)], (gobj)->anim_frame, 1.0F, (flags)); \
    } while (0)
void rmxGoemonNSPKirbyAirToGround(GObj *fighter_gobj) /* 0x80570ca8 */
{
    RMX_AIR_TO_GROUND(fighter_gobj, dRmxGoemonNSPKirbyAirToGroundTable, 400, 0x802);
}
void rmxGoemonNSPKirbyAirCollision(GObj *fighter_gobj) /* 0x80570b60 */
{
    mpCommonProcFighterLanding(fighter_gobj, rmxGoemonNSPKirbyAirToGround);
}
