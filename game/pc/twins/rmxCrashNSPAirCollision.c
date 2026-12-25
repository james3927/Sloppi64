/* SRD twin of src/remix/callee/rmxCrashNSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3a6022bacea6cf4bfa00c8c2328148955c3b8734ebbe58e4250e94d7e0c24be4
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): CrashNSP.air_collision_ (0x80580138), rmxCrashNSPAirCollision from src/remix/verified/crash_nsp_air_collision.c.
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
#define FTKIND_CRASH                            72  /* 0x48: Crash Bandicoot */
#define CRASH_ACTION_NSPG                       223 /* 0x00DF: Crash Neutral Special Ground */
#define JKIRBY_ACTION_CRASH_NSPG                430 /* 0x01AE: Kirby Copied Crash Neutral Special Ground */
#define CRASH_NSP_STATUS_FLAGS                  (FTSTATUS_PRESERVE_LOOPSFX | FTSTATUS_PRESERVE_EFFECT | FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_HIT) /* 0x0807 */
extern void rmxCrashNSPShieldHitRoutine(GObj *fighter_gobj);
void rmxCrashNSPAirToGround(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH46_H_ */
void rmxCrashNSPAirToGround(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    /* Switch kinematics to grounded state */
    mpCommonSetFighterGround(fp);

    /* Select grounded action ID based on character */
    if (fp->fkind == FTKIND_CRASH)
    {
        status_id = CRASH_ACTION_NSPG; /* 223 / 0x00DF */
    }
    else
    {
        status_id = JKIRBY_ACTION_CRASH_NSPG; /* 430 / 0x01AE */
    }

    /* Transition action: preserve loop sfx, gfx effects, color animation, and hitboxes (0x0807) */
    ftMainSetStatus(
        fighter_gobj,
        status_id,
        fighter_gobj->anim_frame,
        1.0F,
        CRASH_NSP_STATUS_FLAGS);

    /* Re-install shield collision handler */
    *(void **)RMX_AT(fp, 0x09F4, proc_shield) = (void *)rmxCrashNSPShieldHitRoutine;
}
void rmxCrashNSPAirCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterLanding(fighter_gobj, rmxCrashNSPAirToGround);
}
