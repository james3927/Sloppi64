/* SRD twin of src/remix/callee/rmxEbiNSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 64e8a2c7fb58ebbbe79a7f906d194869ad7cd326dd82df73d54675a615527f28
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): EbiNSP.air_collision_ (0x8057B350), rmxEbiNSPAirCollision from src/remix/verified/goemon_nsp_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxEbiNSPAirToGround srd_pull_rmxEbiNSPAirCollision_rmxEbiNSPAirToGround
#endif
#include <ft/fighter.h>
#include "rmx.h"
extern const u16 dRmxEbiNSPAirToGroundTable[];
#define RMX_AIR_TO_GROUND(gobj, table, base, flags)                                                           \
    do                                                                                                        \
    {                                                                                                         \
        FTStruct *fp = ftGetStruct(gobj);                                                                     \
        mpCommonSetFighterGround(fp);                                                                         \
        ftMainSetStatus((gobj), (table)[ftGetStruct(gobj)->status_id - (base)], (gobj)->anim_frame, 1.0F, (flags)); \
    } while (0)
void rmxEbiNSPAirToGround(GObj *fighter_gobj) /* 0x8057b420 */
{
    RMX_AIR_TO_GROUND(fighter_gobj, dRmxEbiNSPAirToGroundTable, 236, 0x803);
}
void rmxEbiNSPAirCollision(GObj *fighter_gobj) /* 0x8057b350 */
{
    mpCommonProcFighterLanding(fighter_gobj, rmxEbiNSPAirToGround);
}
