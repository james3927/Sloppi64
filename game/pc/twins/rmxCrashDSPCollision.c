/* SRD twin of src/remix/callee/rmxCrashDSPCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 73e2fab3f66ac708540ae6a9a2658600f53e804e8d600fe8368da778760bfd1e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashDSP.collision_ (0x80580FB4), rmxCrashDSPCollision from src/remix/verified/crash_dsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxCrashDSPSlideOffEndInitial srd_pull_rmxCrashDSPCollision_rmxCrashDSPSlideOffEndInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH54_H_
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
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#ifdef PORT
extern void ftRemixCrashDSPEndInitial(GObj *, sb32);
static void rmxCrashDSPEndInitial(GObj *g, sb32 slide)
{
    ftRemixCrashDSPEndInitial(g, slide);
}
#else
extern void rmxCrashDSPEndInitial(GObj *fighter_gobj, sb32 is_slide_off);
#endif
void rmxCrashDSPSlideOffEndInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH54_H_ */
void rmxCrashDSPSlideOffEndInitial(GObj *fighter_gobj)
{
    /* Transition to DSPEnd with slide-off boolean flag set to TRUE */
    rmxCrashDSPEndInitial(fighter_gobj, TRUE);
}
void rmxCrashDSPCollision(GObj *fighter_gobj)
{
    /* Common ground collision subroutine allowing slide-off over ledge */
    mpCommonProcFighterOnFloor(fighter_gobj, rmxCrashDSPSlideOffEndInitial);
}
