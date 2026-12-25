/* SRD twin of src/remix/callee/rmxSonicDSPAirMoveCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7b5aa1dd3acaa7ce29f311ddd378e3be3ffbc7874e6835855d09be786919a978
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSonicDSPGroundMoveTransition srd_pull_rmxSonicDSPAirMoveCollision_rmxSonicDSPGroundMoveTransition
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): SonicDSP.air_move_collision_ (0x8056125C), rmxSonicDSPAirMoveCollision from src/remix/verified/sonic_dsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
void rmxSonicDSPGroundMoveTransition(GObj *fighter_gobj) /* 0x805612a4 */
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterGround(fp);
    ftMainSetStatus(fighter_gobj, 0xF7, fighter_gobj->anim_frame, 1.0F, 0);
}
void rmxSonicDSPAirMoveCollision(GObj *fighter_gobj) /* 0x8056125c */
{
#define fp ftGetStruct(fighter_gobj)
    if (*(u32 *)RMX_AT(fp, 0x184, motion_vars.flags.flag2) == 0)
#undef fp
    {
        mpCommonProcFighterLanding(fighter_gobj, rmxSonicDSPGroundMoveTransition);
    }
    else mpCommonProcFighterCliffWaitOrLanding(fighter_gobj);
}
