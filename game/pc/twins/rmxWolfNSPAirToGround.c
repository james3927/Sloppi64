/* SRD twin of src/remix/callee/rmxWolfNSPAirToGround.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3da6d753a0b949445a0298e0a0a30d09e5476a3b20e776f9596ee8d60b407a3d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WolfNSP.air_to_ground_ (0x80554184), rmxWolfNSPAirToGround from src/remix/verified/wolf_nsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_FKIND_JKIRBY 0x30
void rmxWolfNSPAirToGround(GObj *fighter_gobj) /* 0x80554184 */
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    mpCommonSetFighterGround(fp);
    if ((fp->fkind == nFTKindKirby) || (fp->fkind == RMX_FKIND_JKIRBY))
    {
        status_id = 0x142;
    }
    else status_id = 225;
    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, 1);
}
