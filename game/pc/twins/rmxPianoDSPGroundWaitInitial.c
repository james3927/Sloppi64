/* SRD twin of src/remix/callee/rmxPianoDSPGroundWaitInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 5309cc65ab305c490ce69affe5d6d8ea78eb08edef9409adf343dcffe052a3a3
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PianoDSP.ground_wait_initial_ (0x80551D64), rmxPianoDSPGroundWaitInitial from src/remix/verified/bulk112_pianodsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPianoDSPAbsorbSetup srd_pull_rmxPianoDSPGroundWaitInitial_rmxPianoDSPAbsorbSetup
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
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
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_FP_U8(fp, off) (*(u8 *)((u8 *)(fp) + (off)))
extern void rmxPianoDSPAbsorbSetup(GObj *fighter_gobj);
#ifdef PORT
extern void ftRemixPianoDSPCmdThrowGroundInitialSetStatus(GObj *);
#define cmd_throw_ground_initial_ ftRemixPianoDSPCmdThrowGroundInitialSetStatus
#else
#define cmd_throw_ground_initial_ ((u8 *)RMX_VS(0x80552290, ftRemixPianoDSPCmdThrowGroundInitialSetStatus))
#endif
#ifdef PORT
extern FTSpecialColl sFTRemixPianoDSPAbsorbColl;
#define absorb_struct (&sFTRemixPianoDSPAbsorbColl)
#else
#define absorb_struct ((u8 *)RMX_VS(0x805524E0, sFTRemixPianoDSPAbsorbColl))
#endif
void rmxPianoDSPGroundWaitInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    ftMainSetStatus(fighter_gobj, 0xE6, 0.0F, 1.0F, 0x804);
    fp = ftGetStruct(fighter_gobj);
    ftYoshiSpecialNSetCatchParams(fp, cmd_throw_ground_initial_);
    RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0184, motion_vars.flags.flag2) = 0;
    ftMainPlayAnimEventsAll(fighter_gobj);
    rmxPianoDSPAbsorbSetup(fighter_gobj);
}
void rmxPianoDSPAbsorbSetup(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    RMX_BS(u8, fp, 0x018D, 0x80, fp->is_absorb = 1);
    RMX_AM(RMX_FP_PTR, fp, 0x0850, special_coll) = absorb_struct;
}
