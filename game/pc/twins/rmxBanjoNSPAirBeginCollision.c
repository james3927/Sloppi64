/* SRD twin of src/remix/callee/rmxBanjoNSPAirBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b884cb06ec02fce998d8eac5ef2f8499c53400be311465f1da978efc01bdf907
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoNSP.air_begin_collision_ (0x80577B94), rmxBanjoNSPAirBeginCollision from src/remix/verified/banjo_nsp_air_begin_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH46_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define FTKIND_BANJO                            68  /* 0x44: Banjo & Kazooie */
#define BANJO_ACTION_NSP_GROUND_BEGIN           225 /* 0x00E1: Banjo Neutral Special Ground Begin */
#define JKIRBY_ACTION_BANJO_NSP_GROUND_BEGIN    411 /* 0x019B: Kirby Copied Banjo NSP Ground Begin */
void rmxBanjoNSPGroundBeginTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH46_H_ */
void rmxBanjoNSPGroundBeginTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    mpCommonSetFighterGround(fp);

    if (fp->fkind == FTKIND_BANJO)
    {
        status_id = BANJO_ACTION_NSP_GROUND_BEGIN; /* 225 / 0x00E1 */
    }
    else
    {
        status_id = JKIRBY_ACTION_BANJO_NSP_GROUND_BEGIN; /* 411 / 0x019B */
    }

    ftMainSetStatus(
        fighter_gobj,
        status_id,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_COLANIM);
}
void rmxBanjoNSPAirBeginCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterLanding(fighter_gobj, rmxBanjoNSPGroundBeginTransition);
}
