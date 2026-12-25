/* SRD twin of src/remix/callee/rmxCrashNSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d9be702900be8f3375544b24a48c63858a3e47ff966f71331dc37d576b4012b9
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashNSP.ground_collision_ (0x80580114), rmxCrashNSPGroundCollision from src/remix/verified/crash_nsp_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH45_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <mp/mpcommon.h>
#include <it/itmain.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define FTKIND_CRASH                            72  /* 0x48: Crash Bandicoot */
#define CRASH_ACTION_NSP_AIR                    224 /* 0x00E0: Crash Neutral Special Air */
#define JKIRBY_ACTION_CRASH_NSP_AIR             431 /* 0x01AF: Kirby Copied Crash Neutral Special Air */
#define CRASH_NSP_STATUS_FLAGS                  (FTSTATUS_PRESERVE_HIT | FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_EFFECT | FTSTATUS_PRESERVE_LOOPSFX) /* 0x0807 */
extern void rmxCrashNSPShieldHitRoutine(GObj *fighter_gobj);
void rmxCrashNSPGroundToAir(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH45_H_ */
void rmxCrashNSPGroundToAir(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    /* Switch kinetics to aerial state */
    mpCommonSetFighterAir(fp);

    /* Determine aerial action ID based on character kind */
    if (fp->fkind == FTKIND_CRASH)
    {
        status_id = CRASH_ACTION_NSP_AIR; /* 224 / 0x00E0 */
    }
    else
    {
        status_id = JKIRBY_ACTION_CRASH_NSP_AIR; /* 431 / 0x01AF */
    }

    /* Change action to aerial spin attack, preserving hitbox, animation, VFX, and audio loop */
    ftMainSetStatus(
        fighter_gobj,
        status_id,
        fighter_gobj->anim_frame,
        1.0F,
        CRASH_NSP_STATUS_FLAGS /* 0x0807 */
    );

    /* Re-install shield collision handler */
    fp->proc_shield = rmxCrashNSPShieldHitRoutine;
}
void rmxCrashNSPGroundCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnFloor(fighter_gobj, rmxCrashNSPGroundToAir);
}
