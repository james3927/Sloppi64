/* SRD twin of src/remix/callee/rmxRoyDSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3042effe3ba25a543f3de673dfbe1c31b3ce0829a8e650d56596f6a75e53d32f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): RoyDSP.ground_collision_ (0x80585E78), rmxRoyDSPGroundCollision from src/remix/verified/marth_roy_dsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_DSP_FLAGS 0x2803
#define RMX_DSP_GROUND_TO_AIR(gobj, delta)                                                                      \
    do                                                                                                          \
    {                                                                                                           \
        mpCommonSetFighterAir(ftGetStruct(gobj));                                                               \
        ftMainSetStatus((gobj), ftGetStruct(gobj)->status_id + (delta), (gobj)->anim_frame, 1.0F, RMX_DSP_FLAGS); \
        ftPhysicsClampAirVelXMax(ftGetStruct(gobj));                                                            \
    } while (0)
void rmxRoyDSPGroundToAir(GObj *fighter_gobj) /* 0x80585ec0 */
{
    RMX_DSP_GROUND_TO_AIR(fighter_gobj, 4);
}
void rmxRoyDSPGroundCollision(GObj *fighter_gobj) /* 0x80585e78 */
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxRoyDSPGroundToAir);
}
