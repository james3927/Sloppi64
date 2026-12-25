/* SRD twin of src/remix/callee/rmxMarthDSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 95f53df137868ca0224e8cf0e5c53a3cb6a4bd10af970b3646b2091795951bd3
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarthDSP.ground_collision_ (0x8055D2DC), rmxMarthDSPGroundCollision from src/remix/verified/marth_roy_dsp_collision.c.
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
void rmxMarthDSPGroundToAir(GObj *fighter_gobj) /* 0x8055d324 */
{
    RMX_DSP_GROUND_TO_AIR(fighter_gobj, 2);
}
void rmxMarthDSPGroundCollision(GObj *fighter_gobj) /* 0x8055d2dc */
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxMarthDSPGroundToAir);
}
