/* SRD twin of src/remix/callee/rmxPianoUSPCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b9d6f44f50a1e4195666d89a2de35926bb8eab2c346b6d8dff099f9f9d87dfaa
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PianoUSP.collision_ (0x80551C0C), rmxPianoUSPCollision from src/remix/verified/mario_hi_map_clone.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
typedef union RmxBits
{
    u32 u;
    f32 f;
} RmxBits;
static void rmxHiMap(GObj *fighter_gobj, u32 lag_bits)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    RmxBits lag;

    lag.u = lag_bits;

    if (fp->ga == nMPKineticsAir)
    {
        if ((fp->motion_vars.flags.flag1 == 0) || (fp->physics.vel_air.y >= 0.0F))
        {
            mpCommonCheckFighterProject(fighter_gobj);
        }
        else if (mpCommonCheckFighterPassCliff(fighter_gobj, ftMarioSpecialHiProcPass) != FALSE)
        {
            if (fp->coll_data.mask_stat & MAP_FLAG_CLIFF_MASK)
            {
                ftCommonCliffCatchSetStatus(fighter_gobj);
            }
            else ftCommonLandingFallSpecialSetStatus(fighter_gobj, 0, lag.f);
        }
    }
    else mpCommonSetFighterFallOnEdgeBreak(fighter_gobj);
}
void rmxPianoUSPCollision(GObj *g) { rmxHiMap(g, 0x3e205c29); }
