/* SRD twin of src/remix/callee/rmxPianoDSPCmdThrowAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: afe205a5eee70fa321e18ff2bfa559d2dcb8f648e4b881ad72743acf2c9c5000
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PianoDSP.cmd_throw_air_collision_ (0x805523C0), rmxPianoDSPCmdThrowAirCollision from src/remix/verified/piano_dsp_cmd_throw_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH59_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define PIANO_ACTION_GROUND_CMD_THROW           237 /* 0x00ED: Ground_Cmd_Throw */
#define PIANO_CMD_THROW_STATUS_FLAGS            (FTSTATUS_PRESERVE_MODELPART | FTSTATUS_PRESERVE_EFFECT) /* 0x0024: Preserves animation frame and script state */
void rmxPianoDSPCmdThrowAirToGround(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH59_H_ */
void rmxPianoDSPCmdThrowAirToGround(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Switch kinetics to grounded state */
    mpCommonSetFighterGround(fp);

    /* Transition to Ground_Cmd_Throw, preserving animation frame, speed, and command throw state */
    ftMainSetStatus(fighter_gobj, PIANO_ACTION_GROUND_CMD_THROW, fighter_gobj->anim_frame, 1.0F, PIANO_CMD_THROW_STATUS_FLAGS);
}
void rmxPianoDSPCmdThrowAirCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterLanding(fighter_gobj, rmxPianoDSPCmdThrowAirToGround);
}
