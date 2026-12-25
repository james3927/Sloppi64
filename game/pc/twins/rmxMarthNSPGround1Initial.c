/* SRD twin of src/remix/callee/rmxMarthNSPGround1Initial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 79635a96985b7978e8c0370a81adcac4e7124b0bdb9cfd1353cc0f93a5a9465e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarthNSPGroundSharedInitial srd_pull_rmxMarthNSPGround1Initial_rmxMarthNSPGroundSharedInitial
#endif
// SRD callee unit (make_callee.py): MarthNSP.ground_1_initial_ (0x8055CB94), rmxMarthNSPGround1Initial from src/remix/verified/bulk293_marthnsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMarthNSPGroundSharedInitial from src/remix/verified/bulk090_marthnsp.c.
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
extern void rmxMarthNSPGroundSharedInitial(GObj *gobj, s32 action_id) /* 0x8055cb24 */;
void rmxMarthNSPGround1Initial(GObj *gobj)
{
    FTStruct *v1 = ftGetStruct(gobj);
    s32 a2;
    s32 a1;

    RMX_FWM(RMX_FP_S32, s32, v1, 0xB20) = 0;
    a2 = RMX_AM(RMX_FP_S32, v1, 8, fkind);
    if (a2 == 8 || a2 == 0x30)
    {
        a1 = 0x150;
    }
    else
    {
        a1 = 0xE0;
    }
    rmxMarthNSPGroundSharedInitial(gobj, a1);
}

// ---- pulled in: rmxMarthNSPGroundSharedInitial from src/remix/verified/bulk090_marthnsp.c
void rmxMarthNSPGroundSharedInitial(GObj *fighter_gobj, s32 status_id)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 kind = RMX_AM(RMX_FP_S32, fp, 0x8, fkind);

    if ((kind == 8) || (kind == 0x30))
    {
        if (*(s8 *)(RMX_AT(fp, 0x980, modelpart_status[2].modelpart_id_base)) == 0x2C)
        {
            status_id += 101;
        }
    }
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);

    fp = ftGetStruct(fighter_gobj);
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;
}
