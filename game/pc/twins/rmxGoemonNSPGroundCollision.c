/* SRD twin of src/remix/callee/rmxGoemonNSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 5c95f82d9f20d5e67ed901e1aec09b1547bdc9523d9ba1b5b70ea64e022c88a7
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.ground_collision_ (0x80570AF4), rmxGoemonNSPGroundCollision from src/remix/verified/floor_collision_wrapper.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxGoemonNSPGroundToAir srd_pull_rmxGoemonNSPGroundCollision_rmxGoemonNSPGroundToAir
#endif
#include <ft/fighter.h>
#include "rmx.h"
extern const u16 dRmxGoemonNSPGroundToAirTable[];
#define RMX_GOEMON_NSP_GROUND_BEGIN 229
#define RMX_STATUS_FLAGS_KEEP_FGM_GFX 0x0802
#define RMX_GROUND_TO_AIR(gobj, table, base, flags)                                                        \
    do                                                                                                    \
    {                                                                                                     \
        FTStruct *fp = ftGetStruct(gobj);                                                                 \
        mpCommonSetFighterAir(fp);                                                                        \
        ftMainSetStatus((gobj), (table)[ftGetStruct(gobj)->status_id - (base)], (gobj)->anim_frame, 1.0F, \
                        (flags));                                                                         \
        ftPhysicsClampAirVelXMax(fp);                                                                     \
    } while (0)
void rmxGoemonNSPGroundToAir(GObj *fighter_gobj) /* 0x80570b84 */
{
    RMX_GROUND_TO_AIR(fighter_gobj, dRmxGoemonNSPGroundToAirTable, RMX_GOEMON_NSP_GROUND_BEGIN, RMX_STATUS_FLAGS_KEEP_FGM_GFX);
}
void rmxGoemonNSPGroundCollision(GObj *fighter_gobj) /* 0x80570af4 */
{
    mpCommonProcFighterOnFloor(fighter_gobj, rmxGoemonNSPGroundToAir);
}
