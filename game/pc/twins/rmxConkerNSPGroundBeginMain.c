/* SRD twin of src/remix/callee/rmxConkerNSPGroundBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 8bba83d9065c4fd06b1aad20894cdd40837fd89cc65c2698acd1d144d43c3a5d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerNSP.ground_begin_main_ (0x805569E0), rmxConkerNSPGroundBeginMain from src/remix/verified/bulk019_conkernsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxConkerNSPGroundWaitInitial from src/remix/verified/bulk213_conkernsp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxConkerNSPGroundWaitInitial srd_pull_rmxConkerNSPGroundBeginMain_rmxConkerNSPGroundWaitInitial
#undef rmxConkerNSPGroundEndInitial
#define rmxConkerNSPGroundEndInitial srd_pull_rmxConkerNSPGroundBeginMain_rmxConkerNSPGroundEndInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxConkerNSPGroundWaitInitial(GObj *fighter_gobj);
void rmxConkerNSPGroundEndInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 id = RMX_AM(RMX_FP_S32, fp, 8, fkind);
    s32 status = 0xF8;

    if ((id == 8) || (id == 0x30))
    {
        status = 0x146;
    }
    ftMainSetStatus(fighter_gobj, status, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
void rmxConkerNSPGroundBeginMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if ((RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) != 0) && !(*(s16 *)(RMX_AT(fp, 0x1BC, input.pl.button_hold)) & 0x4000))
    {
        rmxConkerNSPGroundEndInitial(fighter_gobj);
    }
    else
    {
        ftAnimEndCheckSetStatus(fighter_gobj, rmxConkerNSPGroundWaitInitial);
    }
}

// ---- pulled in: rmxConkerNSPGroundWaitInitial from src/remix/verified/bulk213_conkernsp.c
void rmxConkerNSPGroundWaitInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 character_id;
    s32 action_id;

    character_id = fp->fkind;
    if (character_id == 8)
    {
        action_id = 0x145;
    }
    else if (character_id == 0x30)
    {
        action_id = 0x145;
    }
    else
    {
        action_id = 0xF7;
    }

    ftMainSetStatus(fighter_gobj, action_id, 0.0F, 1.0F, 0x800);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
