/* SRD twin of src/remix/callee/rmxMarthDSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c77bdfbcf43285f5ac1dfe31439d7f88ed9e0d307bdbb6398bbad2eb5dda07ad
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarthDSP.air_collision_ (0x8055D300), rmxMarthDSPAirCollision from src/remix/verified/marth_roy_dsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_DSP_FLAGS 0x2803
#define RMX_DSP_AIR_TO_GROUND(gobj, delta)                                                                      \
    do                                                                                                          \
    {                                                                                                           \
        mpCommonSetFighterGround(ftGetStruct(gobj));                                                            \
        ftMainSetStatus((gobj), ftGetStruct(gobj)->status_id - (delta), (gobj)->anim_frame, 1.0F, RMX_DSP_FLAGS); \
    } while (0)
void rmxMarthDSPAirToGround(GObj *fighter_gobj) /* 0x8055d374 */
{
    RMX_DSP_AIR_TO_GROUND(fighter_gobj, 2);
}
void rmxMarthDSPAirCollision(GObj *fighter_gobj) /* 0x8055d300 */
{
    mpCommonProcFighterLanding(fighter_gobj, rmxMarthDSPAirToGround);
}
