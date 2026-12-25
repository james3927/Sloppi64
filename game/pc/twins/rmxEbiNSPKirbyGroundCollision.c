/* SRD twin of src/remix/callee/rmxEbiNSPKirbyGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a9c84687dd512be7c0e6b92ec05853c3703044124433916e0176533a05b49166
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): EbiNSP.kirby_ground_collision_ (0x8057B374), rmxEbiNSPKirbyGroundCollision from src/remix/verified/floor_collision_wrapper.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
extern const u16 dRmxEbiNSPKirbyGroundToAirTable[];
#define RMX_EBI_KIRBY_NSP_GROUND_BEGIN 417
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
void rmxEbiNSPKirbyGroundToAir(GObj *fighter_gobj) /* 0x8057b47c */
{
    RMX_GROUND_TO_AIR(fighter_gobj, dRmxEbiNSPKirbyGroundToAirTable, RMX_EBI_KIRBY_NSP_GROUND_BEGIN, RMX_STATUS_FLAGS_KEEP_FGM_GFX);
}
void rmxEbiNSPKirbyGroundCollision(GObj *fighter_gobj) /* 0x8057b374 */
{
    mpCommonProcFighterOnFloor(fighter_gobj, rmxEbiNSPKirbyGroundToAir);
}
