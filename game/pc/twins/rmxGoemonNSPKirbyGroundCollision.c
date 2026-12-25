/* SRD twin of src/remix/callee/rmxGoemonNSPKirbyGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f707f1d18a837dae4062665eca526285aedd10db00c0be6137f8fb8ca35493a9
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.kirby_ground_collision_ (0x80570B3C), rmxGoemonNSPKirbyGroundCollision from src/remix/verified/floor_collision_wrapper.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxGoemonNSPKirbyGroundToAir srd_pull_rmxGoemonNSPKirbyGroundCollision_rmxGoemonNSPKirbyGroundToAir
#endif
#include <ft/fighter.h>
#include "rmx.h"
extern const u16 dRmxGoemonNSPKirbyGroundToAirTable[];
#define RMX_GOEMON_KIRBY_NSP_GROUND_BEGIN 393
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
void rmxGoemonNSPKirbyGroundToAir(GObj *fighter_gobj) /* 0x80570c44 */
{
    RMX_GROUND_TO_AIR(fighter_gobj, dRmxGoemonNSPKirbyGroundToAirTable, RMX_GOEMON_KIRBY_NSP_GROUND_BEGIN, RMX_STATUS_FLAGS_KEEP_FGM_GFX);
}
void rmxGoemonNSPKirbyGroundCollision(GObj *fighter_gobj) /* 0x80570b3c */
{
    mpCommonProcFighterOnFloor(fighter_gobj, rmxGoemonNSPKirbyGroundToAir);
}
