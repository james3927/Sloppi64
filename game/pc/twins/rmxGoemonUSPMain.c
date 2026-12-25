/* SRD twin of src/remix/callee/rmxGoemonUSPMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a43b71e683bcd719e48326846906b735568c1a22fdbeef9bf437da9f75b1f583
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonUSP.main_ (0x805713C0), rmxGoemonUSPMain from src/remix/verified/goemon_usp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxGoemonUSPSharedInitial srd_pull_rmxGoemonUSPMain_rmxGoemonUSPSharedInitial
#define rmxGoemonUSPCheckTurn srd_pull_rmxGoemonUSPMain_rmxGoemonUSPCheckTurn
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH38_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <PR/os.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define GOEMON_ACTION_USP_JUMP              225  /* 0x00E1: Action.USPJump */
#define GOEMON_USP_MAX_TIME                 80   /* Frame timer threshold (80 frames) */
#define GOEMON_TURN_STICK_THRESHOLD         (-39)/* Analog stick turnaround threshold */
void rmxGoemonUSPCheckTurn(GObj *fighter_gobj);
void rmxGoemonUSPSharedInitial(GObj *fighter_gobj, s32 action_id);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH38_H_ */
void rmxGoemonUSPSharedInitial(GObj *fighter_gobj, s32 action_id)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftMainSetStatus(fighter_gobj, action_id, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
    fp->motion_vars.flags.flag1 = 1;
}
void rmxGoemonUSPCheckTurn(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 dir = fp->lr;
    s32 stick_x = (s32)fp->input.pl.stick_range.x;

    if (stick_x * dir < GOEMON_TURN_STICK_THRESHOLD)
    {
        fp->lr = -dir;
    }
}
void rmxGoemonUSPMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 timer = RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait);

    RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) = timer + 1;

    if (timer >= GOEMON_USP_MAX_TIME)
    {
        rmxGoemonUSPCheckTurn(fighter_gobj);
        rmxGoemonUSPSharedInitial(fighter_gobj, GOEMON_ACTION_USP_JUMP);
    }
}
