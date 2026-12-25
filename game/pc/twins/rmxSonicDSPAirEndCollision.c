/* SRD twin of src/remix/callee/rmxSonicDSPAirEndCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 802d0843d7691564c846c18f1ffb5f4de8636b17b9a06ea170a373123017d1a5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicDSP.air_end_collision_ (0x805613D8), rmxSonicDSPAirEndCollision from src/remix/verified/sonic_dsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSonicDSPGroundEndTransition srd_pull_rmxSonicDSPAirEndCollision_rmxSonicDSPGroundEndTransition
#endif
#include <ft/fighter.h>
#include "rmx.h"
void rmxSonicDSPGroundEndTransition(GObj *fighter_gobj) /* 0x80561400 */
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterGround(fp);
    ftMainSetStatus(fighter_gobj, 0xF8, fighter_gobj->anim_frame, 1.0F, 0);
}
void rmxSonicDSPAirEndCollision(GObj *fighter_gobj) /* 0x805613d8 */
{
    mpCommonProcFighterLanding(fighter_gobj, rmxSonicDSPGroundEndTransition);
}
