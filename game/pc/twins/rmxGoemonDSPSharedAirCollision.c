/* SRD twin of src/remix/callee/rmxGoemonDSPSharedAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4aa1ab2532ee972f0c2844a6c4b0703187aad407f7559c45418d91cfefd49dc4
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonDSP.shared_air_collision_ (0x805720D4), rmxGoemonDSPSharedAirCollision from src/remix/verified/goemon_dsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_GOEMON_DSP_FLAGS (FTSTATUS_PRESERVE_HIT | FTSTATUS_PRESERVE_COLANIM) /* 0x0003 */
void rmxGoemonDSPSharedAirToGround(GObj *fighter_gobj) /* 0x80572144 */
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterGround(fp);
    ftMainSetStatus(fighter_gobj, ftGetStruct(fighter_gobj)->status_id - 5, fighter_gobj->anim_frame, 1.0F,
                    RMX_GOEMON_DSP_FLAGS);
}
void rmxGoemonDSPSharedAirCollision(GObj *fighter_gobj) /* 0x805720d4 */
{
    mpCommonProcFighterLanding(fighter_gobj, rmxGoemonDSPSharedAirToGround);
}
