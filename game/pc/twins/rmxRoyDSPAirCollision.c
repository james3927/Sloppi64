/* SRD twin of src/remix/callee/rmxRoyDSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 0d45d029fe3ad4c74ffa0155da30c028c95a4c4eef44826e0dd452ef0ea42a72
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): RoyDSP.air_collision_ (0x80585E9C), rmxRoyDSPAirCollision from src/remix/verified/marth_roy_dsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxRoyDSPAirToGround srd_pull_rmxRoyDSPAirCollision_rmxRoyDSPAirToGround
#endif
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_DSP_FLAGS 0x2803
#define RMX_DSP_AIR_TO_GROUND(gobj, delta)                                                                      \
    do                                                                                                          \
    {                                                                                                           \
        mpCommonSetFighterGround(ftGetStruct(gobj));                                                            \
        ftMainSetStatus((gobj), ftGetStruct(gobj)->status_id - (delta), (gobj)->anim_frame, 1.0F, RMX_DSP_FLAGS); \
    } while (0)
void rmxRoyDSPAirToGround(GObj *fighter_gobj) /* 0x80585f10 */
{
    RMX_DSP_AIR_TO_GROUND(fighter_gobj, 4);
}
void rmxRoyDSPAirCollision(GObj *fighter_gobj) /* 0x80585e9c */
{
    mpCommonProcFighterLanding(fighter_gobj, rmxRoyDSPAirToGround);
}
