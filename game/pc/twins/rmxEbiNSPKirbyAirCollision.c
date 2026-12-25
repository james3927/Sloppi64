/* SRD twin of src/remix/callee/rmxEbiNSPKirbyAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e820edbc6d9a5ea16cfa8306c22a62ffc754501bb76eb6bb14782c2b776c9f46
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): EbiNSP.kirby_air_collision_ (0x8057B398), rmxEbiNSPKirbyAirCollision from src/remix/verified/goemon_nsp_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxEbiNSPKirbyAirToGround srd_pull_rmxEbiNSPKirbyAirCollision_rmxEbiNSPKirbyAirToGround
#endif
#include <ft/fighter.h>
#include "rmx.h"
extern const u16 dRmxEbiNSPKirbyAirToGroundTable[];
#define RMX_AIR_TO_GROUND(gobj, table, base, flags)                                                           \
    do                                                                                                        \
    {                                                                                                         \
        FTStruct *fp = ftGetStruct(gobj);                                                                     \
        mpCommonSetFighterGround(fp);                                                                         \
        ftMainSetStatus((gobj), (table)[ftGetStruct(gobj)->status_id - (base)], (gobj)->anim_frame, 1.0F, (flags)); \
    } while (0)
void rmxEbiNSPKirbyAirToGround(GObj *fighter_gobj) /* 0x8057b4e0 */
{
    RMX_AIR_TO_GROUND(fighter_gobj, dRmxEbiNSPKirbyAirToGroundTable, 424, 0x802);
}
void rmxEbiNSPKirbyAirCollision(GObj *fighter_gobj) /* 0x8057b398 */
{
    mpCommonProcFighterLanding(fighter_gobj, rmxEbiNSPKirbyAirToGround);
}
