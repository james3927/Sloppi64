/* SRD twin of src/remix/callee/rmxBanjoNSPAirShootBackwardCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 2575dd59d742ced4d9b24b9f6edca66d6c592ac515ee21cca6a584c0080308af
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoNSP.air_shoot_backward_collision_ (0x8057820C), rmxBanjoNSPAirShootBackwardCollision from src/remix/verified/banjo_nsp_air_shoot_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH23_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftanimend.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include "rmx.h"
#define FTKIND_BANJO       68  /* 0x44 */
#define CHAR_ID_BANJO      FTKIND_BANJO
#define BANJO_ACTION_NSP_GROUND_SHOOT_BACKWARD       227 /* 0x00E3 */
#define JKIRBY_ACTION_BANJO_NSP_GROUND_SHOOT_BACKWARD 413 /* 0x019D */
void rmxBanjoNSPGroundShootBackwardTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH23_H_ */
void rmxBanjoNSPGroundShootBackwardTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    mpCommonSetFighterGround(fp);

    if (fp->fkind == CHAR_ID_BANJO)
    {
        status_id = BANJO_ACTION_NSP_GROUND_SHOOT_BACKWARD;
    }
    else
    {
        status_id = JKIRBY_ACTION_BANJO_NSP_GROUND_SHOOT_BACKWARD;
    }

    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, FTSTATUS_PRESERVE_COLANIM);
}
sb32 rmxBanjoNSPAirShootBackwardCollision(GObj *fighter_gobj)
{
    return mpCommonProcFighterCliff(fighter_gobj, rmxBanjoNSPGroundShootBackwardTransition);
}
